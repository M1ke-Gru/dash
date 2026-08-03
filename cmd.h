#include <stdlib.h>

typedef struct cmdType {
  const char *name;
  void (*cmd)(char *in, char *outBuff, size_t outLen, char **errorMsg);
} CmdType;
static CmdType *CMD_STORE = NULL;

void runCmd(char *cmdName, char *in, char *outBuff, size_t outLen);
void registerAllCmds();
