#include <stdio.h>
#include "../include/task.h"
#include "../include/queue.h"
#include "../include/scheduler.h"
#include "../include/semaphore.h"
#include "../include/mutex.h"
#include "../include/message_queue.h"
#include "../include/can.h"
#include "../include/lin.h"
#include "../include/network_manager.h"
#include "../include/sensor.h"
#include "../include/logger.h"
#include "../include/dashboard.h"


int main()
{
    TCB tasks[MAX_TASKS];
    int taskCount = 0;
    int choice;
    int taskId;
    int i;

    Queue readyQueue;
    Semaphore canBus;
    Mutex canMutex;
    MessageQueue canMessages;
    CANBus vehicleCAN;
    LINBus vehicleLIN;
    SensorData vehicleSensors;
    Logger systemLogger;

    int ecuCount;

    initQueue(&readyQueue);
    initSemaphore(&canBus, 1);
    initMutex(&canMutex);
    initMessageQueue(&canMessages);
    initCANBus(&vehicleCAN);
    initLINBus(&vehicleLIN);
    initSensors(&vehicleSensors);
    initLogger(&systemLogger);
    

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
        printf("10. Lock Mutex\n");
        printf("11. Unlock Mutex\n");
        printf("12. Send Message\n");
        printf("13. Receive Message\n");
        printf("14. Display Messages\n");
        printf("15. Send CAN Frame\n");
        printf("16. Receive CAN Frame\n");
        printf("17. Display CAN Frames\n");
        printf("18. CAN Statistics\n");
        printf("19. Send LIN Frame\n");
        printf("20. Receive LIN Frame\n");
        printf("21. Display LIN Frames\n");
        printf("22. LIN Statistics\n");
        printf("23. Vehicle Network Status\n");
        printf("24. Update Sensor Values\n");
        printf("25. Display Sensors\n");
        printf("26. Display Logs\n");
        printf("27. System Dashboard\n");
        printf("28. Exit\n");
        
        
        printf("Enter Choice: ");

        scanf("%d", &choice);

        switch(choice)
        {
            case 1:

                createTask(tasks, &taskCount);
                addLog(&systemLogger,
           "Task Created");
                break;

            case 2:

                displayTasks(tasks, taskCount);
                break;

            case 3:

                printf("Enter Task ID: ");
                scanf("%d", &taskId);

                enqueue(&readyQueue, taskId);

                printf("Task %d Added To Ready Queue\n",
                       taskId);
                break;

            case 4:

                displayQueue(&readyQueue);
                break;

            case 5:

                taskId = dequeue(&readyQueue);

                if(taskId != -1)
                {
                    printf("Task %d Removed From Ready Queue\n",
                           taskId);
                }

                break;

            case 6:

                roundRobinScheduler(&readyQueue,
                                    tasks,
                                    taskCount);
                addLog(&systemLogger,
                        "Round Robin Scheduler Executed");
                break;

            case 7:

                priorityScheduler(tasks,
                                  taskCount);
                addLog(&systemLogger,
                        "Priority Scheduler Executed");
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
            {
                int owner;
                int ownerIndex = -1;
                int blockedIndex = -1;

                printf("Enter Task ID: ");
                scanf("%d", &taskId);

                if(lockMutex(&canMutex, taskId))
                {
                    break;
                }

                printf("Task %d Blocked\n",
                       taskId);

                for(i = 0; i < taskCount; i++)
                {
                    if(tasks[i].task_id == taskId)
                    {
                        tasks[i].state = BLOCKED;
                        blockedIndex = i;
                        break;
                    }
                }

                owner = canMutex.ownerTaskId;

                for(i = 0; i < taskCount; i++)
                {
                    if(tasks[i].task_id == owner)
                    {
                        ownerIndex = i;
                        break;
                    }
                }

                if(ownerIndex != -1 &&
                   blockedIndex != -1)
                {
                    if(tasks[blockedIndex].priority >
                       tasks[ownerIndex].priority)
                    {
                        tasks[ownerIndex].priority =
                        tasks[blockedIndex].priority;

                        printf("\nPriority Inheritance Activated\n");

                        printf("Task %d Priority Raised To %d\n",
                               owner,
                               tasks[blockedIndex].priority);
                    }
                }

                break;
            }

            case 11:

                for(i = 0; i < taskCount; i++)
                {
                    if(tasks[i].task_id ==
                       canMutex.ownerTaskId)
                    {
                        tasks[i].priority =
                        tasks[i].original_priority;

                        printf("Priority Restored To %d\n",
                               tasks[i].priority);

                        break;
                    }
                }

                unlockMutex(&canMutex);

                break;
            

            case 12:
                {
                    int msg;

                    printf("Enter Message: ");
                    scanf("%d", &msg);

                    sendMessage(&canMessages,
                                msg);

                    break;
                }

                
            case 13:

                receiveMessage(&canMessages);

                break;    
            case 14:

                displayMessages(&canMessages);

                break;
            
            case 15:

                sendCANFrame(&vehicleCAN);
                addLog(&systemLogger,
                    "CAN Frame Sent");


                break;

            case 16:

                receiveCANFrame(&vehicleCAN);
                addLog(&systemLogger,
                    "CAN Frame Received");
                break;

            case 17:

                displayCANFrames(&vehicleCAN);

                break;

            case 18:

                displayCANStatistics(&vehicleCAN);

                break;

            case 19:

                sendLINFrame(&vehicleLIN);
                addLog(&systemLogger,
                    "LIN Frame Sent");

                break;

            case 20:

                receiveLINFrame(&vehicleLIN);
                addLog(&systemLogger,
                    "LIN Frame Received");
                break;

            case 21:

                displayLINFrames(&vehicleLIN);

                break;

            case 22:

                displayLINStatistics(&vehicleLIN);

                break;
            case 23:

                displayNetworkStatus(&vehicleCAN,
                                    &vehicleLIN);

                break;
                
            case 24:

                updateSensors(&vehicleSensors);
                addLog(&systemLogger,
                    "Sensors Updated");

                break;

            case 25:

                displaySensors(&vehicleSensors);

                break;
            case 26:

                displayLogs(&systemLogger);

                break;
            
            case 27:

                displaySystemDashboard(
                        tasks,
                        taskCount,
                        &vehicleCAN,
                        &vehicleLIN,
                        &canMessages,
                        &vehicleSensors);

                break;

            case 28:

                printf("Exiting RTOS Simulator...\n");

                break;
            
            default:

                printf("Invalid Choice\n");
        }

    } while(choice != 28);

    return 0;
}