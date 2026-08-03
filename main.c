#include "cmd.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct task {
  int id;
  char *name;
  char **tags;
  time_t due;
} Task;

int main(void) {
  char cmdString[255];
  registerAllCmds();
  while (1) {
    printf("> ");
    fflush(stdout);
    if (!fgets(cmdString, sizeof cmdString, stdin)) {
      break;
    }
    char *cmdName = strtok(cmdString, " \n");
    if (!cmdName) {
      continue;
    }
    char *args = strtok(NULL, "\n");
    char outBuff[255];
    runCmd(cmdName, args, outBuff, sizeof outBuff);
  }
  free(CMD_STORE);
  return 0;
}
