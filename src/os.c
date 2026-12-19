#include "os.h"

#include <string.h>

void vcore_os_init(VcoreOs *os) {
  if (os != NULL) {
    memset(os, 0, sizeof(*os));
  }
}

bool vcore_os_boot(VcoreOs *os) {
  if (os == NULL) {
    return false;
  }
  vcore_os_init(os);
  os->booted = true;
  return true;
}

bool vcore_os_write(VcoreOs *os, const char *name, const char *data) {
  if (os == NULL || !os->booted || name == NULL || data == NULL ||
      name[0] == '\0') {
    return false;
  }

  const size_t name_length = strlen(name);
  const size_t data_length = strlen(data);
  if (name_length >= VCORE_FS_NAME || data_length >= VCORE_FS_DATA) {
    return false;
  }

  VcoreFile *slot = NULL;
  for (unsigned i = 0u; i < VCORE_FS_FILES; ++i) {
    if (os->files[i].used && strcmp(os->files[i].name, name) == 0) {
      slot = &os->files[i];
      break;
    }
    if (!os->files[i].used && slot == NULL) {
      slot = &os->files[i];
    }
  }
  if (slot == NULL) {
    return false;
  }

  const size_t previous_size = slot->used ? slot->size : 0u;
  memcpy(slot->name, name, name_length + 1u);
  memcpy(slot->data, data, data_length + 1u);
  slot->size = data_length;
  slot->used = true;
  os->allocated_bytes =
      (unsigned)((size_t)os->allocated_bytes - previous_size + data_length);
  return true;
}

const VcoreFile *vcore_os_read(const VcoreOs *os, const char *name) {
  if (os == NULL || !os->booted || name == NULL) {
    return NULL;
  }
  for (unsigned i = 0u; i < VCORE_FS_FILES; ++i) {
    if (os->files[i].used && strcmp(os->files[i].name, name) == 0) {
      return &os->files[i];
    }
  }
  return NULL;
}
