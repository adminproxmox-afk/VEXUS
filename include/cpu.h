#ifndef VCORE_CPU_H
#define VCORE_CPU_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define VCORE_REGISTER_COUNT 16u
#define VCORE_MEMORY_SIZE 65536u
#define VCORE_MAX_PROGRAM_SIZE 1024u

typedef enum {
  VCORE_OP_NOP = 0,
  VCORE_OP_MOV_IMM,
  VCORE_OP_MOV_REG,
  VCORE_OP_ADD,
  VCORE_OP_SUB,
  VCORE_OP_HALT
} VcoreOpcode;
typedef struct {
  uint8_t opcode;
  uint8_t a;
  uint8_t b;
  uint8_t reserved;
  uint32_t immediate;
} VcoreInstruction;
typedef enum {
  VCORE_STOP_NONE = 0,
  VCORE_STOP_HALT,
  VCORE_STOP_INVALID_OPCODE,
  VCORE_STOP_INVALID_REGISTER,
  VCORE_STOP_PROGRAM_BOUNDS,
  VCORE_STOP_STEP_LIMIT
} VcoreStopReason;
typedef struct {
  uint32_t registers[VCORE_REGISTER_COUNT];
  uint32_t pc;
  uint8_t memory[VCORE_MEMORY_SIZE];
  VcoreInstruction program[VCORE_MAX_PROGRAM_SIZE];
  size_t program_size;
  bool halted;
  VcoreStopReason stop_reason;
} VcoreCpu;
void vcore_cpu_init(VcoreCpu *cpu);
bool vcore_load_program(VcoreCpu *cpu, const VcoreInstruction *program,
                        size_t count);
VcoreStopReason vcore_step(VcoreCpu *cpu);
VcoreStopReason vcore_run(VcoreCpu *cpu, uint64_t instruction_limit,
                          uint64_t *steps_executed);
const char *vcore_stop_reason_string(VcoreStopReason reason);
#endif
