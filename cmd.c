#include "cmd.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static size_t LIST_SIZE = 0;

void registerCmd(CmdType cmd) {
  CmdType *temp = realloc(CMD_STORE, (LIST_SIZE + 1) * sizeof(CmdType));
  if (!temp) {
    perror("CmdType allocation failed");
    exit(EXIT_FAILURE);
  }
  CMD_STORE = temp;
  CMD_STORE[LIST_SIZE++] = cmd;
}

void runCmd(char *cmdName, char *in, char *outBuff, size_t outLen) {
  char *errorMsg = NULL;
  if (!cmdName) {
    return;
  }
  for (size_t cmd_pos = 0; cmd_pos < LIST_SIZE; cmd_pos++) {
    if (strcmp(CMD_STORE[cmd_pos].name, cmdName) == 0) {
      outBuff[0] = '\0';
      CMD_STORE[cmd_pos].cmd(in, outBuff, outLen, &errorMsg);
      if (errorMsg) {
        printf("Error: %s\n", errorMsg);
      } else if (outBuff[0]) {
        printf("%s\n", outBuff);
      }
      return;
    }
  }
  printf("No command named: %s\n", cmdName);
}

void echo(char *in, char *outBuff, size_t outLen, char **errorMsg) {
  if (!in) {
    *errorMsg = "echo: nothing to echo";
    return;
  }
  snprintf(outBuff, outLen, "%s", in);
}

void registerAllCmds() {
  const CmdType echoCmd = {.name = "echo", .cmd = echo};
  registerCmd(echoCmd);
}
