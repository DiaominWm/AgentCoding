/******************************************************************************
* \addtogroup RegMon
* \{
* \file code.c
* \brief Register monitor and Fusa detection module implementation
* \version 1.0
* \date 2026-12-17
*
* Copyright (C) 2014 - 2025, Co., Ltd.  All rights reserved.
*
* \}
******************************************************************************/

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/
#include <stdio.h>
#include <sys/ioctl.h>
#include <stdlib.h>

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "code.h" /* Header file belonging to this module */

/******************************************************************************/
/*                           Include other headers                            */
/******************************************************************************/
#include "flash.h" /* Flash header file */

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
#define FAULT_1_CNT_MAX      3U
#define FAULT_2_CNT_MAX      3U
#define FAULT_3_CNT_MAX      (60000U / 50U) /* 60s */
#define MOTOR_SPD_SET_VAL    (2000U) /* Rotator motor speed set value */

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/
#define MAX(a, b) ((a) > (b) ? (a) : (b)) /* Return the maximum of two values */

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
#pragma pack(1) /* Tightly pack for external register layout */

typedef struct
{
    uint8_t u8FusaId;
    bool bIsEnable;
    uint16_t u16TempAlarmThr;
    uint16_t u16TempFaultThr;
    uint16_t u16TempAbnormalThr;
    tenFusaLevel enuCurrFusaLevel;
    tenFusaLevel enuHisFusaLevel;
} tstFusaSts;

#pragma pack()

typedef enum
{
    FUSA_R_FPGA_TEMP = 0,
    FUSA_R_BOARD_TEMP = 1,
    FUSA_R_TX_TEMP = 2,
    FUSA_R_RX_TEMP = 3,
    FUSA_S_PL_TEMP = 4,
    FUSA_INDEX_MAX = 5
} tenFusaChannelIndex;

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
static bool s_bIsRegErr = false;

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/
static const uint8_t ks_u8FusaId[5] = {0U, 1U, 2U, 3U, 4U};

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/
uint32_t g_u32BootAddr = 0U;
uint32_t g_u32RegMonChlVal[REG_MON_CHL_MAX] = {0U};

/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/
const uint8_t g_kau8BootloaderVer[4] = {0x01, 0x00, 0x00, 0x00};
/* Bootloader version: 1.0.0.0 */

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
static void vidLidarFusaHandler(tenFusaLevel enuFusaLevel);
static void vidRotatorPowerDetect(void);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
/**
 * \brief   Handle fusa level transition.
 * \param   enuFusaLevel  Current fusa level.
 * \return  void
 */
static void vidLidarFusaHandler(tenFusaLevel enuFusaLevel)
{
    static uint32_t s_u32Fl3HandelDelay = 0U;
    static bool s_bFl3HandelFlag = false;

    if(enuFusaLevel != FUSA_LEVEL_3)
    {
        s_u32Fl3HandelDelay = 0U;
    }
    else
    {
        /* Do nothing */
    }

    switch(enuFusaLevel)
    {
        case FUSA_NORMAL:
            /* Do nothing */
            break;

        case FUSA_LEVEL_1:
            /* Do nothing */
            break;

        case FUSA_LEVEL_2:
            /* Do nothing */
            break;

        case FUSA_LEVEL_3:
            s_u32Fl3HandelDelay++;
            /* 10s delay time for FL3 to handle */
            if((s_u32Fl3HandelDelay >= FL3_HANDEL_DELAY)
                && (s_bFl3HandelFlag == false))
            {
                s_u32Fl3HandelDelay = FL3_HANDEL_DELAY;
                write_rotator(R_REG_LSAER_CTRL, 0x00000000U);
                write_rotator(R_REG_MOTOR_SPD_SET, MOTOR_SPD_SET_VAL);
                RegMon_u32StatorRegWrite(S_REG_MOTOR_CFG, 0x00000000U);
                s_bFl3HandelFlag = true;
            }
            else
            {
                /* Do nothing */
            }
            break;

        default:
            /* Do nothing */
            break;
    }
}

/**
 * \brief   Detect rotator power status and update enable flags.
 * \param   void
 * \return  void
 */
static void vidRotatorPowerDetect(void)
{
    uint32_t u32RotatorPower = 0U;

    u32RotatorPower = RegMon_u32StatorRegRead(S_REG_WLP_CTRL);

    if(u32RotatorPower == 0U)
    {
        for(uint8_t u8I = 0U; u8I < 4U; u8I++)
        {
            s_astFusaSts[u8I].bIsEnable = false;
        }
    }
    else
    {
        for(uint8_t u8I = 0U; u8I < 4U; u8I++)
        {
            s_astFusaSts[u8I].bIsEnable = true;
        }
    }
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
/**
 * \brief   Periodic fusa monitoring main function for all channels.
 * \param   void
 * \return  void
 */
void RegMon_vidFusaMainFunc(void)
{
    static uint8_t s_au8Fault1Cnt[5] = {0U};
    static uint8_t s_u8Fault2Cnt[5] = {0U};
    static uint16_t s_u16Fault3Cnt[5] = {0U};
    uint32_t u32RegData = 0x0U;
    vidRotatorPowerDetect();

    for(uint8_t u8I = 0U; u8I < 5U; u8I++)
    {
        tenFusaLevel enuSensorLevel = s_astFusaSts[u8I].enuCurrFusaLevel;

        if(s_astFusaSts[u8I].bIsEnable == true)
        {
            u32RegData = RegMon_u32GetRegChannelData(
                s_astFusaSts[u8I].u8FusaId);

            if((u32RegData >= s_astFusaSts[u8I].u16TempAlarmThr)
                && (u32RegData < s_astFusaSts[u8I].u16TempFaultThr))
            {
                s_au8Fault1Cnt[u8I]++;
                s_u8Fault2Cnt[u8I] = 0U;
                s_u16Fault3Cnt[u8I] = 0U;

                if(s_au8Fault1Cnt[u8I] > FAULT_1_CNT_MAX)
                {
                    s_au8Fault1Cnt[u8I] = FAULT_1_CNT_MAX;
                    enuSensorLevel = FUSA_LEVEL_1;
                }
            }
            else if((u32RegData >= s_astFusaSts[u8I].u16TempFaultThr)
                    && (u32RegData < s_astFusaSts[u8I].u16TempAbnormalThr))
            {
                s_u8Fault2Cnt[u8I]++;
                s_au8Fault1Cnt[u8I] = 0U;
                s_u16Fault3Cnt[u8I] = 0U;

                if(s_u8Fault2Cnt[u8I] > FAULT_2_CNT_MAX)
                {
                    s_u8Fault2Cnt[u8I] = FAULT_2_CNT_MAX;
                    enuSensorLevel = FUSA_LEVEL_2;
                }
            }
            else if(u32RegData >= s_astFusaSts[u8I].u16TempAbnormalThr)
            {
                s_u16Fault3Cnt[u8I]++;
                s_au8Fault1Cnt[u8I] = 0U;
                s_u8Fault2Cnt[u8I] = 0U;

                if(s_u16Fault3Cnt[u8I] >= FAULT_3_CNT_MAX)
                {
                    s_u16Fault3Cnt[u8I] = FAULT_3_CNT_MAX;
                    enuSensorLevel = FUSA_LEVEL_3;
                }
            }
            else
            {
                s_au8Fault1Cnt[u8I] = 0U;
                s_u8Fault2Cnt[u8I] = 0U;
                s_u16Fault3Cnt[u8I] = 0U;
                enuSensorLevel = FUSA_NORMAL;
            }

            /* Update current fusa status */
            s_astFusaSts[u8I].enuCurrFusaLevel = enuSensorLevel;

            /* update wrost history fusa status */
            if((uint32_t)enuSensorLevel
                > (uint32_t)s_astFusaSts[u8I].enuHisFusaLevel)
            {
                s_astFusaSts[u8I].enuHisFusaLevel = enuSensorLevel;
            }
            else
            {
                /* Do nothing */
            }
        }
    }
}

/**
 * \brief   Get the worst historical fusa level of a channel.
 * \param   u8ChannelId  Channel index.
 * \return  Historical fusa level of the given channel.
 */
tenFusaLevel RegMon_enuGetHisFusaLevel(uint8_t u8ChannelId)
{
    tenFusaLevel enuRetFusaLevel = FUSA_NORMAL;

    if(u8ChannelId < FUSA_INDEX_MAX)
    {
        enuRetFusaLevel = s_astFusaSts[u8ChannelId].enuHisFusaLevel;
    }
    else
    {
        /* Do nothing */
    }

    return enuRetFusaLevel;
}