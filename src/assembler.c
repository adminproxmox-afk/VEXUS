#include "assembler.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void upper(char *s){ for(;*s;s++) *s=(char)toupper((unsigned char)*s); }
static char *trim(char *s){ while(isspace((unsigned char)*s))s++; char *e=s+strlen(s); while(e>s&&isspace((unsigned char)e[-1]))*--e=0; return s; }
static bool regnum(char *s,uint8_t *r){ if(toupper((unsigned char)s[0])!='R') return false; char *end; long v=strtol(s+1,&end,10); if(*end||v<0||v>=16) return false; *r=(uint8_t)v; return true; }
static bool number(char *s,uint32_t *v){ char *end; unsigned long n=strtoul(s,&end,0); if(*s==0||*end||n>UINT32_MAX)return false; *v=(uint32_t)n; return true; }
bool vcore_assemble(const char *source,VcoreInstruction *out,size_t cap,size_t *count,char *err,size_t ec){
 if(count)*count=0; if(err&&ec)*err=0; if(!source||!out||!count)return false;
 char *copy=(char*)malloc(strlen(source)+1); if(!copy)return false; memcpy(copy,source,strlen(source)+1); size_t n=0,line=0; char *save=NULL;
 for(char *raw=strtok_s(copy,"\n",&save);raw;raw=strtok_s(NULL,"\n",&save)){ line++; char *comment=strchr(raw,';'); if(comment)*comment=0; comment=strchr(raw,'#'); if(comment)*comment=0; char *s=trim(raw); if(!*s)continue; char *op=s; while(*s&&!isspace((unsigned char)*s))s++; if(*s)*s++=0; upper(op); s=trim(s); char *comma=strchr(s,','); char *a=s,*b=NULL; if(comma){*comma=0;a=trim(a);b=trim(comma+1);} upper(a);if(b)upper(b); VcoreInstruction i={0}; bool ok=true;
 if(!strcmp(op,"HALT")){ok=!*a;i.opcode=VCORE_OP_HALT;}
 else if(!strcmp(op,"NOP")){ok=!*a;i.opcode=VCORE_OP_NOP;}
 else if(!strcmp(op,"MOV")){uint8_t d,src;uint32_t imm;if(!b||!regnum(a,&d))ok=false;else{i.a=d;if(regnum(b,&src)){i.opcode=VCORE_OP_MOV_REG;i.b=src;}else if(number(b,&imm)){i.opcode=VCORE_OP_MOV_IMM;i.immediate=imm;}else ok=false;}}
 else if(!strcmp(op,"ADD")||!strcmp(op,"SUB")){uint8_t d,src;if(!b||!regnum(a,&d)||!regnum(b,&src))ok=false;else{i.opcode=!strcmp(op,"ADD")?VCORE_OP_ADD:VCORE_OP_SUB;i.a=d;i.b=src;}}
 else ok=false;
 if(!ok||n>=cap){if(err&&ec)snprintf(err,ec,"Line %zu: invalid instruction or operands",line);free(copy);return false;}out[n++]=i;
 }
 *count=n;free(copy);return true;
}

