#include "cpu.h"
#include <string.h>
void vcore_cpu_init(VcoreCpu *cpu) { if (cpu) { memset(cpu, 0, sizeof(*cpu)); } }
bool vcore_load_program(VcoreCpu *cpu, const VcoreInstruction *program, size_t count) {
 if (!cpu || (!program && count != 0u) || count > VCORE_MAX_PROGRAM_SIZE) return false;
 if (count) memcpy(cpu->program, program, count * sizeof(*program));
 cpu->program_size=count; cpu->pc=0; cpu->halted=false; cpu->stop_reason=VCORE_STOP_NONE; return true;
}
VcoreStopReason vcore_step(VcoreCpu *cpu) {
 if (!cpu) return VCORE_STOP_PROGRAM_BOUNDS;
 if (cpu->halted) return cpu->stop_reason;
 if ((uint64_t)cpu->pc >= (uint64_t)cpu->program_size) { cpu->halted=true; return cpu->stop_reason=VCORE_STOP_PROGRAM_BOUNDS; }
 VcoreInstruction i=cpu->program[cpu->pc];
 if ((i.opcode==VCORE_OP_MOV_IMM || i.opcode==VCORE_OP_MOV_REG || i.opcode==VCORE_OP_ADD || i.opcode==VCORE_OP_SUB) && i.a>=VCORE_REGISTER_COUNT) { cpu->halted=true; return cpu->stop_reason=VCORE_STOP_INVALID_REGISTER; }
 if ((i.opcode==VCORE_OP_MOV_REG || i.opcode==VCORE_OP_ADD || i.opcode==VCORE_OP_SUB) && i.b>=VCORE_REGISTER_COUNT) { cpu->halted=true; return cpu->stop_reason=VCORE_STOP_INVALID_REGISTER; }
 cpu->pc++;
 switch ((VcoreOpcode)i.opcode) {
 case VCORE_OP_NOP: break;
 case VCORE_OP_MOV_IMM: cpu->registers[i.a]=i.immediate; break;
 case VCORE_OP_MOV_REG: cpu->registers[i.a]=cpu->registers[i.b]; break;
 case VCORE_OP_ADD: cpu->registers[i.a]+=cpu->registers[i.b]; break;
 case VCORE_OP_SUB: cpu->registers[i.a]-=cpu->registers[i.b]; break;
 case VCORE_OP_HALT: cpu->halted=true; cpu->stop_reason=VCORE_STOP_HALT; break;
 default: cpu->halted=true; cpu->stop_reason=VCORE_STOP_INVALID_OPCODE; break;
 }
 return cpu->stop_reason;
}
VcoreStopReason vcore_run(VcoreCpu *cpu,uint64_t limit,uint64_t *executed) {
 uint64_t n=0; if (executed) *executed=0; if (!cpu) return VCORE_STOP_PROGRAM_BOUNDS;
 while (!cpu->halted && n<limit) { (void)vcore_step(cpu); n++; }
 if (!cpu->halted) { cpu->halted=true; cpu->stop_reason=VCORE_STOP_STEP_LIMIT; }
 if (executed) *executed=n; return cpu->stop_reason;
}
const char *vcore_stop_reason_string(VcoreStopReason r) { switch(r) {
 case VCORE_STOP_NONE:return "running"; case VCORE_STOP_HALT:return "HALT"; case VCORE_STOP_INVALID_OPCODE:return "invalid opcode"; case VCORE_STOP_INVALID_REGISTER:return "invalid register"; case VCORE_STOP_PROGRAM_BOUNDS:return "program counter out of bounds"; case VCORE_STOP_STEP_LIMIT:return "instruction limit reached"; default:return "unknown"; } }
