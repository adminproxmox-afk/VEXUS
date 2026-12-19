#ifndef VCORE_ASSEMBLER_H
#define VCORE_ASSEMBLER_H
#include "cpu.h"
#include <stdbool.h>
#include <stddef.h>
bool vcore_assemble(const char *source, VcoreInstruction *out, size_t capacity,
                    size_t *count, char *error, size_t error_capacity);
#endif
