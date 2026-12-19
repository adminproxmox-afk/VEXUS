#ifndef VCORE_OS_H
#define VCORE_OS_H
#include <stdbool.h>
#include <stddef.h>
#define VCORE_FS_FILES 16u
#define VCORE_FS_NAME 24u
#define VCORE_FS_DATA 512u

typedef struct {
  char name[VCORE_FS_NAME];
  char data[VCORE_FS_DATA];
  size_t size;
  bool used;
} VcoreFile;
typedef struct {
  VcoreFile files[VCORE_FS_FILES];
  bool booted;
  unsigned ticks;
  unsigned allocated_bytes;
} VcoreOs;
void vcore_os_init(VcoreOs *os);
bool vcore_os_boot(VcoreOs *os);
bool vcore_os_write(VcoreOs *os, const char *name, const char *data);
const VcoreFile *vcore_os_read(const VcoreOs *os, const char *name);
#endif
