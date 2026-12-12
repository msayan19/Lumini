/*
    Describtion : ISA definitions
    Version : 0.1
    Language : GNU C23
    Author : Sayan Malik (https://www.github.com/msayan19)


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
 * NOTE: The ISA Features seperate memory regions for stablity.
 * Regions:
    * Progam Space: Seperate Memory region where the bytecode lives.
    * Memory : Primary Memory holding data & heap.
    * Stack : Stack holding local values & addresses.
    * Constand Memory Pool (rodata) : Separated to not eventualy edit constant data.

 * Alignment Across Regions:
    * 8 byte: Memory, rodata, stack
    * 4 byte: program space
 */

#pragma once


#define ISA_VERSION_MAJOR 0
#define ISA_VERSION_MINOR 1

#include <stdint.h>

typedef union {
    uint64_t u64;
} reg_t;

#define REGISTER_COUNT 256U		// Total Register
#define RESERVED_REGISTERS 8U	// Reserved Registers

// --- Read Only (R0 - R3) ---
#define RPC     0U      // Register: PC (Program COunter)
#define RSP     1U      // Register: SP (Stack Pointer)
#define REC     2U      // Register: EC (Exception Code)
#define RFLAG   3U      // Register: FLAG

// --- Read & Write (R4 - R7) ---
#define RA      4U      // Register: Address
#define RT      5U      // Register: Temporary
#define RR0     6U      // Register: Reserved 0
#define RR1     7U		// Register: Reserved 1

typedef struct {
    uint8_t op;		// Opcode
    uint8_t ra;		// Operand A
    uint8_t rb;		// Operand B
    uint8_t rc;		// Operand C
} instruction_t;

typedef enum : uint8_t {
    OP_NOP,
    OP_TERM,       // Terminate Execution
    OP_SYS,        // System Call

    OP_LMU,         // Load Unsigned
    OP_SMU,         // Store Unsigned
    OP_LCU,         // Load from constant pool unsigned (rodata)
    OP_LIU,         // Load immediate from instruction (unsigned)

    OP_CR,         // Copy Register
    OP_ZR,         // Zero Register (fill with 0)

    OP_UADD,       // Unsigned Addition
    OP_USUB,       // Unsigned Substraction
    OP_UMUL,       // Unsigned Multiplication
    OP_UDIV,       // Unsigned Division
    OP_UREM,       // Unsigned Remainder

    OP_SL,         // Shift Left
    OP_SR,         // Shift Right

    OP_AND,        // bitwise AND
    OP_OR,         // bitwise OR
    OP_NOT,        // bitwise NOT
    OP_XOR,        // bitwise XOR

    OP_CUE,        // Conditional Unsigned Equality
    OP_CUG,        // Conditional Unsigned Greater
    OP_CUL,        // Conditional Unsigned Less

    OP_J,          // Jump (Absolute address)
    OP_JI,         // Jump Immediate (Instruction Addressed)

    OP_RBEC,       // Relative Branch on Equal Conditions
    OP_RBUC,       // Relative Branch on Unequal Conditions

    OP_IRBEC,      // Immediate Relative Branch on Equal Conditions
    OP_IRBUC,      // Immediate Relative Branch on Unequal Conditions

    PUSH,          // Push to stack
    POP,           // Pop from stack
    PUSHM,         // Push multiple
    POPM,          // Pop multiple
    CALL,          // Call a subroutine
    RET,           // Return from a subroutine
} opcode_t;
