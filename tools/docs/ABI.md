# ABI Documentation

## Table of Contents
- [ABI Documentation](#abi-documentation)
  - [Table of Contents](#table-of-contents)
  - [Data Representation](#data-representation)
  - [Memory Model](#memory-model)
    - [Primary Memory](#primary-memory)
  - [Binary Format \& Layout](#binary-format--layout)
    - [Header](#header)
  - [Register Conventions](#register-conventions)
    - [Register Information](#register-information)
    - [Reserved Registers](#reserved-registers)
    - [Other Registers](#other-registers)
  - [Calling Conventions](#calling-conventions)
    - [Argument Passing](#argument-passing)
    - [Return Values](#return-values)
    - [Register Preservation](#register-preservation)
    - [Stack-Based Arguments \& Returns](#stack-based-arguments--returns)
    - [Stack](#stack)
  - [System Call](#system-call)
    - [SCC Usage](#scc-usage)
    - [Syscall Usage](#syscall-usage)
    - [Codes](#codes)
  - [Syscall Documentation](#syscall-documentation)
    - [write](#write)
    - [read](#read)
    - [flush](#flush)
    - [open](#open)
    - [close](#close)
    - [stat](#stat)
    - [fstat](#fstat)
    - [fsctl](#fsctl)
    - [seek](#seek)
    - [alloc](#alloc)
    - [free](#free)
    - [clock](#clock)
    - [info](#info)
  - [Exception Codes](#exception-codes)


## Data Representation
**Type**: Unsigned integer
**Size**: `8` bytes (`64-bit`)
**Alignment**: `8` bytes

## Memory Model
**Memory Spaces**
| Name | Purpose | Alignment |
| --- | --- | --- |
| Program (codename: `program`) | Stores program instructions | `4` bytes |
| Primary Memory (codename: `memory` or `mem`) | Heap storage, data storage (.data section) | `8` bytes |
| Constant Data Pool (codename: `rodata`) | Stores Read-Only Constant Data | `8` bytes |

### Primary Memory
* Section 1: Data (Heap Start -> Data End)
* Section 2: Heap (Data End -> Heap End)

## Binary Format & Layout
> 1. Header (64 bytes): `0x0 - 0x3F`
> 2. Instructions (`program`)
> 3. Rodata (`rodata`)
> 4. Data (`data`) 

### Header 
| Bytes | Byte Count | Data Type | Purpose | Details / Info |
| --- | --- | --- | --- | --- |
| `0x00` - `0x07` | 8 | `uint8_t` array | File Identifier | should be `(uint8_t){'L','B','C','F','I','L','E','\0'}` |
| `0x08` - `0x0B` | 4 | `uint32_t` | Instruction Count | should be more than 1 |
| `0x0C` - `0x0F` | 4 | `uint32_t` | Rodata size | can be 0 |
| `0x10` - `0x13` | 4 | `uint32_t`| Data size | can be 0 |
| `0x14` - `0x17` | 4 | `uint32_t` | Entry Point | should be <= Instruction Count |
| `0x18` - `0x3F` | 40 | `uint8_t` array | Padding | Padding |


## Register Conventions
### Register Information
* **Supported Type**: Unsigned integer
* **Size**: `8` byte (`64-bit`)
* **Register Count**: `256`
### Reserved Registers
* **Reserved Registers**: `8` (r0 - r7) : VM Use  / Future Expans 

| Register | Assigned Name | Assigned Role | Permissions (to program) |
| --- | --- | --- | --- |
| `r0` | `PC` | Program Counter | Read Only |
| `r1` | `SP` | Stack Pointer | Read Only | 
| `r2`| `EC` | Exception Register | Read Only |
| `r3` | `FL` | Flag Register | Read Only |
| `r4` | `SCC` | Syscall Code | Read / Write |
| `r5` | `RS1` | Reserved Register | Read / Write |
| `r6` | `RS2` | Reserved Register | Read / Write |
| `r7` | `RS3 ` | Reserved Register | Read / Write |
### Other Registers
* **Argument Registers**: `8` (r8 - r15)
* **Return Registers**: `8` (r16 - r23)
* **Other**: r24 - r255 are left for scratch usage & may have SIMD / other kind of additions.

| Register | Assigned Name | Assigned Role | Permissions (to program) |
| --- | --- | --- | --- |
| `r8` | `ARG0` | Argument Register | Read / Write |
| `r9` | `ARG1` | Argument Register | Read / Write |
| `r10` | `ARG2` | Argument Register | Read / Write |
| `r11` | `ARG3` | Argument Register | Read / Write |
| `r12` | `ARG4` | Argument Register | Read / Write |
| `r13` | `ARG5` | Argument Register | Read / Write |
| `r14` | `ARG6` | Argument Register | Read / Write |
| `r15` | `ARG7` | Argument Register | Read / Write |
| `r16` | `RET0` | Return Register | Read / Write |
| `r17` | `RET1` | Return Register | Read / Write |
| `r18` | `RET2` | Return Register | Read / Write |
| `r19` | `RET3` | Return Register | Read / Write |
| `r20` | `RET4` | Return Register | Read / Write |
| `r21` | `RET5` | Return Register | Read / Write |
| `r22` | `RET6` | Return Register | Read / Write |
| `r23` | `RET7` | Return Register | Read / Write |


## Calling Conventions

### Argument Passing

- **Register count:** 8
- **Register range:** `r8` – `r15`
- **Passing method:** Register-based
- Arguments are assigned sequentially, starting from `r8`.
- The first argument is passed through `r8`, the second through `r9`, and so on.
- Arguments exceeding the available 8 registers are passed through the stack with 8 byte alignment.
- Argument registers & values (stack) are available to the called function & are read only.

### Return Values

- **Register count:** 8
- **Register range:** `r16` – `r23`
- **Passing method:** Register-based
- Return values are assigned sequentially, starting from `r16`.
- `r16` contains the primary return value.
- `r17` – `r23` can contain additional return values.
- The assembly-level ABI supports up to 8 register return values.
- Bigger returns can also be passed through stack with 8 byte alignment.
- The high-level programming language currently exposes only one return value.


### Register Preservation
- Register preservation rules define which registers must retain their values across function calls.
- The caller is responsible for preserving any caller-saved registers whose values are needed after a call.
- The callee must restore any callee-saved registers it modifies.
- Across a subroutine call (`CALL` / `RET`), registers are divided into VM-managed, caller-saved (volatile), and callee-saved (non-volatile):

| Register Range | Names | Preservation | Rule |
| --- | --- | --- | --- |
| `r0` – `r3` | `PC`, `SP`, `EC`, `FL` | VM-managed | `CALL` and `RET` manage `PC` and `SP`. `EC` and `FL` are not preserved across calls. |
| `r4` – `r7` | `SCC`, `RS1` – `RS3` | Caller-saved | May be modified by the callee or syscalls. Caller must save if needed. |
| `r8` – `r15` | `ARG0` – `ARG7` | Caller-saved | May be freely modified by the callee. Caller must save if needed after `CALL`. |
| `r16` – `r23` | `RET0` – `RET7` | Caller-saved | Overwritten by return values. Caller must save prior values if needed. |
| `r24` – `r127` | Scratch / Temporaries | Caller-saved | May be freely overwritten by the callee without saving. |
| `r128` – `r255` | Saved / Non-volatile | Callee-saved | Must be preserved by the callee. If a callee modifies any register in this range, it must restore the original value before `RET`. |

- **System Calls (`OP_SYS`):** Syscalls only modify `EC` (`r2`) and `ret0`–`ret7` (`r16`–`r23`). Registers `r24`–`r255` are never modified by syscalls.


### Stack-Based Arguments & Returns

When a function receives / returns more than 8 arguments, additional arguments are passed through the VM stack.

The stack follows the VM's defined stack-growth direction, alignment, and calling-frame rules.


### Stack
* Lives in seperate memory region
* Grows Upwared
* Fixed
* Alignment: 8 bytes

## System Call

### SCC Usage
- `SCC` (`r4`) carries the system call code.
- The program must place the desired syscall code in `SCC` before executing `OP_SYS`.
- `SCC` is read by `OP_SYS` to select the system call handler.

### Syscall Usage
- `arg0`–`arg7` (`r8`–`r15`) are strictly for syscall input arguments.
- `ret0`–`ret7` (`r16`–`r23`) are strictly for syscall return values.
- Syscalls Do not edit/work with registers: `r24` - `r255`
- Syscall arguments are passed only through `arg0`–`arg7`; syscall IDs and arguments are not encoded as `OP_SYS` operands.
- After a syscall completes, all eight return registers must be overwritten. Return registers used by that syscall receive their specified values; every unused return register must be set to `0`.
- The meanings and number of arguments and return values are defined separately for each syscall in the code table.
### Codes

| Name | Code | Arguments | Returns | Explanation | Side Effects & Error Codes (`EC`) |
| --- | --- | --- | --- | --- | --- |
| `write` | `0` | `arg0` = fd, `arg1` = flags, `arg2` = data pointer, `arg3` = data size | `ret0` = bytes written | Writes data to the file specified by `fd`, starting from the current offset (`0` by default). | Modifies file, advances offset, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_FD`, `EXC_BAD_ARG`, `EXC_MEM_BOUNDS`, `EXC_IO_ERROR`. See [documentation](#write). |
| `read` | `1` | `arg0` = fd, `arg1` = flags, `arg2` = data pointer, `arg3` = data size | `ret0` = bytes read | Reads data from the file specified by `fd` into memory, starting from the current offset (`0` by default). | Mutates memory at `arg2`, advances file offset, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_FD`, `EXC_BAD_ARG`, `EXC_MEM_BOUNDS`, `EXC_IO_ERROR`. See [documentation](#read). |
| `flush` | `2` | `arg0` = fd | `ret0` = `0` | Flushes buffered data to the file specified by `fd`. | Writes buffered data to host file/stream, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_FD`, `EXC_IO_ERROR`. See [documentation](#flush). |
| `open` | `3` | `arg0` = flags, `arg1` = path pointer (string), `arg2` = string length | `ret0` = fd | Opens a file and returns its file descriptor (`fd`). | Allocates a file descriptor entry in the VM/host table, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_ARG`, `EXC_MEM_BOUNDS`, `EXC_NOT_FOUND`, `EXC_IO_ERROR`. See [documentation](#open). |
| `close` | `4` | `arg0` = fd | `ret0` = `0` | Closes the file specified by `fd`. | Releases the file descriptor entry, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_FD`, `EXC_IO_ERROR`. See [documentation](#close). |
| `stat` | `5` | `arg0` = flags, `arg1` = path pointer (string), `arg2` = string length, `arg3` = stat buffer pointer | `ret0` = `0` | Queries metadata/status for the path and writes a stat struct to `arg3`. | Mutates memory at `arg3`, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_ARG`, `EXC_MEM_BOUNDS`, `EXC_MEM_ALIGN`, `EXC_NOT_FOUND`, `EXC_IO_ERROR`. See [documentation](#stat). |
| `fstat` | `6` | `arg0` = fd, `arg1` = flags, `arg2` = stat buffer pointer | `ret0` = `0` | Queries metadata/status for an open `fd` and writes a stat struct to `arg2`. | Mutates memory at `arg2`, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_FD`, `EXC_BAD_ARG`, `EXC_MEM_BOUNDS`, `EXC_MEM_ALIGN`, `EXC_IO_ERROR`. See [documentation](#fstat). |
| `fsctl` | `7` | `arg0` = fd, `arg1` = request/command id, `arg2` = arg pointer / value | `ret0` = command result or `0` | Executes a filesystem or file-descriptor control operation. | Depends on command; may mutate memory at `arg2` or host state, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_FD`, `EXC_BAD_ARG`, `EXC_MEM_BOUNDS`, `EXC_MEM_ALIGN`, `EXC_IO_ERROR`. See [documentation](#fsctl). |
| `seek` | `8` | `arg0` = whence, `arg1` = fd, `arg2` = offset | `ret0` = new byte offset (`u64`) | Updates the read/write offset for the file specified by `fd` relative to `whence`. | Updates file offset state, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_FD`, `EXC_BAD_ARG`, `EXC_IO_ERROR`. See [documentation](#seek). |
| `alloc` | `9` | `arg0` = bytes | `ret0` = allocated pointer (`0` if failed), `ret1` = bytes allocated | Allocates heap memory from the arena. | Increases heap usage / advances arena cursor, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_OUT_OF_MEMORY`, `EXC_BAD_ARG`. See [documentation](#alloc). |
| `free` | `10` | `arg0` = pointer | `ret0` = `0` | Frees previously allocated arena/heap memory. | May reclaim or decrease heap space; invalidates prior pointer(s), sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_ARG`, `EXC_MEM_ALIGN`, `EXC_MEM_BOUNDS`. See [documentation](#free). |
| `clock` | `11` | `arg0` = clock type | `ret0` = timestamp (`u64`) | Reads the current clock or timestamp from the host. | Sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_ARG`, `EXC_IO_ERROR`. See [documentation](#clock). |
| `info` | `12` | `arg0` = query id, `arg1` = data pointer | `ret0` = bytes written or `0` | Queries VM/runtime information and writes the result to `arg1`. | Mutates memory at `arg1`, sets `EC = 0` (`EXC_NONE`) on success. Errors: `EXC_BAD_ARG`, `EXC_MEM_BOUNDS`, `EXC_MEM_ALIGN`, `EXC_IO_ERROR`. See [documentation](#info). |



## Syscall Documentation

All syscalls follow the [System Call](#system-call) conventions:
- Syscall code is placed in `SCC` (`r4`) before `OP_SYS`.
- Arguments are passed in `arg0`–`arg7` (`r8`–`r15`), and return payloads come back in `ret0`–`ret7` (`r16`–`r23`).
- `EC` (`r2`) stores the status/exception code: `0` (`EXC_NONE`) means success, and a non-zero `EXC_*` code indicates an error.
- All return registers (`ret0`–`ret7`) are overwritten on syscall return, with unused return registers set to `0`.
- All pointers, sizes, and offsets are `u64` (`8` bytes).
- Passing an unknown syscall code in `SCC` sets `EC = EXC_BAD_SYSCALL` and zeroes `ret0`–`ret7`.

### write
Writes up to `data size` bytes from guest memory into the target associated with `fd`.

- **Inputs**
  - `arg0` (`fd`): Target file or stream descriptor.
  - `arg1` (`flags`): Write flags (`0` for default behavior).
  - `arg2` (`data pointer`): Guest memory address of the source buffer.
  - `arg3` (`data size`): Number of bytes to write.
- **Outputs**
  - `ret0`: Number of bytes written (`u64`).
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Modifies target file/stream data, advances the file offset by the number of bytes written, and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_FD`: Invalid, closed, or non-writable `fd`.
  - `EXC_BAD_ARG`: Unsupported or invalid `flags`.
  - `EXC_MEM_BOUNDS`: `data pointer` + `data size` exceeds valid guest memory bounds.
  - `EXC_IO_ERROR`: Host write failure (sets `ret0` to bytes written before failure, or `0` if none).

### read
Reads up to `data size` bytes from the target associated with `fd` into guest memory.

- **Inputs**
  - `arg0` (`fd`): Source file or stream descriptor.
  - `arg1` (`flags`): Read flags (`0` for default behavior).
  - `arg2` (`data pointer`): Guest memory address of the destination buffer.
  - `arg3` (`data size`): Maximum number of bytes to read.
- **Outputs**
  - `ret0`: Number of bytes read (`u64`; `0` at EOF or when `data size` is `0`).
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Writes bytes into guest memory starting at `arg2`, advances the file offset by the number of bytes read, and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_FD`: Invalid, closed, or non-readable `fd`.
  - `EXC_BAD_ARG`: Unsupported or invalid `flags`.
  - `EXC_MEM_BOUNDS`: `data pointer` + `data size` exceeds valid guest memory bounds.
  - `EXC_IO_ERROR`: Host read failure.

### flush
Flushes any buffered output associated with `fd` to the underlying host target.

- **Inputs**
  - `arg0` (`fd`): Target file or stream descriptor.
- **Outputs**
  - `ret0`: `0`.
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Writes buffered data to the underlying host file/stream and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_FD`: Invalid or closed `fd`.
  - `EXC_IO_ERROR`: Host flush failure.

### open
Opens a path in the host/VM filesystem and allocates a file descriptor.

- **Inputs**
  - `arg0` (`flags`): Open mode and option flags.
  - `arg1` (`path pointer`): Guest memory address of the path string.
  - `arg2` (`string length`): Byte length of the path string.
- **Outputs**
  - `ret0`: Allocated file descriptor (`fd`) on success, or `0` on failure.
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Allocates a file descriptor entry in the VM/host table (and may create/truncate a file depending on `flags`) and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_ARG`: Invalid `flags`, zero-length path (if disallowed), or invalid string parameters.
  - `EXC_MEM_BOUNDS`: `path pointer` + `string length` exceeds valid guest memory bounds.
  - `EXC_NOT_FOUND`: Path does not exist (when creation is not requested).
  - `EXC_IO_ERROR`: Permission denied, descriptor table exhausted, or host open failure.

### close
Closes an open file descriptor and releases its entry.

- **Inputs**
  - `arg0` (`fd`): File descriptor to close.
- **Outputs**
  - `ret0`: `0`.
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Releases the file descriptor entry and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_FD`: Invalid or already-closed `fd`.
  - `EXC_IO_ERROR`: Host close failure.

### stat
Queries file/path metadata into a guest memory structure.

- **Inputs**
  - `arg0` (`flags`): Lookup flags.
  - `arg1` (`path pointer`): Guest memory address of the path string.
  - `arg2` (`string length`): Byte length of the path string.
  - `arg3` (`stat buffer pointer`): Guest memory address where metadata is written.
- **Outputs**
  - `ret0`: `0`.
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Mutates guest memory at `arg3` and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_ARG`: Invalid `flags` or path string length.
  - `EXC_MEM_BOUNDS`: Path string or stat buffer exceeds valid guest memory bounds.
  - `EXC_MEM_ALIGN`: `stat buffer pointer` is not `8`-byte aligned.
  - `EXC_NOT_FOUND`: Target path does not exist.
  - `EXC_IO_ERROR`: Host metadata query failure.

### fstat
Queries metadata for an already-opened file descriptor into a guest memory structure.

- **Inputs**
  - `arg0` (`fd`): Open file descriptor.
  - `arg1` (`flags`): Query flags (`0` if unused).
  - `arg2` (`stat buffer pointer`): Guest memory address where metadata is written.
- **Outputs**
  - `ret0`: `0`.
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Mutates guest memory at `arg2` and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_FD`: Invalid or closed `fd`.
  - `EXC_BAD_ARG`: Invalid `flags`.
  - `EXC_MEM_BOUNDS`: `stat buffer pointer` + struct size exceeds valid guest memory bounds.
  - `EXC_MEM_ALIGN`: `stat buffer pointer` is not `8`-byte aligned.
  - `EXC_IO_ERROR`: Host metadata query failure.

### fsctl
Performs a control or device/file operation on `fd`.

- **Inputs**
  - `arg0` (`fd`): Target file or stream descriptor.
  - `arg1` (`request` / `cmd`): Control command identifier.
  - `arg2` (`arg`): Command-specific argument (pointer or scalar value).
- **Outputs**
  - `ret0`: Command-specific result or `0`.
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Depends on `cmd`; may mutate memory at `arg2` or host state, and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_FD`: Invalid or closed `fd`.
  - `EXC_BAD_ARG`: Unsupported `cmd` or invalid argument value.
  - `EXC_MEM_BOUNDS`: Pointer in `arg2` (when used) exceeds valid guest memory bounds.
  - `EXC_MEM_ALIGN`: Pointer in `arg2` (when used) is not `8`-byte aligned.
  - `EXC_IO_ERROR`: Host control operation failure.

### seek
Updates the current byte offset of `fd` relative to `whence`.

- **Inputs**
  - `arg0` (`whence`): Reference origin (`SEEK_SET`, `SEEK_CUR`, or `SEEK_END`).
  - `arg1` (`fd`): Target file descriptor.
  - `arg2` (`offset`): Byte offset (`u64`).
- **Outputs**
  - `ret0`: Resulting byte offset (`u64`).
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Updates file offset state and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_FD`: Invalid, closed, or non-seekable `fd`.
  - `EXC_BAD_ARG`: Invalid `whence` value or invalid resulting offset.
  - `EXC_IO_ERROR`: Host seek failure.

### alloc
Allocates `bytes` of memory from the VM heap arena.

- **Inputs**
  - `arg0` (`bytes`): Requested allocation size in bytes.
- **Outputs**
  - `ret0`: Allocated guest memory pointer (`0` if failed).
  - `ret1`: Actual bytes allocated (`u64`; `0` if failed).
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Increases heap usage / advances arena cursor and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_OUT_OF_MEMORY`: Heap arena does not have enough remaining space.
  - `EXC_BAD_ARG`: Invalid size request (for example, `bytes == 0` if disallowed).

### free
Releases a previously allocated heap pointer.

- **Inputs**
  - `arg0` (`pointer`): Pointer previously returned by `alloc`.
- **Outputs**
  - `ret0`: `0`.
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - May reclaim or decrease heap space, invalidates prior pointer(s), and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_ARG`: Pointer is not a valid active heap allocation (e.g., `0` or double-free).
  - `EXC_MEM_ALIGN`: Pointer is not `8`-byte aligned.
  - `EXC_MEM_BOUNDS`: Pointer lies outside the heap region.

### clock
Reads a clock or timestamp value from the host.

- **Inputs**
  - `arg0` (`clock type`): Clock source selector.
- **Outputs**
  - `ret0`: Timestamp value (`u64`).
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Sets `EC` (`EXC_NONE` on success).
- **Error Codes (`EC`)**
  - `EXC_BAD_ARG`: Unknown or unsupported `clock type`.
  - `EXC_IO_ERROR`: Host clock query failed.

### info
Queries VM or runtime metadata/statistics into guest memory.

- **Inputs**
  - `arg0` (`query id`): Identifier specifying what runtime/VM information to query.
  - `arg1` (`data pointer`): Guest memory address where the result data is written.
- **Outputs**
  - `ret0`: Bytes written (`u64`) or `0`.
  - `EC`: `EXC_NONE` (`0`) on success, or error code on failure.
- **Side Effects**
  - Mutates guest memory at `arg1` and updates `EC`.
- **Error Codes (`EC`)**
  - `EXC_BAD_ARG`: Unknown or unsupported `query id`.
  - `EXC_MEM_BOUNDS`: `data pointer` + output size exceeds valid guest memory bounds.
  - `EXC_MEM_ALIGN`: `data pointer` is not `8`-byte aligned.
  - `EXC_IO_ERROR`: Runtime/host query failed.


## Exception Codes

`EC` (`r2`) stores `0` when no exception or syscall error occurs, and a non-zero exception code when an instruction or syscall faults.

| Code | Name | Source | Description | Typical Recovery / Behavior |
| --- | --- | --- | --- | --- |
| `0` | `EXC_NONE` | Both | No exception or error occurred (`OK`). | Normal execution continues. |
| `1` | `EXC_DIV_ZERO` | ISA | Division or remainder operation with a zero divisor (`OP_UDIV`, `OP_UREM`). | Halts or traps to exception handling; result register is `0`. |
| `2` | `EXC_INVALID_OP` | ISA | Unrecognized opcode or invalid instruction encoding. | Halts or traps to exception handling. |
| `3` | `EXC_MEM_BOUNDS` | Both | Memory access or pointer + length range outside valid guest memory bounds. | Halts or fails syscall (`ret0 = 0` where applicable). |
| `4` | `EXC_MEM_ALIGN` | Both | Misaligned memory access where required alignment is violated. | Halts or fails syscall. |
| `5` | `EXC_STACK_OVERFLOW` | ISA / ABI | Stack exceeded its fixed region bounds (e.g., `PUSH`, `PUSHM`, `CALL`). | Halts or traps to exception handling. |
| `6` | `EXC_STACK_UNDERFLOW` | ISA / ABI | Stack popped or returned past its base/empty boundary (e.g., `POP`, `POPM`, `RET`). | Halts or traps to exception handling. |
| `7` | `EXC_BAD_SYSCALL` | ABI | `SCC` (`r4`) contains an unsupported or invalid syscall code on `OP_SYS`. | Fails syscall with `ret0`–`ret7` zeroed. |
| `8` | `EXC_BAD_FD` | ABI | File descriptor (`fd`) is invalid, out of range, closed, or lacks required mode/permission. | Fails file syscall; leaves descriptor table intact. |
| `9` | `EXC_NOT_FOUND` | ABI | Target path or resource does not exist (e.g., `open`, `stat`). | Fails path syscall; no descriptor allocated. |
| `10` | `EXC_IO_ERROR` | ABI | Host I/O, filesystem, or clock/runtime operation failed. | Fails syscall; partial state may depend on call. |
| `11` | `EXC_OUT_OF_MEMORY` | ABI | Heap arena could not satisfy an `alloc` request or invalid size was passed. | `alloc` returns `ret0 = 0`, `ret1 = 0`. |
| `12` | `EXC_BAD_ARG` | ABI | Invalid flag, `whence`, command ID, query ID, or pointer passed to a syscall. | Fails syscall without mutating target state. |
