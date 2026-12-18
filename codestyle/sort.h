/******************************************************************************
* \addtogroup Sort
* \{
* \file sort.h
* \brief Sorting algorithms header
* \version 1.0
* \date 2026-12-17
*
* Copyright (C) 2014 - 2025, Co., Ltd.  All rights reserved.
*
* \}
******************************************************************************/
#ifndef I_SORT_H
#define I_SORT_H

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/******************************************************************************/
/*                      Include dependant headers                             */
/******************************************************************************/
#include <stdint.h>
#include <stdbool.h>

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*        Definition of exported types (typedef, enum, struct, union)         */
/******************************************************************************/

/******************************************************************************/
/*                     Declaration of exported variables                      */
/******************************************************************************/

/******************************************************************************/
/*                   Declaration of exported constant data                    */
/******************************************************************************/

/******************************************************************************/
/*                Declaration of exported function prototypes                 */
/******************************************************************************/
extern void Sort_vidBubbleSort(uint32_t au32Data[], uint32_t u32Len);
extern void Sort_vidSelectionSort(uint32_t au32Data[], uint32_t u32Len);
extern void Sort_vidInsertionSort(uint32_t au32Data[], uint32_t u32Len);
extern void Sort_vidMergeSort(uint32_t au32Data[], uint32_t u32Len);
extern void Sort_vidQuickSort(uint32_t au32Data[], uint32_t u32Len);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* I_SORT_H */
