#include <stdio.h>
#include "../include/task.h"

void createTask(TCB tasks[], int *count)
{
    if(*count >= MAX_TASKS)
    {
        printf("Task List Full\n");
        return;
    }

    printf("Enter Task ID: ");
    scanf("%d", &tasks[*count].task_id);

    printf("Enter Priority: ");
    scanf("%d", &tasks[*count].priority);

    printf("Enter CPU Time (Ticks): ");
    scanf("%d", &tasks[*count].cpu_time);

    tasks[*count].state = READY;
    tasks[*count].execution_count = 0;
    tasks[*count].waiting_for_resource = 0;

    (*count)++;
     
    printf("Task Created Successfully\n");
}

void displayTasks(TCB tasks[], int count)
{
    int i;
    char *stateStr;

    if(count == 0)
    {
        printf("No Tasks Available\n");
        return;
    }

    printf("\n========================================================\n");
    printf("ID\tPri\tState\tExec\tCPU\tWait\n");
    printf("========================================================\n");

    for(i = 0; i < count; i++)
    {
        switch(tasks[i].state)
        {
            case READY:
                stateStr = "READY";
                break;

            case RUNNING:
                stateStr = "RUNNING";
                break;

            case BLOCKED:
                stateStr = "BLOCKED";
                break;

            default:
                stateStr = "UNKNOWN";
        }

        
        printf("%d\t%d\t%-8s\t%d\t%d\t%d\n",
                    tasks[i].task_id,
                    tasks[i].priority,
                    stateStr,
                    tasks[i].execution_count,
                    tasks[i].cpu_time,
                    tasks[i].waiting_for_resource);
    }

    printf("========================================================\n");
}