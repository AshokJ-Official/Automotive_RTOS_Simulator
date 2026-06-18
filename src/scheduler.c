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

            printf("Execution Count : %d\n",
                   tasks[i].execution_count);

            printf("Time Slice Expired\n");

            tasks[i].state = READY;

            printf("Task %d State : READY\n", taskId);

            break;
        }
    }

    enqueue(q, taskId);

    printf("Task %d Reinserted Into Ready Queue\n", taskId);

    printf("=====================================\n");
}