# C Coding Style Guide

This document describes the required coding style for writing any new C module
in this project. Follow **every** rule below when generating `.c` / `.h` files.
The reference implementation is [code.c](./code.c) and [code.h](./code.h).

---

## 1. Hard Rules (MUST follow)

1. **CamelCase identifiers** — variables, fields, functions use camelCase
   (no snake_case except for macros / enum constants).
2. **Single return point** — every function has **exactly one** `return`
   statement, placed at the end of the function. Use a result variable and
   `if`/`else` branches instead of early returns.
3. **No `goto`** — `goto` is forbidden anywhere in the code.
4. **Use the provided header/source templates** (Section 2 and Section 3).
5. **Identifier prefixes** — every variable/enum/typedef name carries a
   type/scope prefix (detailed in Section 5).
6. **Formatting of `if`** — no space between `if` and `(`; the opening brace is
   on the **next line**:
   ```c
   if(condition)
   {
       /* ... */
   }
   else
   {
       /* Do nothing */
   }
   ```
   The same brace-on-own-line rule applies to `for`, `while`, `switch`,
   functions and structs.
7. **Line length ≤ 80 characters** — wrap longer lines (see Section 8).

---

## 2. Header File Template (`.h`)

```c
/******************************************************************************
* \addtogroup xxx
* \{
* \file xxx.h
* \brief xxx
* \version xxx
* \date xxxx-xx-xx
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
#include "gpio_example.h" /* Header file not belonging to this module */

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
    REG_MON_CHL_MAX = 7
} tenRegChlIndex;

typedef enum
{
    FUSA_NORMAL = 0,
    FUSA_LEVEL_1,
    FUSA_LEVEL_2,
    FUSA_LEVEL_3,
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

/******************************************************************************/
/*                Declaration of exported function prototypes                 */
/******************************************************************************/
extern uint32_t RegMon_u32StatorRegRead(const uint32_t u32RegAddr);
extern void RegMon_vidFusaMainFunc(void);
extern tenFusaLevel RegMon_enuGetHisFusaLevel(uint8_t u8ChannelId);

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* I_EXAMPLE_H */
```

**Header guard**: `I_<MODULE>_H` (e.g. `I_EXAMPLE_H`).
All header prototypes are prefixed with `extern`.

**Keep every section banner in the header**, even when that section is unused
(e.g. keep the `Definition of exported symbolic constants`,
`Definition of exported function like macros`,
`Definition of exported types (typedef, enum, struct, union)`,
`Declaration of exported variables`,
`Declaration of exported constant data` and
`Declaration of exported function prototypes` banners). Do **not** drop unused
banners, and do **not** write placeholder text like `/* None */` under them —
just leave the banner followed by the next section.

---

## 3. Source File Template (`.c`)

The source file is divided into fixed sections, each with a banner comment of
78 columns:

```c
/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/
#include <stdio.h>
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
#define FAULT_1_CNT_MAX    3U
#define FAULT_3_CNT_MAX    (60000/50) /* 60s */

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/
#define MAX(a, b) ((a) > (b) ? (a) : (b)) /* Return the maximum of two values */

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
#pragma pack(1)

typedef struct
{
    uint8_t u8FusaId;
    bool bIsEnable;
    tenFusaLevel enuCurrFusaLevel;
} tstFusaSts;

#pragma pack()

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
static uint8_t s_au8Fault1Cnt[5] = {0U};

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/
static const uint8_t ks_u8FusaId[5] = {0U, 1U, 2U, 3U, 4U};

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/
uint32_t g_u32BootAddr = 0U;

/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/
const uint8_t g_kau8BootloaderVer[4] = {0x01, 0x00, 0x00, 0x00};

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
static void vidLidarFusaHandler(tenFusaLevel enuFusaLevel);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
static void vidRotatorPowerDetect(void)
{
    /* ... */
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
void RegMon_vidFusaMainFunc(void)
{
    /* ... */
}
```

**Section order (top to bottom):**
1. Include common and project definition header
2. Include headers of the component
3. Include other headers
4. Definition of local symbolic constants
5. Definition of local function like macros
6. Definition of local types (typedef, enum, struct, union)
7. Definition of local variables
8. Definition of local constant data
9. Definition of exported variables
10. Definition of exported constant data
11. Declaration of local function prototypes
12. Definition of local functions
13. Definition of exported functions

Keep the exact banner text/width for each section.

**Always include all 13 section banners**, even when a section has no content.
For an empty section, leave the banner followed directly by the next section —
do **not** write placeholder text such as `/* None */`.

---

## 4. Formatting

- **Indentation**: 4 spaces, no tabs.
- **Braces** (Allman style): opening `{` on its own line for functions,
  structs, `if`, `else`, `for`, `while`, `switch`.
- **`if`/`for`/`while`/`switch` keyword**: no space before `(`, e.g. `if(x)`,
  `for(uint8_t i = 0U; i < 4U; i++)`, `switch(enuFusaLevel)`.
- **`switch` layout**: `case` labels indented one level under `switch`, with
  braces being on the same line for `case` bodies left implicit; `default:` at
  the end; use `/* Do nothing */` for empty branches.
- **Empty `else` / `case`**: always write a comment body:
  ```c
  else
  {
      /* Do nothing */
  }
  ```
- **Trailing newline**: end every file with a newline.

---

## 5. Identifier Naming & Prefixes

### 5.1 General

- **camelCase** for all identifiers (variables, fields, functions, typedefs).
- `UPPER_SNAKE_CASE` only for numeric `#define` constants and enum values.

### 5.2 Type / Scope Prefixes (Hungarian notation)

| Prefix | Meaning |
|--------|---------|
| `u8` / `u16` / `u32` / `u64` | unsigned integer of that width |
| `s8` / `s16` / `s32` / `s64` | signed integer of that width |
| `b` | `bool` |
| `f` | `float` / `float32` |
| `d` | `double` |
| `enu` | enum type/variable |
| `psz` | `const char*` string pointer |
| `p` | pointer |
| `au8`, `au16`, `au32` | array of `uint8_t` / `uint16_t` / `uint32_t` |
| `a` + type | array (e.g. `au8` = array of u8) |
| `pf` | function pointer |
| `vid` | `void` (used in function name) |

### 5.3 Local variables

- Regular local: type prefix + camelCase, e.g. `u32RotatorPower`,
  `u8ChannelId`, `u16Fault3Cnt`, `bIsEnable`.
- `const` local: add `k` prefix **after** the type prefix:
  `const uint8_t ku8Foo` (i.e. `k` + `u8` + name).
- Array local: type prefix + `a` + element count type:
  e.g. `uint8_t au8Fault1Cnt[5]`, `k` variant `kau8Xxx` for const arrays.

### 5.4 Global variables

| Kind | Pattern | Example |
|------|---------|---------|
| static (file-local) | `s_` + type prefix + name | `static uint8_t s_au8Fault1Cnt[5]` |
| local static const | `ks_` + type prefix + name | `static const uint8_t ks_u8FusaId[5]` |
| exported variable | `g_` + type prefix + name | `uint32_t g_u32BootAddr` |
| exported const | `g_k` + type prefix + name | `const uint8_t g_kau8BootloaderVer[4]` |
| extern const declaration | `g_k` + type prefix | `extern const uint8_t g_kau8BootloaderVer[4]` |

> The `k` marks a constant value, `s_`/`g_` marks scope.
> Observed order in `code.c`: local static const is `ks_u8Xxx`
> (`static const uint8_t ks_u8FusaId[5]`); exported const is `g_k...`
> (`const uint8_t g_kau8BootloaderVer[4]`).
> Equivalent shorthand you may also use: `static const uint8_t s_ku8Xxx` /
> `extern const uint8_t g_ku8Xxx`. **Prefer the ordering used in `code.c`
> (`ks_u8…` / `g_k…`) for consistency with the module template.**

### 5.5 Struct / Enum / Type names

| Kind | Prefix | Example |
|------|--------|---------|
| struct typedef | `tst` | `tstFusaSts` |
| enum typedef | `ten` | `tenFusaLevel`, `tenFusaChannelIndex` |
| function-pointer typedef | descriptive PascalCase / `Func` suffix | `RegisterReadFunc` |

**Struct fields** use the same type prefix as variables:
`u8FusaId`, `bIsEnable`, `u16TempAlarmThr`, `enuCurrFusaLevel`, `pszParamName`,
`pfRead`.

**Enum values**: `UPPER_SNAKE_CASE`. Add a `<ENUM>_MAX` sentinel as the last
member when used as an array bound (`REG_MON_CHL_MAX`, `FUSA_INDEX_MAX`).

### 5.6 Function names

Pattern: `<Module>_<returnTypeTag><camelCaseName>`

- **Module prefix**: e.g. `RegMon_` (exported) or no module prefix for
  `static` local helpers.
- **Return-type tag** in the name: `u32` (returns uint32_t), `enu` (returns
  enum), `vid` (returns void), etc.
- Examples:
  - `uint32_t RegMon_u32StatorRegRead(const uint32_t u32RegAddr)`
  - `tenFusaLevel RegMon_enuGetHisFusaLevel(uint8_t u8ChannelId)`
  - `void RegMon_vidFusaMainFunc(void)`
  - `static void vidLidarFusaHandler(tenFusaLevel enuFusaLevel)`

---

## 6. Functions — Single Return Rule

Every function must have **one** exit point. Declare a result variable named
with the return type prefix, assign it in branches, and `return` once at the
end.

```c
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
```

Do **not** use early `return`, and never use `goto`.

---

## 7. Literals & Operators

- Unsigned integer suffix `U`: `0U`, `3U`, `0x80000000U`, `0x00000000U`.
- Hex constants zero-padded to the field width where meaningful.
- Boolean literals: `true` / `false`.
- In `for` loops declare the counter inline with explicit type and a
  prefix-qualified name:
  `for(uint8_t u8I = 0U; u8I < 4U; u8I++)`.
- Make narrowing/mixed-sign conversions explicit with a cast; never rely on
  implicit conversion (see Section 12).
- Parenthesize macro bodies and multi-term expressions.
- Compare explicit values: `x == 0U`, `flag == false`.

---

## 8. Line Length (≤ 80 chars)

Wrap any line exceeding 80 characters. Continuation lines are indented to
align under the opening construct (typically 4 extra spaces, or aligned with
the continuation style used in `code.c`). Logical conditions are broken with
the operator leading the continuation line:

```c
if((s_u32Fl3HandelDelay >= FL3_HANDEL_DELAY)
    && (s_bFl3HandelFlag == false))
{
    /* ... */
}
```

Function-like macros wrap with a trailing `\` and align columns (see the
`SLIDING_WINDOW_5_UPDATE` example in Section 2).

---

## 9. Include Comments

Append a short `/* ... */` comment after each `#include` explaining its role:

```c
#include "code.h" /* Header file belonging to this module */
#include "flash.h" /* Flash header file */
```

---

## 10. Static Analysis Compliance (MISRA C:2012)

Automotive code must pass static analysis (MISRA C:2012 / C:2023 plus OEM
rules). The following are mandatory for every module:

| Category | Requirement | Project practice |
|----------|-------------|------------------|
| Recursion | No recursion (Rule 17.2) | Implement iteratively |
| Memory | Avoid dynamic allocation (Dir 4.12, Rule 21.3) | Caller buffer or static fixed buffer |
| Jumps | No `goto` (Rule 15.1) | Enforced in Section 1 |
| Comments | No `//` comments (Rule 3.1) | `/* ... */` only |
| UB | No undefined / unspecified behaviour (1.x, 2.x) | Explicit types, initialized data |
| Order | No reliance on evaluation order or multiple side effects (13.x) | One side effect per statement |
| Unused | No unused variables / parameters / functions / labels (2.1–2.7) | Remove or use |
| Control flow | `if…else if` ends with `else` (15.7); `switch` has `default` (16.4); no implicit fall-through (16.3) | Enforced |
| Constants | No magic numbers (4.1 / 7.x) | Named `#define` / enum |
| Libraries | Avoid restricted `stdlib` (`malloc`, `free`, `abort`, `setjmp`) (21.x) | See Section 11 |
| Preprocessor | Avoid / justify `#pragma` (Dir 4.9) | Comment the reason if `#pragma pack` is used |
| Functions | Prototype in header matches definition (8.x) | `extern` in `.h` |
| Headers | Self-contained + include guard, no leading reserved `_` (Rule 21.1, Dir 4.10) | `I_<MODULE>_H` |
| Macros | Parenthesize macro body (Dir 4.9, 20.x); prefer `static inline` | See Section 2 |
| Returns | Handle return values explicitly (17.7) | Cast unused result to `(void)` |

---

## 11. Prohibited Items

The following are **forbidden** in module code:

- `goto`.
- Recursion (direct or indirect).
- `malloc` / `calloc` / `realloc` / `free` — use caller-provided or static
  fixed buffers instead.
- `//` comments.
- `#pragma pack` without a documented justification.
- Compiler-specific extensions and reserved identifiers (leading `_`,
  double `__`).
- Magic numbers, implicit signed/unsigned mixing, implicit narrowing.
- Unused variables, parameters, functions, labels; unreachable code.
- `abort`, `exit`, `setjmp` / `longjmp`; `assert` in released code (use the
  project check macro instead).

---

## 12. Type & Conversion Rules (explicit type model)

- Every integer literal carries an explicit suffix; unsigned uses `U`.
- Never mix signed and unsigned operands in arithmetic or comparison
  (MISRA 10.3 / 10.4).
- Make narrowing or sign-changing conversions **explicit** with a cast; never
  rely on implicit narrowing (10.1–10.4).
- `bool` is used only for logical values; never apply arithmetic or bitwise
  operators to `bool`.
- Array indices are unsigned and range-checked before access (Rule 18.1).
- Relational comparison between enum values is cast to a fixed unsigned type:
  `if((uint32_t)enuA > (uint32_t)enuB)`.
- Variables are initialized at definition (Rule 9.1) — already required.
- Guard every division / modulo against a zero divisor (Rule 14.x).
- Pointer parameters that are not modified are `const`-qualified; prefer
  `T * const p` when the pointer itself is not reassigned.

```c
uint32_t Sort_u32Lookup(const uint32_t * const pau32Table,
                        uint32_t u32Index);
```

---

## 13. Comments & Documentation

- Every function has a Doxygen comment block with `\brief`, `\param` and
  `\return` (plus `\note` when needed):

  ```c
  /**
   * \brief   Get the worst historical fusa level of a channel.
   * \param   u8ChannelId  Channel index.
   * \return  Historical fusa level of the given channel.
   */
  ```

- Fill all file-header placeholders (`xxx`, `xxxx-xx-xx`) with the real module
  name, version and date.
- Never leave a `/* ... */` comment unclosed; comment text counts toward the
  80-column limit.
- Document the unit / source of every threshold or timeout constant.

---

## 14. Magic Numbers & Constants

- No raw numeric literals except trivial `0U` / `1U`.
- Use named `#define` or enum constants, with a trailing `U` for unsigned.
- Keep symbolic constants in the proper "Definition of ... symbolic constants"
  section.
- Comment the meaning and unit of each constant:

  ```c
  #define FAULT_3_CNT_MAX      (60000U / 50U) /* 60s */
  #define MOTOR_SPD_SET_VAL    (2000U) /* Rotator motor speed set value */
  ```

---

## 15. Compiler Warnings & Tooling Baseline

- The code must compile warning-free with:

  ```
  -Wall -Wextra -Wconversion -Wsign-conversion -Wcast-qual -Wshadow -Wundef
  ```

- Run static analysis: `cppcheck --addon=misra`, `clang-tidy`, or
  PC-lint / QAC / Polyspace.
- Format with `clang-format` using the project style (4 spaces, Allman braces,
  80 columns).
- Include order: the module's own header first in the `.c`; verify each header
  compiles standalone (self-contained).

---

## 16. Quick Checklist before finishing a module

- [ ] `.h` uses `I_<MODULE>_H` guard + **all** template banners (unused ones kept).
- [ ] `.c` uses all 13 template sections in order with correct banners.
- [ ] Empty sections keep their banner but contain **no** `/* None */` marker.
- [ ] All identifiers camelCase with correct prefixes (`s_`/`g_`/`k`/`u8`/`a`...).
- [ ] Structs use `tst`, enums use `ten`; enum has `_MAX` sentinel if needed.
- [ ] Every function has exactly **one** `return`; no `goto` anywhere.
- [ ] `if(cond)` then `{` on next line; `/* Do nothing */` in empty branches.
- [ ] 4-space indent, Allman braces.
- [ ] No line exceeds 80 characters.
- [ ] Unsigned literals carry `U` suffix; bool uses `true`/`false`.
- [ ] No recursion, no dynamic allocation, no `goto`, no `#pragma pack`
      without justification.
- [ ] No magic numbers; signed/unsigned and narrowing conversions are explicit.
- [ ] No unused variables / parameters / functions / includes.
- [ ] Every function has a Doxygen header (`\brief`, `\param`, `\return`).
- [ ] No `//` comments; no unclosed `/* ... */` comments.
- [ ] Definitions compile clean with
      `-Wall -Wextra -Wconversion -Wsign-conversion -Wcast-qual -Wshadow`.
- [ ] File ends with a newline.
