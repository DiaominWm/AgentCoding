/******************************************************************************
* \addtogroup RegMon
* \{
* \file code.h
* \brief Register monitor and Fusa detection module header
* \version 1.0
* \date 2026-12-17
*
* Copyright (C) 2014 - 2025, Co., Ltd.  All rights reserved.
*
* \}
******************************************************************************/
#ifndef I_EXAMPLE_H
#define I_EXAMPLE_H

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/******************************************************************************/
/*                      Include dependant headers                             */
/******************************************************************************/
#include <stdio.h> /* system header */
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "gpio_example.h" /* gpio module header, not part of this module */

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
#define REG_START_ADDR    (0x80000000U)
#define REG_END_ADDR      (0x80050000U)

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/
#define SLIDING_WINDOW_5_UPDATE(sum, buf, idx, new_val)                     \
    do {                                                                    \
        (sum) = (sum) - (buf)[(idx)] + (new_val);                           \
        (buf)[(idx)] = (new_val);                                           \
        (idx) = ((idx) + 1U) % 5U;                                         \
    } while (0)

/******************************************************************************/
/*        Definition of exported types (typedef, enum, struct, union)         */
/******************************************************************************/
typedef unsigned int (*RegisterReadFunc)(unsigned int);

typedef struct
{
    uint8_t u8ChnNum;          /* channel number */
    uint32_t u32RegAddr;       /* register address */
    bool bIsEnableMon;         /* channel enable flag */
    uint32_t u32MonChnVal;     /* channel value */
    const char* pszParamName;  /* channel type */
    RegisterReadFunc pfRead;   /* function pointer for reading register */
} tstRegMonStatus;

typedef enum
{
    R_FPGA_VER      = 0,
    R_PS_VER        = 1,
    R_SYS_MON       = 2,
    R_CLOCK_0       = 3,
    R_CLOCK_1       = 4,
    R_CLOCK_2       = 5,
    R_CLOCK_3       = 6,
    REG_MON_CHL_MAX = 7
} tenRegChlIndex;

typedef enum
{
    FUSA_NORMAL = 0,
    FUSA_LEVEL_1,
    FUSA_LEVEL_2,
    FUSA_LEVEL_3
} tenFusaLevel;

/******************************************************************************/
/*                     Declaration of exported variables                      */
/******************************************************************************/
extern uint32_t g_u32BootAddr;
extern uint32_t g_u32RegMonChlVal[REG_MON_CHL_MAX];

/******************************************************************************/
/*                   Declaration of exported constant data                    */
/******************************************************************************/
extern const uint8_t g_kau8BootloaderVer[4];
/* Bootloader version: 1.0.0.0 */

/******************************************************************************/
/*                Declaration of exported function prototypes                 */
/******************************************************************************/
extern uint32_t RegMon_u32StatorRegRead(const uint32_t u32RegAddr);
extern void RegMon_vidStatorRegMemMapDeinit(void);
extern void RegMon_vidFusaMainFunc(void);
extern tenFusaLevel RegMon_enuGetHisFusaLevel(uint8_t u8ChannelId);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* I_EXAMPLE_H */