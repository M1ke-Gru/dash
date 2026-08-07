#include "task_store.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Task *TASK_STORE = NULL;
static int TASK_STORE_LENGTH = 0;

Task *listTasks(bool printOut, bool showTags) {
  if (printOut) {
    if (TASK_STORE_LENGTH == 0) {
      printf("No tasks were found.\n");
    }
    for (int i = 0; i < TASK_STORE_LENGTH; i++) {
      Task task = TASK_STORE[i];
      printf("[%s] ", task.done ? "x" : " ");
      if (task.name) {
        printf("%s ", task.name);
      }
      if (task.tagsNum && showTags) {
        for (int t = 0; t < task.tagsNum; t++) {
          printf("#%s", task.tags[t]);
        }
      }
      printf("\n");
    }
  }
  return TASK_STORE;
}

static int findTaskByName(char *name) {
  for (int i = 0; i < TASK_STORE_LENGTH; i++) {
    if (strcmp(TASK_STORE[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

int addTask(Task task, char **errorMsg) {
  if (findTaskByName(task.name) != -1) {
    *errorMsg = "Task already exists";
    return 1;
  }
  Task *temp = realloc(TASK_STORE, (TASK_STORE_LENGTH + 1) * sizeof(Task));
  if (!temp) {
    perror("realloc");
    *errorMsg = "Allocation failure";
    return 1;
  }
  task.id = TASK_STORE_LENGTH;
  temp[TASK_STORE_LENGTH++] = task;
  TASK_STORE = temp;
  return 0;
}

void removeTask(int id, char **errorMsg) {
  if (id < 0 || id >= TASK_STORE_LENGTH) {
    *errorMsg = "Id of the task is out of range.";
    return;
  }
  free(TASK_STORE[id].name);
  Task *tempStore = malloc(sizeof(TASK_STORE[0]) * (TASK_STORE_LENGTH--));
  if (!tempStore) {
    perror("malloc");
    *errorMsg = "Memory allocation error";
    return;
  }
  bool afterDelete = false;
  for (int i = 0; i < TASK_STORE_LENGTH; i++) {
    if (i == id) {
      afterDelete = true;
    }
    tempStore[i] = TASK_STORE[i + afterDelete];
  }
  free(TASK_STORE);
  TASK_STORE = tempStore;
}

void doneTask(int id, char **errorMsg) {
  if (id < 0 || id >= TASK_STORE_LENGTH) {
    *errorMsg = "Invalid id value.";
    return;
  }
  TASK_STORE[id].done = !TASK_STORE[id].done;
}

void freeTasks(void) {
  for (int i = 0; i < TASK_STORE_LENGTH; i++) {
    free(TASK_STORE[i].name);
  }
  free(TASK_STORE);
}
