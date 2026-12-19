#include "cpu.h"
#include <stdio.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"FAIL %s:%d: %s\n",__FILE__,__LINE__,#c); return 1; } } while(0)
int main(void) {
 VcoreCpu c; uint64_t steps; VcoreInstruction p[]={ {VCORE_OP_MOV_IMM,1,0,0,10},{VCORE_OP_MOV_IMM,2,0,0,20},{VCORE_OP_ADD,1,2,0,0},{VCORE_OP_SUB,1,2,0,0},{VCORE_OP_HALT,0,0,0,0} };
 vcore_cpu_init(&c); CHECK(vcore_load_program(&c,p,5)); CHECK(vcore_run(&c,20,&steps)==VCORE_STOP_HALT); CHECK(c.registers[1]==10); CHECK(c.registers[2]==20); CHECK(steps==5);
 vcore_cpu_init(&c); { VcoreInstruction bad={99,0,0,0,0}; CHECK(vcore_load_program(&c,&bad,1)); CHECK(vcore_step(&c)==VCORE_STOP_INVALID_OPCODE); }
 vcore_cpu_init(&c); { VcoreInstruction badreg={VCORE_OP_MOV_IMM,16,0,0,1}; CHECK(vcore_load_program(&c,&badreg,1)); CHECK(vcore_step(&c)==VCORE_STOP_INVALID_REGISTER); }
 vcore_cpu_init(&c); { VcoreInstruction loop={VCORE_OP_NOP,0,0,0,0}; CHECK(vcore_load_program(&c,&loop,1)); CHECK(vcore_run(&c,2,&steps)==VCORE_STOP_PROGRAM_BOUNDS); }
 puts("All VCORE tests passed"); return 0;
}
