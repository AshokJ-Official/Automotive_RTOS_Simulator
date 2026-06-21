#include <stdio.h>
#include "../include/task.h"
#include "../include/queue.h"
#include "../include/scheduler.h"
#include "../include/semaphore.h"

int main()
{
    TCB tasks[MAX_TASKS];
    int taskCount = 0;
    int choice;
    int taskId;
    int i;

    Queue readyQueue;
    Semaphore canBus;

    initQueue(&readyQueue);
    initSemaphore(&canBus, 1);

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
        printf("8. Acquire Semaphore\n");
        printf("9. Release Semaphore\n");
        printf("10. Exit\n");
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

                printf("Enter Task ID: ");
                scanf("%d", &taskId);

                if(waitSemaphore(&canBus))
                {
                    printf("Task %d Acquired Resource\n",
                           taskId);

                    for(i = 0; i < taskCount; i++)
                    {
                        if(tasks[i].task_id == taskId)
                        {
                            tasks[i].state = READY;
                            tasks[i].waiting_for_resource = 0;
                            break;
                        }
                    }
                }
                else
                {
                    printf("Task %d Blocked\n",
                           taskId);

                    for(i = 0; i < taskCount; i++)
                    {
                        if(tasks[i].task_id == taskId)
                        {
                            tasks[i].state = BLOCKED;
                            tasks[i].waiting_for_resource = 1;
                            break;
                        }
                    }
                }

                break;

            case 9:

                signalSemaphore(&canBus);

                printf("Resource Released\n");

                break;

            case 10:

                printf("Exiting RTOS Simulator...\n");

                break;

            default:

                printf("Invalid Choice\n");
        }

    } while(choice != 10);

    return 0;
}