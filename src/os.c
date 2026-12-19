#include "os.h"
#include <string.h>
void vcore_os_init(VcoreOs *os){if(os)memset(os,0,sizeof(*os));}
bool vcore_os_boot(VcoreOs *os){if(!os)return false;vcore_os_init(os);os->booted=true;return true;}
bool vcore_os_write(VcoreOs *os,const char *name,const char *data){if(!os||!os->booted||!name||!data||!*name||strlen(name)>=VCORE_FS_NAME||strlen(data)>=VCORE_FS_DATA)return false;VcoreFile *slot=NULL;for(unsigned i=0;i<VCORE_FS_FILES;i++){if(os->files[i].used&&!strcmp(os->files[i].name,name)){slot=&os->files[i];break;}if(!os->files[i].used&&!slot)slot=&os->files[i];}if(!slot)return false;size_t old=slot->used?slot->size:0;strcpy(slot->name,name);strcpy(slot->data,data);slot->size=strlen(data);slot->used=true;os->allocated_bytes=(unsigned)((size_t)os->allocated_bytes-old+slot->size);return true;}
const VcoreFile *vcore_os_read(const VcoreOs *os,const char *name){if(!os||!os->booted||!name)return NULL;for(unsigned i=0;i<VCORE_FS_FILES;i++)if(os->files[i].used&&!strcmp(os->files[i].name,name))return &os->files[i];return NULL;}
