#pragma once
#include "cmd.h"
#include "task_store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

CmdReturn runTask(char *args);
int registerAllTaskCmds(void);
void freeTaskCmd(void);
