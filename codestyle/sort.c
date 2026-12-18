/******************************************************************************
* \addtogroup Sort
* \{
* \file sort.c
* \brief Sorting algorithms implementation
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
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "sort.h" /* Header file belonging to this module */

/******************************************************************************/
/*                           Include other headers                            */
/******************************************************************************/

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/

/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
static void vidMerge(uint32_t au32Data[], uint32_t au32Tmp[],
                     uint32_t u32Left, uint32_t u32Mid, uint32_t u32Right);
static void vidMergeSortRecursive(uint32_t au32Data[], uint32_t au32Tmp[],
                                  uint32_t u32Left, uint32_t u32Right);
static uint32_t u32Partition(uint32_t au32Data[],
                             uint32_t u32Low, uint32_t u32High);
static void vidQuickSortRecursive(uint32_t au32Data[],
                                  uint32_t u32Low, uint32_t u32High);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
static void vidMerge(uint32_t au32Data[], uint32_t au32Tmp[],
                     uint32_t u32Left, uint32_t u32Mid, uint32_t u32Right)
{
    uint32_t u32I = u32Left;
    uint32_t u32J = u32Mid + 1U;
    uint32_t u32K = u32Left;

    while((u32I <= u32Mid) && (u32J <= u32Right))
    {
        if(au32Data[u32I] <= au32Data[u32J])
        {
            au32Tmp[u32K] = au32Data[u32I];
            u32I++;
        }
        else
        {
            au32Tmp[u32K] = au32Data[u32J];
            u32J++;
        }
        u32K++;
    }

    while(u32I <= u32Mid)
    {
        au32Tmp[u32K] = au32Data[u32I];
        u32I++;
        u32K++;
    }

    while(u32J <= u32Right)
    {
        au32Tmp[u32K] = au32Data[u32J];
        u32J++;
        u32K++;
    }

    for(u32K = u32Left; u32K <= u32Right; u32K++)
    {
        au32Data[u32K] = au32Tmp[u32K];
    }
}

static void vidMergeSortRecursive(uint32_t au32Data[], uint32_t au32Tmp[],
                                  uint32_t u32Left, uint32_t u32Right)
{
    uint32_t u32Mid = 0U;

    if(u32Left < u32Right)
    {
        u32Mid = u32Left + ((u32Right - u32Left) / 2U);
        vidMergeSortRecursive(au32Data, au32Tmp, u32Left, u32Mid);
        vidMergeSortRecursive(au32Data, au32Tmp, u32Mid + 1U, u32Right);
        vidMerge(au32Data, au32Tmp, u32Left, u32Mid, u32Right);
    }
    else
    {
        /* Do nothing */
    }
}

static uint32_t u32Partition(uint32_t au32Data[],
                             uint32_t u32Low, uint32_t u32High)
{
    uint32_t u32Pivot = au32Data[u32High];
    uint32_t u32I = u32Low;
    uint32_t u32J = 0U;
    uint32_t u32Tmp = 0U;
    uint32_t u32RetIdx = u32High;

    for(u32J = u32Low; u32J < u32High; u32J++)
    {
        if(au32Data[u32J] < u32Pivot)
        {
            u32Tmp = au32Data[u32I];
            au32Data[u32I] = au32Data[u32J];
            au32Data[u32J] = u32Tmp;
            u32I++;
        }
        else
        {
            /* Do nothing */
        }
    }

    u32Tmp = au32Data[u32I];
    au32Data[u32I] = au32Data[u32High];
    au32Data[u32High] = u32Tmp;

    u32RetIdx = u32I;

    return u32RetIdx;
}

static void vidQuickSortRecursive(uint32_t au32Data[],
                                  uint32_t u32Low, uint32_t u32High)
{
    uint32_t u32PivotIdx = 0U;

    if(u32Low < u32High)
    {
        u32PivotIdx = u32Partition(au32Data, u32Low, u32High);

        if(u32PivotIdx > u32Low)
        {
            vidQuickSortRecursive(au32Data, u32Low, u32PivotIdx - 1U);
        }
        else
        {
            /* Do nothing */
        }

        if(u32PivotIdx < u32High)
        {
            vidQuickSortRecursive(au32Data, u32PivotIdx + 1U, u32High);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
void Sort_vidBubbleSort(uint32_t au32Data[], uint32_t u32Len)
{
    uint32_t u32I = 0U;
    uint32_t u32J = 0U;
    uint32_t u32Tmp = 0U;

    for(u32I = 0U; u32I + 1U < u32Len; u32I++)
    {
        for(u32J = 0U; u32J + 1U < u32Len - u32I; u32J++)
        {
            if(au32Data[u32J] > au32Data[u32J + 1U])
            {
                u32Tmp = au32Data[u32J];
                au32Data[u32J] = au32Data[u32J + 1U];
                au32Data[u32J + 1U] = u32Tmp;
            }
            else
            {
                /* Do nothing */
            }
        }
    }
}

void Sort_vidSelectionSort(uint32_t au32Data[], uint32_t u32Len)
{
    uint32_t u32I = 0U;
    uint32_t u32J = 0U;
    uint32_t u32MinIdx = 0U;
    uint32_t u32Tmp = 0U;

    for(u32I = 0U; u32I + 1U < u32Len; u32I++)
    {
        u32MinIdx = u32I;

        for(u32J = u32I + 1U; u32J < u32Len; u32J++)
        {
            if(au32Data[u32J] < au32Data[u32MinIdx])
            {
                u32MinIdx = u32J;
            }
            else
            {
                /* Do nothing */
            }
        }

        if(u32MinIdx != u32I)
        {
            u32Tmp = au32Data[u32I];
            au32Data[u32I] = au32Data[u32MinIdx];
            au32Data[u32MinIdx] = u32Tmp;
        }
        else
        {
            /* Do nothing */
        }
    }
}

void Sort_vidInsertionSort(uint32_t au32Data[], uint32_t u32Len)
{
    uint32_t u32I = 0U;
    uint32_t u32J = 0U;
    uint32_t u32Key = 0U;

    for(u32I = 1U; u32I < u32Len; u32I++)
    {
        u32Key = au32Data[u32I];
        u32J = u32I;

        while((u32J > 0U) && (au32Data[u32J - 1U] > u32Key))
        {
            au32Data[u32J] = au32Data[u32J - 1U];
            u32J--;
        }

        au32Data[u32J] = u32Key;
    }
}

void Sort_vidMergeSort(uint32_t au32Data[], uint32_t u32Len)
{
    uint32_t* pu32Tmp = NULL;

    if(u32Len > 1U)
    {
        pu32Tmp = malloc(u32Len * sizeof(uint32_t));

        if(pu32Tmp != NULL)
        {
            vidMergeSortRecursive(au32Data, pu32Tmp, 0U, u32Len - 1U);
            free(pu32Tmp);
        }
        else
        {
            /* Do nothing */
        }
    }
    else
    {
        /* Do nothing */
    }
}

void Sort_vidQuickSort(uint32_t au32Data[], uint32_t u32Len)
{
    if(u32Len > 1U)
    {
        vidQuickSortRecursive(au32Data, 0U, u32Len - 1U);
    }
    else
    {
        /* Do nothing */
    }
}
