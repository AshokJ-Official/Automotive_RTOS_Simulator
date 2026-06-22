#include <stdio.h>
#include "../include/lin.h"

void initLINBus(LINBus *bus)
{
    bus->count = 0;

    bus->totalFramesSent = 0;
    bus->totalFramesReceived = 0;

    bus->errorCount = 0;
}

void sendLINFrame(LINBus *bus)
{
    if(bus->count >= MAX_LIN_FRAMES)
    {
        printf("LIN Buffer Full\n");

        bus->errorCount++;

        return;
    }

    printf("Enter Source ECU ID: ");
    scanf("%d",
          &bus->frames[bus->count].sourceECU);

    printf("Enter LIN ID: ");
    scanf("%d",
          &bus->frames[bus->count].lin_id);

    printf("Enter Data: ");
    scanf("%d",
          &bus->frames[bus->count].data);

    bus->count++;

    bus->totalFramesSent++;

    printf("LIN Frame Sent Successfully\n");
    
}

void receiveLINFrame(LINBus *bus)
{
    int i;

    LINFrame frame;

    if(bus->count == 0)
    {
        printf("No LIN Frames Available\n");

        bus->errorCount++;

        return;
    }

    frame = bus->frames[0];

    printf("\n=====================================\n");
    printf("         LIN FRAME RECEIVED\n");
    printf("=====================================\n");

    printf("Source ECU : %d\n",
           frame.sourceECU);

    printf("LIN ID     : %d\n",
           frame.lin_id);

    printf("Data       : %d\n",
           frame.data);

    for(i = 0;
        i < bus->count - 1;
        i++)
    {
        bus->frames[i] =
        bus->frames[i + 1];
    }

    bus->count--;

    bus->totalFramesReceived++;
    
}

void displayLINFrames(LINBus *bus)
{
    int i;

    if(bus->count == 0)
    {
        printf("No LIN Frames Available\n");
        return;
    }

    printf("\n=====================================\n");
    printf("          LIN BUS TRAFFIC\n");
    printf("=====================================\n");

    for(i = 0;
        i < bus->count;
        i++)
    {
        printf("Frame %d\n",
               i + 1);

        printf("Source ECU : %d\n",
               bus->frames[i].sourceECU);

        printf("LIN ID     : %d\n",
               bus->frames[i].lin_id);

        printf("Data       : %d\n",
               bus->frames[i].data);

        printf("-------------------------------------\n");
    }
}

void displayLINStatistics(LINBus *bus)
{
    int busLoad;

    busLoad =
    (bus->count * 100) /
    MAX_LIN_FRAMES;

    printf("\n=====================================\n");
    printf("        LIN BUS STATISTICS\n");
    printf("=====================================\n");

    printf("Frames Sent      : %d\n",
           bus->totalFramesSent);

    printf("Frames Received  : %d\n",
           bus->totalFramesReceived);

    printf("Frames In Buffer : %d\n",
           bus->count);

    printf("Error Count      : %d\n",
           bus->errorCount);

    printf("Bus Load         : %d%%\n",
           busLoad);

    printf("=====================================\n");
}