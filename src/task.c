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

    switch(tasks[*count].task_id)
    {
        case 101:
            strcpy(tasks[*count].ecu_name,
                "Radar ECU");
            break;

        case 102:
            strcpy(tasks[*count].ecu_name,
                "Engine ECU");
            break;

        case 103:
            strcpy(tasks[*count].ecu_name,
                "Body ECU");
            break;

        case 104:
            strcpy(tasks[*count].ecu_name,
                "Infotainment ECU");
            break;

        case 105:
            strcpy(tasks[*count].ecu_name,
                "Brake ECU");
            break;

        default:
            strcpy(tasks[*count].ecu_name,
                "Generic ECU");
    }

    printf("Enter Priority: ");
    scanf("%d", &tasks[*count].priority);
    tasks[*count].original_priority =tasks[*count].priority;
    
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
    printf("ID\tECU\t\t\tPri\tState\tExec\tCPU\tWait\n");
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

        
        printf("%d\t%-18s\t%d\t%-8s\t%d\t%d\t%d\n",
                tasks[i].task_id,
                tasks[i].ecu_name,
                tasks[i].priority,
                stateStr,
                tasks[i].execution_count,
                tasks[i].cpu_time,
                tasks[i].waiting_for_resource);
    }

    printf("========================================================\n");
}