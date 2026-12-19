#include "assembler.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void uppercase(char *text) {
  for (; *text != '\0'; ++text) {
    *text = (char)toupper((unsigned char)*text);
  }
}

static char *trim(char *text) {
  while (isspace((unsigned char)*text)) {
    ++text;
  }

  char *end = text + strlen(text);
  while (end > text && isspace((unsigned char)end[-1])) {
    *--end = '\0';
  }
  return text;
}

static bool parse_register(const char *text, uint8_t *result) {
  if (toupper((unsigned char)text[0]) != 'R') {
    return false;
  }

  char *end = NULL;
  const long number = strtol(text + 1, &end, 10);
  if (*end != '\0' || number < 0 || number >= (long)VCORE_REGISTER_COUNT) {
    return false;
  }

  *result = (uint8_t)number;
  return true;
}

static bool parse_immediate(const char *text, uint32_t *result) {
  char *end = NULL;
  const unsigned long value = strtoul(text, &end, 0);
  if (*text == '\0' || *end != '\0' || value > UINT32_MAX) {
    return false;
  }

  *result = (uint32_t)value;
  return true;
}

static bool assemble_line(char *line, VcoreInstruction *result) {
  char *comment = strpbrk(line, ";#");
  if (comment != NULL) {
    *comment = '\0';
  }

  char *text = trim(line);
  if (*text == '\0') {
    return true;
  }

  char *operand_start = text;
  while (*operand_start != '\0' && !isspace((unsigned char)*operand_start)) {
    ++operand_start;
  }
  if (*operand_start != '\0') {
    *operand_start++ = '\0';
  }
  uppercase(text);

  char *operands = trim(operand_start);
  char *comma = strchr(operands, ',');
  char *first = operands;
  char *second = NULL;
  if (comma != NULL) {
    *comma = '\0';
    first = trim(first);
    second = trim(comma + 1);
    uppercase(second);
  }
  uppercase(first);

  *result = (VcoreInstruction){0};
  if (strcmp(text, "HALT") == 0 || strcmp(text, "NOP") == 0) {
    if (*first != '\0') {
      return false;
    }
    result->opcode = strcmp(text, "HALT") == 0 ? VCORE_OP_HALT : VCORE_OP_NOP;
    return true;
  }

  if (strcmp(text, "MOV") == 0) {
    uint8_t destination = 0u;
    uint8_t source = 0u;
    uint32_t immediate = 0u;
    if (second == NULL || !parse_register(first, &destination)) {
      return false;
    }
    result->a = destination;
    if (parse_register(second, &source)) {
      result->opcode = VCORE_OP_MOV_REG;
      result->b = source;
      return true;
    }
    if (parse_immediate(second, &immediate)) {
      result->opcode = VCORE_OP_MOV_IMM;
      result->immediate = immediate;
      return true;
    }
    return false;
  }

  if (strcmp(text, "ADD") == 0 || strcmp(text, "SUB") == 0) {
    uint8_t destination = 0u;
    uint8_t source = 0u;
    if (second == NULL || !parse_register(first, &destination) ||
        !parse_register(second, &source)) {
      return false;
    }
    result->opcode = strcmp(text, "ADD") == 0 ? VCORE_OP_ADD : VCORE_OP_SUB;
    result->a = destination;
    result->b = source;
    return true;
  }

  return false;
}

bool vcore_assemble(const char *source, VcoreInstruction *output,
                    size_t capacity, size_t *instruction_count, char *error,
                    size_t error_capacity) {
  if (instruction_count != NULL) {
    *instruction_count = 0u;
  }
  if (error != NULL && error_capacity > 0u) {
    error[0] = '\0';
  }
  if (source == NULL || output == NULL || instruction_count == NULL) {
    return false;
  }

  const size_t source_length = strlen(source);
  char *source_copy = malloc(source_length + 1u);
  if (source_copy == NULL) {
    return false;
  }
  memcpy(source_copy, source, source_length + 1u);

  size_t line_number = 0u;
  size_t output_count = 0u;
  char *context = NULL;
  for (char *line = strtok_s(source_copy, "\n", &context); line != NULL;
       line = strtok_s(NULL, "\n", &context)) {
    ++line_number;
    VcoreInstruction instruction;
    const size_t old_count = output_count;
    if (!assemble_line(line, &instruction)) {
      if (error != NULL && error_capacity > 0u) {
        (void)snprintf(error, error_capacity,
                       "Line %zu: invalid instruction or operands",
                       line_number);
      }
      free(source_copy);
      return false;
    }
    if (line[0] != '\0') {
      if (output_count >= capacity) {
        if (error != NULL && error_capacity > 0u) {
          (void)snprintf(error, error_capacity, "Program is too large");
        }
        free(source_copy);
        return false;
      }
      output[output_count++] = instruction;
    }
    (void)old_count;
  }

  *instruction_count = output_count;
  free(source_copy);
  return true;
}
