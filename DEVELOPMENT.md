# Development log

## 2026-12-19 — Milestone 1
- Inspected the target repository: empty except for Git metadata and `.gitattributes`.
- Defined initial encoding as an in-memory instruction record; this deliberately avoids presenting a host-dependent struct dump as a portable binary format.
- Arithmetic uses unsigned 32-bit wraparound. PC counts instruction slots. RAM is 64 KiB and reserved for later memory instructions.
- Implemented and tested CPU initialization, program load, step/run, MOV, ADD, SUB, HALT, invalid op/register handling, PC bounds, and instruction limit.
- Known scope: assembler, persistent binary format, stack, flags, debugger and memory access instructions are subsequent milestones.
