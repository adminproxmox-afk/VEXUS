#include "cpu.h"

#include <string.h>

void vcore_cpu_init(VcoreCpu *cpu) {
  if (cpu != NULL) {
    memset(cpu, 0, sizeof(*cpu));
  }
}

bool vcore_load_program(VcoreCpu *cpu, const VcoreInstruction *program,
                        size_t count) {
  if (cpu == NULL || (program == NULL && count != 0u) ||
      count > VCORE_MAX_PROGRAM_SIZE) {
    return false;
  }

  if (count > 0u) {
    memcpy(cpu->program, program, count * sizeof(*program));
  }

  cpu->program_size = count;
  cpu->pc = 0u;
  cpu->halted = false;
  cpu->stop_reason = VCORE_STOP_NONE;
  return true;
}

static VcoreStopReason stop_cpu(VcoreCpu *cpu, VcoreStopReason reason) {
  cpu->halted = true;
  cpu->stop_reason = reason;
  return reason;
}

VcoreStopReason vcore_step(VcoreCpu *cpu) {
  if (cpu == NULL) {
    return VCORE_STOP_PROGRAM_BOUNDS;
  }
  if (cpu->halted) {
    return cpu->stop_reason;
  }
  if ((size_t)cpu->pc >= cpu->program_size) {
    return stop_cpu(cpu, VCORE_STOP_PROGRAM_BOUNDS);
  }

  const VcoreInstruction instruction = cpu->program[cpu->pc];
  const bool needs_destination = instruction.opcode == VCORE_OP_MOV_IMM ||
                                 instruction.opcode == VCORE_OP_MOV_REG ||
                                 instruction.opcode == VCORE_OP_ADD ||
                                 instruction.opcode == VCORE_OP_SUB;
  const bool needs_source = instruction.opcode == VCORE_OP_MOV_REG ||
                            instruction.opcode == VCORE_OP_ADD ||
                            instruction.opcode == VCORE_OP_SUB;

  if ((needs_destination && instruction.a >= VCORE_REGISTER_COUNT) ||
      (needs_source && instruction.b >= VCORE_REGISTER_COUNT)) {
    return stop_cpu(cpu, VCORE_STOP_INVALID_REGISTER);
  }

  ++cpu->pc;
  switch ((VcoreOpcode)instruction.opcode) {
  case VCORE_OP_NOP:
    break;
  case VCORE_OP_MOV_IMM:
    cpu->registers[instruction.a] = instruction.immediate;
    break;
  case VCORE_OP_MOV_REG:
    cpu->registers[instruction.a] = cpu->registers[instruction.b];
    break;
  case VCORE_OP_ADD:
    cpu->registers[instruction.a] += cpu->registers[instruction.b];
    break;
  case VCORE_OP_SUB:
    cpu->registers[instruction.a] -= cpu->registers[instruction.b];
    break;
  case VCORE_OP_HALT:
    return stop_cpu(cpu, VCORE_STOP_HALT);
  default:
    return stop_cpu(cpu, VCORE_STOP_INVALID_OPCODE);
  }

  return cpu->stop_reason;
}

VcoreStopReason vcore_run(VcoreCpu *cpu, uint64_t instruction_limit,
                          uint64_t *steps_executed) {
  uint64_t steps = 0u;
  if (steps_executed != NULL) {
    *steps_executed = 0u;
  }
  if (cpu == NULL) {
    return VCORE_STOP_PROGRAM_BOUNDS;
  }

  while (!cpu->halted && steps < instruction_limit) {
    (void)vcore_step(cpu);
    ++steps;
  }
  if (!cpu->halted) {
    (void)stop_cpu(cpu, VCORE_STOP_STEP_LIMIT);
  }
  if (steps_executed != NULL) {
    *steps_executed = steps;
  }
  return cpu->stop_reason;
}

const char *vcore_stop_reason_string(VcoreStopReason reason) {
  switch (reason) {
  case VCORE_STOP_NONE:
    return "running";
  case VCORE_STOP_HALT:
    return "HALT";
  case VCORE_STOP_INVALID_OPCODE:
    return "invalid opcode";
  case VCORE_STOP_INVALID_REGISTER:
    return "invalid register";
  case VCORE_STOP_PROGRAM_BOUNDS:
    return "program counter out of bounds";
  case VCORE_STOP_STEP_LIMIT:
    return "instruction limit reached";
  default:
    return "unknown";
  }
}
