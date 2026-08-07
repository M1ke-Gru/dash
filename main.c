#include "cmd.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void) {
  char cmdString[255];
  if (registerAllCmds()) {
    freeCmds();
    exit(EXIT_FAILURE);
  }
  while (1) {
    printf("> ");
    int error = fflush(stdout);
    if (error) {
      perror("fflush");
      exit(EXIT_FAILURE);
    }
    if (!fgets(cmdString, sizeof cmdString, stdin)) {
      break;
    }
    char *cmdName = strtok(cmdString, " \n");
    if (!cmdName) {
      continue;
    }
    char *args = strtok(NULL, "\n");
    runCmd(cmdName, args);
  }
  freeCmds();
  return 0;
}
