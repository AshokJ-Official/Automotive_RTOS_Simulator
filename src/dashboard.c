#include <stdio.h>
#include "../include/dashboard.h"
#include "../include/tick.h"

void displaySystemDashboard(
        TCB tasks[],
        int taskCount,
        CANBus *canBus,
        LINBus *linBus,
        MessageQueue *msgQueue,
        SensorData *sensors)
{
    int i;

    int readyCount = 0;
    int runningCount = 0;
    int blockedCount = 0;
    int msgCount;

    for(i = 0; i < taskCount; i++)
    {
        if(tasks[i].state == READY)
        {
            readyCount++;
        }
        else if(tasks[i].state == RUNNING)
        {
            runningCount++;
        }
        else if(tasks[i].state == BLOCKED)
        {
            blockedCount++;
        }
    }

    if(msgQueue->front == -1)
    {
        msgCount = 0;
    }
    else
    {
        msgCount =
        msgQueue->rear -
        msgQueue->front + 1;
    }

    printf("\n");
    printf("=========================================\n");
    printf("      AUTOMOTIVE SYSTEM DASHBOARD\n");
    printf("=========================================\n");

    printf("\nTASK STATISTICS\n");
    printf("-------------------------\n");

    printf("Total Tasks   : %d\n",
           taskCount);

    printf("READY Tasks   : %d\n",
           readyCount);

    printf("RUNNING Tasks : %d\n",
           runningCount);

    printf("BLOCKED Tasks : %d\n",
           blockedCount);

    printf("\nSYSTEM TICK\n");
    printf("-------------------------\n");

    printf("Current Tick : %d\n",
           getCurrentTick());

    printf("\nCAN NETWORK\n");
    printf("-------------------------\n");

    printf("Frames Sent     : %d\n",
           canBus->totalFramesSent);

    printf("Frames Received : %d\n",
           canBus->totalFramesReceived);

    printf("Frames In Buffer: %d\n",
           canBus->count);

    printf("Errors          : %d\n",
           canBus->errorCount);

    printf("\nLIN NETWORK\n");
    printf("-------------------------\n");

    printf("Frames Sent     : %d\n",
           linBus->totalFramesSent);

    printf("Frames Received : %d\n",
           linBus->totalFramesReceived);

    printf("Frames In Buffer: %d\n",
           linBus->count);

    printf("Errors          : %d\n",
           linBus->errorCount);

    printf("\nMESSAGE QUEUE\n");
    printf("-------------------------\n");

    printf("Messages Pending : %d\n",
           msgCount);

    printf("\nSENSORS\n");
    printf("-------------------------\n");

    printf("Engine Temp     : %d C\n",
           sensors->engineTemp);

    printf("Vehicle Speed   : %d km/h\n",
           sensors->vehicleSpeed);

    printf("Fuel Level      : %d %%\n",
           sensors->fuelLevel);

    printf("Battery Voltage : %d V\n",
           sensors->batteryVoltage);

    printf("Radar Distance  : %d m\n",
           sensors->radarDistance);

    printf("\nNETWORK HEALTH\n");
    printf("-------------------------\n");

    if((canBus->errorCount +
        linBus->errorCount) == 0)
    {
        printf("HEALTHY\n");
    }
    else if((canBus->errorCount +
             linBus->errorCount) < 5)
    {
        printf("WARNING\n");
    }
    else
    {
        printf("CRITICAL\n");
    }

    printf("=========================================\n");
}