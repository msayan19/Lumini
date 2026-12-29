/*
    Description : ISA definitions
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

/**
 * NOTE: The ISA features separate memory regions for stability.
 * Regions:
 *   - Program Space: Separate memory region where bytecode instructions live.
 *   - Primary Memory: Holds data (.data) and heap storage.
 *   - Stack: Separate fixed region holding local values and call state.
 *   - Constant Data Pool (rodata): Read-only constant data.
 *
 * Alignment across regions:
 *   - 8 bytes: Primary memory, rodata, stack, and 64-bit registers/values
 *   - 4 bytes: Program space (32-bit fixed-width instructions)
 */

#pragma once

#include <stdint.h>

#define ISA_VERSION_MAJOR 0U
#define ISA_VERSION_MINOR 1U

#define REGISTER_COUNT     256U
#define RESERVED_REGISTERS 8U

typedef union {
    uint64_t u64;
} reg_t;

// --- ABI-Governed Registers (r0 - r23) ---
#define RPC      0U   // Program Counter (read-only to program)
#define RSP      1U   // Stack Pointer (read-only to program)
#define REC      2U   // Exception Code (read-only to program)
#define RFL      3U   // Flag Register (read-only to program)
#define RSCC     4U   // Syscall Code
#define RRS1     5U   // Reserved 1
#define RRS2     6U   // Reserved 2
#define RRS3     7U   // Reserved 3

#define RARG0    8U   // Argument 0
#define RARG1    9U   // Argument 1
#define RARG2    10U  // Argument 2
#define RARG3    11U  // Argument 3
#define RARG4    12U  // Argument 4
#define RARG5    13U  // Argument 5
#define RARG6    14U  // Argument 6
#define RARG7    15U  // Argument 7

#define RRET0    16U  // Return 0
#define RRET1    17U  // Return 1
#define RRET2    18U  // Return 2
#define RRET3    19U  // Return 3
#define RRET4    20U  // Return 4
#define RRET5    21U  // Return 5
#define RRET6    22U  // Return 6
#define RRET7    23U  // Return 7

// --- Flag Register (FL / r3) Bit Masks ---
#define FL_UOF   (1ULL << 0)  // Unsigned Overflow
#define FL_UUF   (1ULL << 1)  // Unsigned Underflow
#define FL_SOF   (1ULL << 2)  // Signed Overflow (reserved for future)
#define FL_SUF   (1ULL << 3)  // Signed Underflow (reserved for future)
#define FL_EQ    (1ULL << 4)  // Equal
#define FL_GT    (1ULL << 5)  // Greater Than
#define FL_LT    (1ULL << 6)  // Less Than

// --- Instruction Encoding (32-bit fixed size) ---
typedef struct {
    uint8_t op;   // Byte 0: Opcode
    uint8_t ra;   // Byte 1: Operand A (register index or part of imm24)
    uint8_t rb;   // Byte 2: Operand B (register index, high byte of imm16, or middle byte of imm24)
    uint8_t rc;   // Byte 3: Operand C (register index, low byte of imm16, or low byte of imm24)
} instruction_t;

[[maybe_unused]] static inline uint16_t instr_imm16(instruction_t ins) {
    return (uint16_t)(((uint16_t)ins.rb << 8) | (uint16_t)ins.rc);
}

[[maybe_unused]] static inline uint32_t instr_imm24(instruction_t ins) {
    return ((uint32_t)ins.ra << 16) | ((uint32_t)ins.rb << 8) | (uint32_t)ins.rc;
}

// --- Opcodes (Group 0 - Group 6) ---
typedef enum : uint8_t {
    // Group 0: System
    OP_NOP   = 0U,
    OP_TERM  = 1U,
    OP_SYS   = 2U,

    // Group 1: Data & Register
    OP_LM    = 3U,
    OP_SM    = 4U,
    OP_LC    = 5U,
    OP_LI    = 6U,
    OP_CR    = 7U,
    OP_ZR    = 8U,

    // Group 2: Basic Arithmetic
    OP_UADD  = 9U,
    OP_USUB  = 10U,
    OP_UMUL  = 11U,
    OP_UDIV  = 12U,
    OP_UREM  = 13U,

    // Group 3: Bitwise & Shift Operations
    OP_SL    = 14U,
    OP_SR    = 15U,
    OP_AND   = 16U,
    OP_OR    = 17U,
    OP_NOT   = 18U,
    OP_XOR   = 19U,

    // Group 4: Conditional
    OP_CUE   = 20U,
    OP_CUG   = 21U,
    OP_CUL   = 22U,

    // Group 5: Jumps & Branches
    OP_J     = 23U,
    OP_JI    = 24U,
    OP_RBEC  = 25U,
    OP_RBUC  = 26U,
    OP_IRBEC = 27U,
    OP_IRBUC = 28U,

    // Group 6: Stack & Subroutine
    PUSH     = 29U,
    POP      = 30U,
    PUSHM    = 31U,
    POPM     = 32U,
    CALL     = 33U,
    RET      = 34U,
} opcode_t;
