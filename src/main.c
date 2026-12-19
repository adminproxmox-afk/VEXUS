#include "cpu.h"
#include <inttypes.h>
#include <stdio.h>

int main(void) 
{
 const VcoreInstruction demo[]={ {VCORE_OP_MOV_IMM,1,0,0,10}, {VCORE_OP_MOV_IMM,2,0,0,20}, {VCORE_OP_ADD,1,2,0,0}, {VCORE_OP_HALT,0,0,0,0} };
 VcoreCpu cpu; 
 uint64_t steps=0; 
 vcore_cpu_init(&cpu);
 if (!vcore_load_program(&cpu,demo,sizeof(demo)/sizeof(demo[0]))) return 1;
 VcoreStopReason reason=vcore_run(&cpu,100,&steps);
 printf("R1=%" PRIu32 " | stop=%s | steps=%" PRIu64 "\n",cpu.registers[1],vcore_stop_reason_string(reason),steps);
 return reason==VCORE_STOP_HALT && cpu.registers[1]==30u ? 0 : 1;
}
