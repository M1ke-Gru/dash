#include "cmd.h"
#include "task_cmd.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static CmdType *CMD_STORE = NULL;
static size_t LIST_SIZE = 0;

static int registerCmd(CmdType cmd) {
  CmdType *temp = realloc(CMD_STORE, (LIST_SIZE + 1) * sizeof(CmdType));
  if (!temp) {
    perror("CmdType allocation failed");
    free(CMD_STORE);
    return 1;
  }
  CMD_STORE = temp;
  CMD_STORE[LIST_SIZE++] = cmd;
  return 0;
}

CmdReturn runCmd(char *cmdName, char *in) {
  CmdReturn result = {
      .outBuff = NULL,
      .outLen = 0,
      .errorMsg = NULL,
  };
  if (!cmdName) {
    result.errorMsg = "No command named such command.";
    printf("%s\n", result.errorMsg);
    return result;
  }
  for (size_t cmd_pos = 0; cmd_pos < LIST_SIZE; cmd_pos++) {
    if (strcmp(CMD_STORE[cmd_pos].name, cmdName) == 0) {
      result = CMD_STORE[cmd_pos].cmd(in);
      if (result.errorMsg) {
        printf("Error: %s\n", result.errorMsg);
      } else if (result.outBuff) {
        printf("%s\n", result.outBuff);
      }
      return result;
    }
  }
  result.errorMsg = "This command does not exist";
  return result;
}

static CmdReturn echo(char *in) {
  CmdReturn result = {
      .outBuff = NULL,
      .outLen = 0,
      .errorMsg = NULL,
  };
  if (!in) {
    result.errorMsg = "echo: nothing to echo";
    return result;
  }
  printf("%s\n", in);
  return result;
}

int registerAllCmds(void) {
  int status = 0;
  const CmdType echoCmd = {.name = "echo", .cmd = echo};
  status = registerCmd(echoCmd);
  const CmdType taskCmd = {.name = "task", .cmd = runTask};
  status = registerCmd(taskCmd);
  status = registerAllTaskCmds();
  return status;
}

void freeCmds(void) {
  free(CMD_STORE);
  freeTaskCmd();
}
