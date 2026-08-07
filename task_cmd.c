#include "task_cmd.h"
#include "cmd.h"
#include "task_store.h"
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct taskCmdType {
  const char *name;
  CmdReturn (*cmd)(char *in);
} TaskCmdType;

static TaskCmdType *STORE = NULL;
static int STORE_SIZE;

static int registerTaskCmd(TaskCmdType cmd) {
  TaskCmdType *temp = realloc(STORE, (STORE_SIZE + 1) * sizeof(TaskCmdType));
  if (!temp) {
    perror("CmdType allocation failed");
    return 1;
  }
  STORE = temp;
  STORE[STORE_SIZE++] = cmd;
  return 0;
}

CmdReturn runTask(char *args) {
  CmdReturn result = {.outBuff = NULL, .outLen = 0, .errorMsg = NULL};
  if (!args) {
    result.errorMsg = "Task has following commands: add, done, list, remove.";
    return result;
  }

  char *action = strtok(args, " \n");
  char *actionArgs = strtok(NULL, "\n");
  if (!actionArgs || !strcmp(actionArgs, " ")) {
    actionArgs = NULL;
  }

  for (int i = 0; i < STORE_SIZE; i++) {
    if (!strcmp(STORE[i].name, action)) {
      result = STORE[i].cmd(actionArgs);
      return result;
    }
  }

  result.errorMsg = "This command is not executable";
  return result;
}

static CmdReturn addCmd(char *taskName) {
  CmdReturn result = {NULL, 0, NULL};
  if (!taskName) {
    result.errorMsg = "add: nothing to add";
    return result;
  }
  Task task = {
      .done = false,
      .name = strdup(taskName),
      .tags = NULL,
      .tagsNum = 0,
  };
  if (!task.name) {
    perror("strdup");
    result.errorMsg = "String duplication error";
    return result;
  }
  int status = addTask(task, &result.errorMsg);
  if (status) {
    free(task.name);
  }
  return result;
}

static CmdReturn listCmd(char *discardForNow) {
  listTasks(true, false);
  CmdReturn result = {NULL, 0, NULL};
  return result;
}

static CmdReturn removeCmd(char *args) {
  CmdReturn result = {NULL, 0, NULL};
  if (!args) {
    result.errorMsg = "No task id was written to remove";
    return result;
  }
  char *end;
  long id = strtol(args, &end, 10);
  if (errno == ERANGE) {
    perror("strtol");
    result.errorMsg = "Task id unparsable";
    return result;
  }
  if (*end != '\0' || end == args) {
    result.errorMsg = "Only integers are allowed as id's";
  } else if (id < INT_MIN || id > INT_MAX) {
    result.errorMsg = "Id of the task out of range";
  } else {
    removeTask(id, &result.errorMsg);
  }
  return result;
}

static CmdReturn doneCmd(char *args) {
  CmdReturn result = {NULL, 0, NULL};
  if (!args) {
    result.errorMsg = "No task id was written to remove";
    return result;
  }
  char *end;
  int id = strtol(args, &end, 10);
  if (errno == ERANGE) {
    perror("strtol");
    result.errorMsg = "Task id unparsable";
    return result;
  }
  if (*end != '\0') {
    result.errorMsg = "Only integers allowed as id's";
  } else {
    doneTask(id, &result.errorMsg);
  }
  return result;
}

int registerAllTaskCmds(void) {
  int status = 0;
  TaskCmdType add = {"add", addCmd};
  status = registerTaskCmd(add);
  TaskCmdType removeTask = {"remove", removeCmd};
  status = registerTaskCmd(removeTask);
  TaskCmdType list = {"list", listCmd};
  status = registerTaskCmd(list);
  TaskCmdType done = {"done", doneCmd};
  status = registerTaskCmd(done);
  return status;
}

void freeTaskCmd(void) {
  freeTasks();
  free(STORE);
}
