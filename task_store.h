#pragma once
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct task {
  int id;
  bool done;
  char *name;
  char **tags;
  int tagsNum;
} Task;

Task *listTasks(bool printOut, bool showTags);
int addTask(Task task, char **errorMsg);
void removeTask(int id, char **errorMsg);
void doneTask(int id, char **errorMsg);
void freeTasks(void);
