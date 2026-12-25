# Contributing

Thanks for your interest in contributing to this project. We are building a procedural, minimal, and approachable general-purpose programming language alongside its ISA, ABI, VM, and low-level architecture layers. Because the design is still evolving, clarity and minimalism matter most.

## How to Get Started

1. **Check existing issues and PRs** to see if a bug or idea is already being discussed.
2. **Open an issue first** for new features, ISA/ABI/VM changes, or non-trivial refactors so we can agree on direction before code is written.
3. **Keep changes focused** to one subsystem or goal per pull request.

## Reporting Bugs

Use the **Bug Report** issue template (`.github/ISSUE_TEMPLATE/bug_report.md`) and include:
- A minimal reproduction (small program, test case, or exact command/flags).
- Expected vs. actual behavior against the language, ABI, VM, or target spec.
- Environment details (commit hash, host OS/arch, target arch or VM mode, and build flags).
- Which layer is affected (frontend/parser/semantics, lowering/codegen, VM/bytecode, ABI, ISA, or runtime).

## Proposing Features & Design Changes

Use the **Feature Request** issue template (`.github/ISSUE_TEMPLATE/feature_request.md`). Because this is a minimal procedural language at an early architectural stage:
- **Start with the problem** before proposing syntax, instructions, or ABI fields.
- **Respect minimalism:** Check whether existing constructs, simple conventions, or small helpers already solve the problem.
- **Note low-level trade-offs:** Call out impacts on instruction encoding, calling conventions, registers/stack frames, memory model, determinism, and target portability.

## Pull Request Guidelines

- **Small, reviewable PRs:** Keep PRs narrow and well-scoped rather than bundling unrelated edits.
- **Tests and spec consistency:** Add or update tests for new behavior or bug fixes, and keep docs/specs in sync when semantics, ABI, or ISA rules change.
- **No secrets or generated noise:** Do not commit credentials, tokens, local build artifacts, or unrelated formatting churn.
- **Be clear and constructive:** Explain *why* a change is needed in the PR description, not just *what* changed.
