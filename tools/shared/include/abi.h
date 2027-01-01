/*
    Description : ABI definitions
    Version     : 0.1
    Language    : GNU C23
    Author      : Sayan Malik (https://www.github.com/msayan19)


    NOTICE:

    Copyright 2026 Sayan Malik

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

#pragma once

#include <stdint.h>
#include <assert.h>

#include "isa.h"

/* ==========================================================================
 * Version Constants
 * ========================================================================== */

#define ABI_VERSION_MAJOR 0U
#define ABI_VERSION_MINOR 1U

/* ==========================================================================
 * Data & Memory Layout Configurations
 * ========================================================================== */

#define ABI_VALUE_SIZE             8U
#define ABI_VALUE_ALIGNMENT        8U
#define ABI_STACK_ALIGNMENT        8U
#define ABI_PRIMARY_ALIGNMENT      8U
#define ABI_RODATA_ALIGNMENT       8U
#define ABI_PROGRAM_ALIGNMENT      4U

/* ==========================================================================
 * Binary Format Configurations
 * ========================================================================== */

#define ABI_HEADER_SIZE                 64U
#define ABI_FILE_IDENTIFIER_SIZE        8U
#define ABI_HEADER_PADDING_SIZE         40U
#define ABI_FILE_MAX_SIZE               4'294'967'296U

#define ABI_HEADER_IDENTIFIER_OFFSET    0x00U
#define ABI_HEADER_INSTRUCTION_OFFSET   0x08U
#define ABI_HEADER_RODATA_OFFSET        0x0CU
#define ABI_HEADER_DATA_OFFSET          0x10U
#define ABI_HEADER_ENTRY_OFFSET         0x14U
#define ABI_HEADER_PADDING_OFFSET       0x18U

/* ==========================================================================
 * Calling Conventions
 * ========================================================================== */

#define ABI_RESERVED_REGISTER_COUNT  8U
#define ABI_ARGUMENT_REGISTER_COUNT  8U
#define ABI_RETURN_REGISTER_COUNT    8U
#define ABI_ARGUMENT_REGISTER_START  RARG0
#define ABI_RETURN_REGISTER_START    RRET0
#define ABI_SCRATCH_REGISTER_START   24U
#define ABI_SAVED_REGISTER_START     128U
#define ABI_SAVED_REGISTER_END       255U

/* ==========================================================================
 * System Call ID Mapping
 * ========================================================================== */

typedef enum {
    SYSCALL_WRITE = 0U,
    SYSCALL_READ  = 1U,
    SYSCALL_FLUSH = 2U,
    SYSCALL_OPEN  = 3U,
    SYSCALL_CLOSE = 4U,
    SYSCALL_STAT  = 5U,
    SYSCALL_FSTAT = 6U,
    SYSCALL_FSCTL = 7U,
    SYSCALL_SEEK  = 8U,
    SYSCALL_ALLOC = 9U,
    SYSCALL_FREE  = 10U,
    SYSCALL_CLOCK = 11U,
    SYSCALL_INFO  = 12U,
} syscall_t;

#define SYS_WRITE  SYSCALL_WRITE
#define SYS_READ   SYSCALL_READ
#define SYS_FLUSH  SYSCALL_FLUSH
#define SYS_OPEN   SYSCALL_OPEN
#define SYS_CLOSE  SYSCALL_CLOSE
#define SYS_STAT   SYSCALL_STAT
#define SYS_FSTAT  SYSCALL_FSTAT
#define SYS_FSCTL  SYSCALL_FSCTL
#define SYS_SEEK   SYSCALL_SEEK
#define SYS_ALLOC  SYSCALL_ALLOC
#define SYS_FREE   SYSCALL_FREE
#define SYS_CLOCK  SYSCALL_CLOCK
#define SYS_INFO   SYSCALL_INFO

// seek(whence) values
typedef enum {
    ABI_SEEK_SET = 0U,
    ABI_SEEK_CUR = 1U,
    ABI_SEEK_END = 2U,
} abi_seek_whence_t;

/* ==========================================================================
 * Exception & Status Codes
 * ========================================================================== */

typedef enum {
    EXC_NONE            = 0U,
    EXC_DIV_ZERO        = 1U,
    EXC_INVALID_OP      = 2U,
    EXC_MEM_BOUNDS      = 3U,
    EXC_MEM_ALIGN       = 4U,
    EXC_STACK_OVERFLOW  = 5U,
    EXC_STACK_UNDERFLOW = 6U,
    EXC_BAD_SYSCALL     = 7U,
    EXC_BAD_FD          = 8U,
    EXC_NOT_FOUND       = 9U,
    EXC_IO_ERROR        = 10U,
    EXC_OUT_OF_MEMORY   = 11U,
    EXC_BAD_ARG         = 12U,
} exception_t;

/* ==========================================================================
 * Lumini Bytecode File (LBC) Header Structure & Config
 * ========================================================================== */

typedef struct {
    uint8_t  identifier[ABI_FILE_IDENTIFIER_SIZE];
    uint32_t instruction_count;
    uint32_t rodata_size;
    uint32_t data_size;
    uint32_t entry_point;
    uint8_t  padding[ABI_HEADER_PADDING_SIZE];
} bytecode_header_t;

[[maybe_unused]] constexpr uint8_t ABI_FILE_IDENTIFIER[8] = {'L', 'B', 'C', 'F', 'I', 'L', 'E', '\0'};

static_assert(sizeof(bytecode_header_t) == ABI_HEADER_SIZE,
              "Lumini ABI binary header must be 64 bytes");

