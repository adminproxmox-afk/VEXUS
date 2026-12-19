# ISA (milestone 1)

Instruction records are in-memory C structs for this milestone: 8-bit opcode, two 8-bit register fields, reserved byte, 32-bit immediate. This is not yet the portable on-disk encoding.

| Opcode | Operands | Behavior |
|---|---|---|
| NOP | none | No effect |
| MOV_IMM | destination, immediate | `Rd = immediate` |
| MOV_REG | destination, source | `Rd = Rs` |
| ADD | destination, source | `Rd = Rd + Rs` modulo 2^32 |
| SUB | destination, source | `Rd = Rd - Rs` modulo 2^32 |
| HALT | none | Stop execution successfully |

Each successful fetch advances PC by one instruction before executing. Invalid opcode, register, or PC stops the CPU with a reported reason. A run instruction limit prevents endless execution. Source syntax will use `MOV Rn, immediate`, `MOV Rn, Rm`, `ADD Rn, Rm`, `SUB Rn, Rm`, `HALT`.
