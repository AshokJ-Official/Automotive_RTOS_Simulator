#include <stdio.h>
#include "../include/task.h"
#include "../include/queue.h"
#include "../include/scheduler.h"

int main()
{
    TCB tasks[MAX_TASKS];
    int taskCount = 0;
    int choice;
    int taskId;

    Queue readyQueue;

    initQueue(&readyQueue);

    do
    {
        printf("\n=====================================\n");
        printf(" MINI RTOS & VEHICLE NETWORK SIMULATOR\n");
        printf("=====================================\n");
        printf("1. Create Task\n");
        printf("2. Display Tasks\n");
        printf("3. Add Task To Ready Queue\n");
        printf("4. Display Ready Queue\n");
        printf("5. Remove Task From Ready Queue\n");
        printf("6. Run Round Robin Scheduler\n");
        printf("7. Run Priority Scheduler\n");
        printf("8. Exit\n");
        printf("Enter Choice: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createTask(tasks, &taskCount);
                break;

            case 2:
                displayTasks(tasks, taskCount);
                break;

            case 3:
                printf("Enter Task ID: ");
                scanf("%d", &taskId);

                enqueue(&readyQueue, taskId);

                printf("Task %d Added To Ready Queue\n", taskId);
                break;

            case 4:
                displayQueue(&readyQueue);
                break;

            case 5:
                taskId = dequeue(&readyQueue);

                if(taskId != -1)
                {
                    printf("Task %d Removed From Ready Queue\n", taskId);
                }
                break;

            case 6:
                roundRobinScheduler(&readyQueue,
                                    tasks,
                                    taskCount);
                break;

            case 7:
                priorityScheduler(tasks,
                                  taskCount);
                break;

            case 8:
                printf("Exiting RTOS Simulator...\n");
                break;

            default:
                printf("Invalid Choice\n");
        }

    } while(choice != 8);

    return 0;
}