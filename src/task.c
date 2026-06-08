#include <stdio.h>
#include "../include/task.h"

void createTask(TCB tasks[], int *count)
{
    if (*count >= MAX_TASKS)
    {
        printf("Task List Full\n");
        return;
    }

    printf("Enter Task ID: ");
    scanf("%d", &tasks[*count].task_id);

    printf("Enter Priority: ");
    scanf("%d", &tasks[*count].priority);

    tasks[*count].state = READY;

    (*count)++;

    printf("Task Created Successfully\n");
}

void displayTasks(TCB tasks[], int count)
{
    int i;

    if (count == 0)
    {
        printf("No Tasks Available\n");
        return;
    }

    printf("\n---------------------------------\n");
    printf("ID\tPriority\tState\n");
    printf("---------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%d\t%d\t\t%d\n",
               tasks[i].task_id,
               tasks[i].priority,
               tasks[i].state);
    }

    printf("---------------------------------\n");
}