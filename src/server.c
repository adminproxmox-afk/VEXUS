#include "assembler.h"
#include "os.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#define close_socket closesocket
typedef SOCKET vcore_socket_t;
#else
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#define close_socket close
typedef int vcore_socket_t;
#endif
static VcoreOs os;
static VcoreCpu cpu;
static VcoreInstruction assembled[VCORE_MAX_PROGRAM_SIZE];
static size_t assembled_n;
static bool loaded;
static int reply(vcore_socket_t s, int status, const char *type,
                 const char *body) {
  char h[512];
  int n = snprintf(
      h, sizeof h,
      "HTTP/1.1 %d OK\r\nContent-Type: %s\r\nAccess-Control-Allow-Origin: "
      "*\r\nAccess-Control-Allow-Headers: "
      "Content-Type\r\nAccess-Control-Allow-Methods: GET, POST, "
      "OPTIONS\r\nConnection: close\r\nContent-Length: %zu\r\n\r\n",
      status, type, strlen(body));
  send(s, h, n, 0);
  send(s, body, (int)strlen(body), 0);
  return 0;
}
static void state_json(char *b, size_t cap) {
  int n = snprintf(b, cap,
                   "{\"pc\":%u,\"halted\":%s,\"reason\":\"%s\",\"registers\":[",
                   cpu.pc, cpu.halted ? "true" : "false",
                   vcore_stop_reason_string(cpu.stop_reason));
  for (unsigned i = 0; i < 16 && n > 0 && (size_t)n < cap; i++)
    n += snprintf(b + n, cap - (size_t)n, "%s%u", i ? "," : "",
                  cpu.registers[i]);
  snprintf(b + n, cap - (size_t)n, "]}");
}
int main(void) {
#ifdef _WIN32
  WSADATA w;
  if (WSAStartup(MAKEWORD(2, 2), &w))
    return 1;
#endif
  vcore_socket_t srv = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  addr.sin_port = htons(8765);
  int yes = 1;
  setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, (const char *)&yes, sizeof yes);
  if (bind(srv, (struct sockaddr *)&addr, sizeof addr) || listen(srv, 8)) {
    puts("Cannot start server on 127.0.0.1:8765");
    return 1;
  }
  puts("VCORE is ready at http://127.0.0.1:8765 (Ctrl+C to stop)");
  fflush(stdout);
  for (;;) {
    vcore_socket_t c = accept(srv, NULL, NULL);
    if (c < 0)
      continue;
    char req[32768];
    int got = recv(c, req, sizeof(req) - 1, 0);
    if (got <= 0) {
      close_socket(c);
      continue;
    }
    req[got] = 0;
    char body[8192] = {0};
    if (!strncmp(req, "OPTIONS", 7)) {
      reply(c, 200, "text/plain", "");
    } else if (!strncmp(req, "POST /api/boot", 14)) {
      vcore_os_boot(&os);
      snprintf(body, sizeof body,
               "{\"booted\":true,\"message\":\"VCORE OS boot complete\"}");
      reply(c, 200, "application/json", body);
    } else if (!strncmp(req, "GET /api/fs", 11)) {
      snprintf(body, sizeof body, "{\"files\":[");
      size_t pos = strlen(body);
      for (unsigned k = 0; k < VCORE_FS_FILES; k++)
        if (os.files[k].used)
          pos += (size_t)snprintf(
              body + pos, sizeof body - pos, "%s{\"name\":\"%s\",\"size\":%zu}",
              pos > 10 ? "," : "", os.files[k].name, os.files[k].size);
      snprintf(body + pos, sizeof body - pos, "]}");
      reply(c, 200, "application/json", body);
    } else if (!strncmp(req, "POST /api/fs/write", 18)) {
      char *p = strstr(req, "\r\n\r\n");
      char name[64], data[1024];
      if (p && sscanf(p + 4, "%63[^|]|%1023[\\s\\S]", name, data) == 2 &&
          vcore_os_write(&os, name, data)) {
        reply(c, 200, "application/json", "{\"ok\":true}");
      } else
        reply(c, 400, "application/json",
              "{\"error\":\"Invalid file or filesystem is not booted\"}");
    } else if (!strncmp(req, "GET /api/state", 14)) {
      state_json(body, sizeof body);
      reply(c, 200, "application/json", body);
    } else if (!strncmp(req, "POST /api/assemble", 18)) {
      char *p = strstr(req, "\r\n\r\n");
      if (!p) {
        reply(c, 400, "application/json", "{\"error\":\"Missing source\"}");
      } else {
        p += 4;
        char error[256];
        loaded = vcore_assemble(p, assembled, VCORE_MAX_PROGRAM_SIZE,
                                &assembled_n, error, sizeof error);
        if (!loaded) {
          snprintf(body, sizeof body, "{\"error\":\"%s\"}", error);
          reply(c, 400, "application/json", body);
        } else {
          vcore_cpu_init(&cpu);
          vcore_load_program(&cpu, assembled, assembled_n);
          state_json(body, sizeof body);
          reply(c, 200, "application/json", body);
        }
      }
    } else if (!strncmp(req, "POST /api/step", 14)) {
      vcore_step(&cpu);
      state_json(body, sizeof body);
      reply(c, 200, "application/json", body);
    } else if (!strncmp(req, "POST /api/run", 13)) {
      for (size_t i = 0; i < 10000 && !cpu.halted; i++)
        vcore_step(&cpu);
      state_json(body, sizeof body);
      reply(c, 200, "application/json", body);
    } else if (!strncmp(req, "POST /api/reset", 15)) {
      vcore_cpu_init(&cpu);
      if (loaded)
        vcore_load_program(&cpu, assembled, assembled_n);
      state_json(body, sizeof body);
      reply(c, 200, "application/json", body);
    } else {
      char page_path[1024];
      FILE *f;
      snprintf(page_path, sizeof page_path, "%s/index.html", VCORE_WEB_DIR);
      f = fopen(page_path, "rb");
      if (!f) {
        reply(c, 404, "text/plain",
              "UI file not found. Rebuild the application.");
      } else {
        char page[16000];
        size_t n = fread(page, 1, sizeof(page) - 1, f);
        fclose(f);
        page[n] = 0;
        reply(c, 200, "text/html; charset=utf-8", page);
      }
    }
    close_socket(c);
  }
}
