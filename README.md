<p align="center">
  <img src="images/lumini_trans.png" alt="256x256" width="256" height="256">
</p>   

<h1 align="center"> Lumini Programming Language </h1>

Lumini is a procedural, minimal, and approachable general-purpose programming language offering zero-cost, high-level abstractions alongside low-level control. Built for memory safety, predictable error handling, and raw speed, Lumini is designed to feel instantly familiar to developers coming from C, C++, Rust, Python, Ruby, and Lua while remaining accessible to beginners.

### Key Highlights
* **Multi-Target Execution:** Run code instantly via the **Bytecode VM** (with interactive **REPL** and **Debug Mode**) or compile Ahead-of-Time (AOT) to **Assembly** and standalone **Machine Binaries**.
* **Zero-Cost Abstractions & Low-Level Control:** Write clean, expressive code without sacrificing bare-metal performance.
* **Safety & Reliability:** Engineered around strong memory safety guarantees and explicit, ergonomic error handling.

## Roadmap & Progress

<p align="center">
  <i>First Release Roadmap · 2026–2027</i>
  <br>
  <b>From architectural foundations to a functional programming language.</b>
</p>

---
<details open>
<summary>📁 Phase 01 — Core Architecture &amp; Specifications</summary>

*Establish the foundations of the Lumini ecosystem.*

- [x] Instruction Set Architecture (ISA) v0.1
- [x] Application Binary Interface (ABI) v0.1
- [x] ISA documentation
- [x] ABI documentation
- [ ] Finalize and validate register conventions
- [ ] Define memory layout and memory management rules
- [ ] Specify exception propagation and handling
- [ ] Define the binary file format (LBC)
  - [ ] File header and metadata
  - [ ] Instruction section
  - [ ] Read-only data section
  - [ ] Initialized data section
  - [ ] Format validation and versioning

</details>

<details>
<summary>📁 Phase 02 — Core Shared Libraries</summary>

*Build reusable infrastructure for all Lumini tools.*

- [ ] File Format Manager
  - [ ] Binary file reader / loader
  - [ ] Binary file writer
  - [ ] Header and section validation
  - [ ] Format inspection utilities
- [ ] Assembly Library
  - [ ] Instruction representation
  - [ ] Instruction encoding
  - [ ] Instruction decoding
  - [ ] Operand and register utilities
- [ ] Shared error and diagnostic system
- [ ] Common utilities and data structures
- [ ] Unit tests for shared components

</details>

<details>
<summary>📁 Phase 03 — Assembler (`las`)</summary>

*Transform human-readable assembly into executable bytecode.*

- [ ] Define Lumini Assembly syntax
- [ ] Implement lexical analysis
- [ ] Implement assembly parsing
- [ ] Implement labels and symbol resolution
- [ ] Implement instruction encoding
- [ ] Implement section and data handling
- [ ] Generate valid LBC files
- [ ] Add assembler diagnostics and error reporting
- [ ] Build assembler test suite
- [ ] Assemble and execute a basic program

</details>

<details>
<summary>📁 Phase 04 — Virtual Machine (`lvm`)</summary>

*Bring the Lumini ISA to life.*

- [ ] Implement VM initialization and configuration
- [ ] Implement register management
- [ ] Implement separated memory regions
  - [ ] Program space
  - [ ] Primary memory
  - [ ] Stack
  - [ ] Read-only data
- [ ] Implement instruction fetch and decode
- [ ] Implement instruction execution
- [ ] Implement arithmetic and logical operations
- [ ] Implement jumps, branches and comparisons
- [ ] Implement stack and subroutine operations
- [ ] Implement syscall interface
- [ ] Implement exception handling
- [ ] Implement LBC loading and validation
- [ ] Add execution tests and regression tests
- [ ] Build a functional command-line VM

</details>

<details>
<summary>📁 Phase 05 — Runtime &amp; Developer Experience</summary>

*Make Lumini practical to develop and debug.*

- [ ] Runtime support library
- [ ] Standard I/O support
- [ ] Memory allocation interface
- [ ] File and system information interfaces
- [ ] Interactive REPL
- [ ] Debug mode
  - [ ] Register inspection
  - [ ] Memory inspection
  - [ ] Instruction stepping
  - [ ] Exception inspection
- [ ] Useful runtime diagnostics

</details>

<details>
<summary>📁 Phase 06 — Language Design &amp; Compiler</summary>

*Develop the high-level Lumini programming language.*

- [ ] Finalize language syntax and grammar
- [ ] Define primitive and compound data types
- [ ] Define variables and constants
- [ ] Define expressions and operators
- [ ] Define control-flow constructs
- [ ] Define functions and procedure calls
- [ ] Define scopes and visibility
- [ ] Define type checking and semantic rules
- [ ] Define memory management semantics
- [ ] Define error handling semantics
- [ ] Implement lexer and parser
- [ ] Implement semantic analysis
- [ ] Implement intermediate representation (IR)
- [ ] Implement IR optimization passes
- [ ] Implement bytecode generation
- [ ] Integrate compiler output with the VM
- [ ] Build compiler test suite

</details>

<details>
<summary>📁 Phase 07 — AOT Compilation &amp; Native Targets</summary>

*Extend Lumini beyond virtual-machine execution.*

- [ ] Design native target architecture
- [ ] Define target-specific code generation
- [ ] Implement assembly generation
- [ ] Implement native object generation
- [ ] Implement object file handling
- [ ] Implement linking support
- [ ] Generate standalone machine binaries
- [ ] Validate calling conventions and ABI compatibility
- [ ] Add native execution tests

</details>

<details>
<summary>📁 Phase 08 — Testing, Stability &amp; First Release</summary>

*Prepare the first public release of Lumini.*

- [ ] End-to-end toolchain testing
- [ ] Cross-component compatibility testing
- [ ] Memory safety and bounds validation
- [ ] Error handling and edge-case testing
- [ ] Performance benchmarking
- [ ] Fix critical bugs and regressions
- [ ] Complete installation and build instructions
- [ ] Complete language reference documentation
- [ ] Add working examples and tutorials
- [ ] Prepare release binaries and source packages
- [ ] Publish Lumini v0.1.0

</details>   
---

<p >
  <b>Development Status: Early Architecture / Active Development</b>
  <br>
  <i>Milestones are subject to revision as the architecture evolves.</i>
</p>


### Contributing & License
### Contributing

Contributions from developers of all experience levels are welcome!
- Help improve the architecture, tooling, documentation, and testing.
- Report bugs, suggest features, or discuss improvements.
- Follow the project's development conventions and contribution guidelines.
- Major architectural changes should be discussed before implementation.

For contribution instructions, development guidelines, and workflow, see **[CONTRIBUTING.md](CONTRIBUTING.md)**.

Every contribution helps make Lumini better.
The language, specifications, standard library, tooling, documentation & everything else are open-source under the **Apache 2.0 License**.


> [!WARNING]
> Lumini is currently an early-stage prototype. Syntax, internals, and APIs are subject to rapid change.

