#pragma once
#include <stdlib.h>

typedef struct cmdReturn {
  char *outBuff;
  size_t outLen;
  char *errorMsg;
} CmdReturn;

typedef struct cmdType {
  const char *name;
  CmdReturn (*cmd)(char *in);
} CmdType;

CmdReturn runCmd(char *cmdName, char *in);
int registerAllCmds();
void freeCmds(void);
