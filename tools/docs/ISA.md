# ISA Documentation
***Version:*** `0.1`

## Table Of Contents
- [ISA Documentation](#isa-documentation)
  - [Table Of Contents](#table-of-contents)
  - [A. *Registers*](#a-registers)
  - [B. *Instruction*](#b-instruction)
  - [C. *Instruction Set*](#c-instruction-set)
    - [System (Group 0)](#system-group-0)
    - [Data \& Register (Group 1)](#data--register-group-1)
    - [Basic Arithmetic (Group 2)](#basic-arithmetic-group-2)
    - [Bitwise \& Shift Operations (Group 3)](#bitwise--shift-operations-group-3)
    - [Conditional (Group 4)](#conditional-group-4)
    - [Jumps \& Branches (Group 5)](#jumps--branches-group-5)
    - [Stack \& Subroutine (Group 6)](#stack--subroutine-group-6)
  - [D. *Assembly \& Behaviour*](#d-assembly--behaviour)

## A. *Registers*

* **Supported Type**: Unsigned integer
* **Size**: `8` byte (`64-bit`)
* **Register Count**: `256`
* **Reserved Registers**: `8`

| Register Index | Name | Purpose | Permission (to program) | VM Use |
| --- | --- | --- | --- | --- |
| `0` | `PC` (Program Counter) | Stores address of next instruction to execute | `Read Only` | Full |
| `1` | `SP` (Stack Pointer) | Stores address of stack's head | `Read Only` | Full |
| `2` | `EC` (Exception Code) | Stores Exception code set by several conditions | `Read Only` | Full |
| `3` | `FLAG` | Stores flags from different operations such as arithmetic or comparison | `Read Only` | Full |
| `4` | `A` (Address) | Stores Memory Addresses | `Read / Write` | Partial |
| `5` | `T` (Temporary) | Stores Temporary Data | `Read / Write` | Partial |
| `6` | `R0` (Reserved 0) | Currently Reserved for future use | `Read / Write` | None (may change on updates) |
| `7` | `R1` (Reserved 1) | Currently Reserved for future use | `Read / Write` | None (may change on updates) |
| `8` to `255` | `R8`, `R9`, ... `R255` | Program's Use (specified by ABI) | `Read / Write` | None |

**NOTE:**
* *Full VM Use* means it is not meant for program's use and are read only.
* *Partial VM Use* means it can be used by VM & program is allowed to read / edit it.
* *None VM Use* means it is not used by VM & is completely free to be used by program.

## B. *Instruction*
**Size**: `4` bytes (`32-bit`) - fixed size

**Operands**
| Byte Offset | Name | Purpose |
| --- | --- | --- |
| `0` | `op` (Opcode) | Stores Operation being executed |
| `1` | `ra` (Operand A) | Stores Register Index |
| `2` | `rb` (Operand B) | Stores Register Index / Data |
| `3` | `rc` (Operand C) | Stores Register Index / Data |


## C. *Instruction Set*

### System (Group 0)
| Opcode Index | Name | Purpose |
| --- | --- | --- |
| `0` | `OP_NOP` | No operation |
| `1` | `OP_TERM` | Terminate Execution |
| `2` | `OP_SYS` | System Call |

### Data & Register (Group 1)
| Opcode Index | Name | Purpose |
| --- | --- | --- |
| `3` | `OP_LM` | Load from memory |
| `4` | `OP_SM` | Store to memory |
| `5` | `OP_LC` | Load from constant pool (`rodata`) |
| `6` | `OP_LI` | Load immediate from instruction |
| `7` | `OP_CR` | Copy Register |
| `8` | `OP_ZR` | Zero Register (fill with 0) |

### Basic Arithmetic (Group 2)
| Opcode Index | Name | Purpose |
| --- | --- | --- |
| `9` | `OP_UADD` | Unsigned Addition |
| `10` | `OP_USUB` | Unsigned Subtraction |
| `11` | `OP_UMUL` | Unsigned Multiplication |
| `12` | `OP_UDIV` | Unsigned Division |
| `13` | `OP_UREM` | Unsigned Remainder |

### Bitwise & Shift Operations (Group 3)
| Opcode Index | Name | Purpose |
| --- | --- | --- |
| `14` | `OP_SL` | Shift Left |
| `15` | `OP_SR` | Shift Right |
| `16` | `OP_AND` | Bitwise AND |
| `17` | `OP_OR` | Bitwise OR |
| `18` | `OP_NOT` | Bitwise NOT |
| `19` | `OP_XOR` | Bitwise XOR |

### Conditional (Group 4)
| Opcode Index | Name | Purpose |
| --- | --- | --- |
| `20` | `OP_CUE` | Conditional Unsigned Equality |
| `21` | `OP_CUG` | Conditional Unsigned Greater |
| `22` | `OP_CUL` | Conditional Unsigned Less |

### Jumps & Branches (Group 5)
| Opcode Index | Name | Purpose |
| --- | --- | --- |
| `23` | `OP_J` | Jump (Absolute address) |
| `24` | `OP_JI` | Jump Immediate (Instruction Addressed) |
| `25` | `OP_RBEC` | Relative Branch on Equal Conditions |
| `26` | `OP_RBUC` | Relative Branch on Unequal Conditions |
| `27` | `OP_IRBEC` | Immediate Relative Branch on Equal Conditions |
| `28` | `OP_IRBUC` | Immediate Relative Branch on Unequal Conditions |

### Stack & Subroutine (Group 6)
| Opcode Index | Name | Purpose |
| --- | --- | --- |
| `29` | `PUSH` | Push to stack |
| `30` | `POP` | Pop from stack |
| `31` | `PUSHM` | Push multiple registers |
| `32` | `POPM` | Pop multiple registers |
| `33` | `CALL` | Call a subroutine |
| `34` | `RET` | Return from a subroutine |

## D. *Assembly & Behaviour*
| Name | Operands | Details | Side Effects |
| --- | --- | --- | --- |
| `OP_NOP` | None | Performs no action | None |
| `OP_TERM` | None | Stops VM execution flow | Halts execution |
| `OP_SYS` | `ra`, `rb` | Triggers a system interrupt or call | Dependent on system routine |
| `OP_LM` | `ra`, `rb` | Loads value from address in `rb` into `ra` | None |
| `OP_SM` | `ra`, `rb` | Stores value from `ra` into address in `rb` | Modifies memory |
| `OP_LC` | `ra`, `rb` | Loads constant pool entry `rb` into `ra` | None |
| `OP_LI` | `ra`, `imm` | Loads immediate value into `ra` | None |
| `OP_CR` | `ra`, `rb` | Copies register `rb` content to `ra` | None |
| `OP_ZR` | `ra` | Sets register `ra` to `0` | None |
| `OP_UADD` | `ra`, `rb`, `rc` | Computes `rb + rc`, stores in `ra` | Updates `FLAG` |
| `OP_USUB` | `ra`, `rb`, `rc` | Computes `rb - rc`, stores in `ra` | Updates `FLAG` |
| `OP_UMUL` | `ra`, `rb`, `rc` | Computes `rb * rc`, stores in `ra` | Updates `FLAG` |
| `OP_UDIV` | `ra`, `rb`, `rc` | Computes `rb / rc`, stores in `ra` | Updates `FLAG` |
| `OP_UREM` | `ra`, `rb`, `rc` | Computes `rb % rc`, stores in `ra` | Updates `FLAG` |
| `OP_SL` | `ra`, `rb`, `rc` | Shifts `rb` left by `rc`, stores in `ra` | None |
| `OP_SR` | `ra`, `rb`, `rc` | Shifts `rb` right by `rc`, stores in `ra` | None |
| `OP_AND` | `ra`, `rb`, `rc` | Bitwise AND of `rb` and `rc`, stores in `ra` | None |
| `OP_OR` | `ra`, `rb`, `rc` | Bitwise OR of `rb` and `rc`, stores in `ra` | None |
| `OP_NOT` | `ra`, `rb` | Bitwise NOT of `rb`, stores in `ra` | None |
| `OP_XOR` | `ra`, `rb`, `rc` | Bitwise XOR of `rb` and `rc`, stores in `ra` | None |
| `OP_CUE` | `ra`, `rb`, `rc` | Sets `ra` if `rb == rc` | Updates `FLAG` |
| `OP_CUG` | `ra`, `rb`, `rc` | Sets `ra` if `rb > rc` | Updates `FLAG` |
| `OP_CUL` | `ra`, `rb`, `rc` | Sets `ra` if `rb < rc` | Updates `FLAG` |
| `OP_J` | `ra` | Sets `PC` to absolute address in `ra` | Modifies `PC` |
| `OP_JI` | `imm` | Sets `PC` to immediate instruction index | Modifies `PC` |
| `OP_RBEC` | `ra`,`rb` | Relative jump if equal conditions `(FLAGS == reg[ra])`| Modifies `PC` |
| `OP_RBUC` | `ra`,`rb` | Relative jump if unequal conditions `(FLAGS != reg[ra])` | Modifies `PC` |
| `OP_IRBEC` | `ra`, `imm` | Immediate Relative jump if equal conditions `(FLAGS == reg[ra])`| Modifies `PC` |
| `OP_IRBUC` | `ra`, `imm` | Immediate Relative jump if unequal conditions `(FLAGS != reg[ra])`| Modifies `PC` |
| `PUSH` | `ra` | Pushes register `ra` onto the stack | Increments `SP`, modifies stack |
| `POP` | `ra` | Pops top of stack into register `ra` | Decrements `SP`, reads stack |
| `CALL` | `ra` | Calls subroutine at address `ra`, saves return address | Modifies `PC`, `SP`, stack memory |
| `RET` | None | Returns from subroutine | Modifies `PC`, `SP` |