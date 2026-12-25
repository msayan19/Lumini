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
  - [E. *Configurations*](#e-configurations)

## A. *Registers*

* **Supported Type**: Unsigned integer
* **Size**: `8` byte (`64-bit`)
* **Register Count**: `256`
* **VM Reserved**: `8` (r0 - r7)

## B. *Instruction*
**Size**: `4` bytes (`32-bit`) - fixed size

**Operands**
| Byte Offset | Name | Purpose |
| --- | --- | --- |
| `0` | `op` (Opcode) | Stores Operation being executed |
| `1` | `ra` (Operand A) | Stores Register Index / Data |
| `2` | `rb` (Operand B) | Stores Register Index / Data |
| `3` | `rc` (Operand C) | Stores Register Index / Data |

* if `imm16` is used. it uses last 2 bytes of instruction. (rb & rc).
* if `imm24` is used. it uses last 3 bytes of instruction. (ra,rb & rc).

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
| `OP_SYS` | None | Executes the system call identified by `SCC` (`r4`) | Updates `ret0`–`ret7`; unused return registers are zeroed |
| `OP_LM` | `ra`, `rb` | Loads value from address in `rb` into `ra` | None |
| `OP_SM` | `ra`, `rb` | Stores value from `ra` into address in `rb` | Modifies memory |
| `OP_LC` | `ra`, `rb` | Loads constant pool entry `rb` into `ra` | None |
| `OP_LI` | `ra`, `imm16` | Loads immediate value into `ra` | None |
| `OP_CR` | `ra`, `rb` | Copies register `rb` content to `ra` | None |
| `OP_ZR` | `ra` | Sets register `ra` to `0` | None |
| `OP_UADD` | `ra`, `rb`, `rc` | Computes `rb + rc`, stores in `ra` | Updates `FL` |
| `OP_USUB` | `ra`, `rb`, `rc` | Computes `rb - rc`, stores in `ra` | Updates `FL` |
| `OP_UMUL` | `ra`, `rb`, `rc` | Computes `rb * rc`, stores in `ra` | Updates `FL` |
| `OP_UDIV` | `ra`, `rb`, `rc` | Computes `rb / rc`, stores in `ra` | Updates `FL` |
| `OP_UREM` | `ra`, `rb`, `rc` | Computes `rb % rc`, stores in `ra` | Updates `FL` |
| `OP_SL` | `ra`, `rb`, `rc` | Shifts `rb` left by `rc`, stores in `ra` | None |
| `OP_SR` | `ra`, `rb`, `rc` | Shifts `rb` right by `rc`, stores in `ra` | None |
| `OP_AND` | `ra`, `rb`, `rc` | Bitwise AND of `rb` and `rc`, stores in `ra` | None |
| `OP_OR` | `ra`, `rb`, `rc` | Bitwise OR of `rb` and `rc`, stores in `ra` | None |
| `OP_NOT` | `ra`, `rb` | Bitwise NOT of `rb`, stores in `ra` | None |
| `OP_XOR` | `ra`, `rb`, `rc` | Bitwise XOR of `rb` and `rc`, stores in `ra` | None |
| `OP_CUE` | `ra`, `rb`, `rc` | Sets `ra` if `rb == rc` | Updates `FL` |
| `OP_CUG` | `ra`, `rb`, `rc` | Sets `ra` if `rb > rc` | Updates `FL` |
| `OP_CUL` | `ra`, `rb`, `rc` | Sets `ra` if `rb < rc` | Updates `FL` |
| `OP_J` | `ra` | Sets `PC` to absolute address in `ra` | Modifies `PC` |
| `OP_JI` | `imm24` | Sets `PC` to immediate instruction index | Modifies `PC` |
| `OP_RBEC` | `ra`,`rb` | Relative jump if equal conditions `(FL == reg[ra])`| Modifies `PC` |
| `OP_RBUC` | `ra`,`rb` | Relative jump if unequal conditions `(FL != reg[ra])` | Modifies `PC` |
| `OP_IRBEC` | `ra`, `imm16` | Immediate Relative jump if equal conditions `(FL == reg[ra])`| Modifies `PC` |
| `OP_IRBUC` | `ra`, `imm16` | Immediate Relative jump if unequal conditions `(FL != reg[ra])`| Modifies `PC` |
| `PUSH` | `ra` | Pushes register `ra` onto the stack | Increments `SP`, modifies stack |
| `POP` | `ra` | Pops top of stack into register `ra` | Decrements `SP`, reads stack |
| `PUSHM` | `ra`, `rb`| Pushes registers, starts from `ra`; count: `rb` | Increments `SP`, modifies stack; sets EC to `EXC_INVALID_OP` if `ra+rb` > 256 |
| `POPM` | `ra`, `rb` | Pops registers, starts from `ra`; count: `rb` | Decrements `SP`, reads stack; sets EC to `EXC_INVALID_OP` if `ra+rb` > 256 |
| `CALL` | `ra` | Calls subroutine at address `ra`, saves return address | Modifies `PC`, `SP`, stack memory |
| `RET` | None | Returns from subroutine | Modifies `PC`, `SP` |

## E. *Configurations*
* FL (Flag) register:
* NOTE: the bit 1 if indication is true. 0 if false.

| Bit / Bit Range | Name | Indication | Updated By (opcode) |
| --- | --- | --- | --- |
| 0 | UOF | Unsigned Over Flow | `UADD`,`UMUL` |
| 1 | UUF | Unsigned Under Flow | `USUB` |
| 2 | SOF | Signed Overflow (Reserved For Future) | NONE |
| 3 | SUF | Signed Underflow (Reserved For Future) | NONE |
| 4 | EQ | Equal | `CUE` |
| 5 | GT | Greater Than | `CUG` |
| 6 | LT | Less Than | `CUL` |
| 7 - 63 | Reserved | `-` | `-` |