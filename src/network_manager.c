#include <stdio.h>
#include "../include/network_manager.h"

void displayNetworkStatus(CANBus *canBus,
                          LINBus *linBus)
{
    int totalErrors;

    totalErrors =
        canBus->errorCount +
        linBus->errorCount;

    printf("\n=====================================\n");
    printf("      VEHICLE NETWORK MANAGER\n");
    printf("=====================================\n");

    printf("\nCAN NETWORK\n");

    printf("Frames Sent      : %d\n",
           canBus->totalFramesSent);

    printf("Frames Received  : %d\n",
           canBus->totalFramesReceived);

    printf("Errors           : %d\n",
           canBus->errorCount);

    printf("Bus Load         : %d%%\n",
           (canBus->count * 100) /
           MAX_CAN_FRAMES);

    printf("\nLIN NETWORK\n");

    printf("Frames Sent      : %d\n",
           linBus->totalFramesSent);

    printf("Frames Received  : %d\n",
           linBus->totalFramesReceived);

    printf("Errors           : %d\n",
           linBus->errorCount);

    printf("\nNETWORK HEALTH : ");

    if(totalErrors == 0)
    {
        printf("HEALTHY\n");
    }
    else if(totalErrors < 5)
    {
        printf("WARNING\n");
    }
    else
    {
        printf("CRITICAL\n");
    }

    printf("\nTotal Network Errors : %d\n",
           totalErrors);

    printf("=====================================\n");
}