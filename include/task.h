#ifndef TASK_H
#define TASK_H

#define MAX_TASKS 5

typedef enum
{
    READY,
    RUNNING,
    BLOCKED
} TaskState;

typedef struct
{
    int task_id;
    int priority;
    TaskState state;
} TCB;

void createTask(TCB tasks[], int *count);
void displayTasks(TCB tasks[], int count);

#endif