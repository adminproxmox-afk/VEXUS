# Architecture

## Development plan
1. Define the CPU state and ISA encoding; make the initial interpreter build and test.
2. Add memory operations and flags with explicit semantics.
3. Add control flow and stack with bounds checks.
4. Implement the assembler, labels, diagnostics and versioned `.vcore` format.
5. Add binary loading, command-line execution and instruction limits.
6. Add debugger facilities (step, breakpoints, registers and memory inspection).
7. Expand tests, portability checks and documentation.

Each milestone is merged only after it builds and its behavior is covered by tests. Current milestone: CPU state, 16 32-bit registers, PC, 64 KiB RAM, NOP/MOV/ADD/SUB/HALT.

## Initial CPU
Sixteen unsigned 32-bit general registers R0–R15, a 32-bit word-indexed PC, 64 KiB byte-addressable RAM, and halt/stop state. Arithmetic wraps modulo 2^32. There is no flags register behavior yet. The fixed instruction array is an interim execution container; RAM is present for upcoming load/store operations. Instruction PC addresses instruction slots, not bytes.
