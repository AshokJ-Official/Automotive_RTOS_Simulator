#include <stdio.h>
#include "../include/scheduler.h"

void roundRobinScheduler(Queue *q,
                         TCB tasks[],
                         int taskCount)
{
    int taskId;
    int i;

    if(q->front == -1)
    {
        printf("\nScheduler: No Tasks In Ready Queue\n");
        return;
    }

    printf("\n=====================================\n");
    printf("      ROUND ROBIN SCHEDULER\n");
    printf("=====================================\n");

    incrementTick();

    taskId = dequeue(q);

    for(i = 0; i < taskCount; i++)
    {
        if(tasks[i].task_id == taskId)
        {
            tasks[i].state = RUNNING;

            printf("Context Switch Occurred\n");
            printf("Task %d Selected\n", taskId);

            printf("Task %d State : RUNNING\n", taskId);

            printf("Executing Time Slice...\n");

            tasks[i].execution_count++;

            tasks[i].cpu_time--;

            printf("Execution Count : %d\n",
                   tasks[i].execution_count);

            printf("Remaining CPU Time : %d\n",
                   tasks[i].cpu_time);

            printf("Time Slice Expired\n");

            if(tasks[i].cpu_time <= 0)
            {
                tasks[i].state = BLOCKED;

                printf("Task %d Completed\n",
                       taskId);
            }
            else
            {
                tasks[i].state = READY;

                printf("Task %d State : READY\n",
                       taskId);

                enqueue(q, taskId);

                printf("Task %d Reinserted Into Ready Queue\n",
                       taskId);
            }

            break;
        }
    }

    printf("=====================================\n");
}
void priorityScheduler(TCB tasks[],
                       int taskCount)
{
    int highest = -1;
    int i;

    incrementTick();

    for(i = 0; i < taskCount; i++)
    {
        if(tasks[i].state == READY &&
           tasks[i].cpu_time > 0)
        {
            if(highest == -1 ||
               tasks[i].priority >
               tasks[highest].priority)
            {
                highest = i;
            }
        }
    }

    if(highest == -1)
    {
        printf("\nNo READY Tasks Available\n");
        return;
    }

    tasks[highest].state = RUNNING;

    printf("\n=====================================\n");
    printf("      PRIORITY SCHEDULER\n");
    printf("=====================================\n");

    printf("Task %d Selected\n",
           tasks[highest].task_id);

    printf("Priority : %d\n",
           tasks[highest].priority);

    tasks[highest].execution_count++;

    tasks[highest].cpu_time--;

    printf("Execution Count : %d\n",
           tasks[highest].execution_count);

    printf("Remaining CPU Time : %d\n",
           tasks[highest].cpu_time);

    if(tasks[highest].cpu_time <= 0)
    {
        tasks[highest].state = BLOCKED;

        printf("Task %d Completed\n",
               tasks[highest].task_id);
    }
    else
    {
        tasks[highest].state = READY;
    }

    printf("=====================================\n");
}