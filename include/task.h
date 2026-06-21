#include <string.h>
#ifndef TASK_H
#define TASK_H

#define MAX_TASKS 10

typedef enum
{
    READY,
    RUNNING,
    BLOCKED
} TaskState;

typedef struct
{
    int task_id;

    char ecu_name[30];

    int priority;
    int original_priority;

    TaskState state;

    int execution_count;
    int cpu_time;

    int waiting_for_resource;

} TCB;
void createTask(TCB tasks[], int *count);
void displayTasks(TCB tasks[], int count);

#endif