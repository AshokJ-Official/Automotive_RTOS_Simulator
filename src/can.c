#include <stdio.h>
#include "../include/can.h"

void initCANBus(CANBus *bus)
{
    bus->count = 0;

    bus->totalFramesSent = 0;
    bus->totalFramesReceived = 0;

    bus->errorCount = 0;
}

void sendCANFrame(CANBus *bus)
{
    int i;

    if(bus->count >= MAX_CAN_FRAMES)
    {
        printf("CAN Buffer Full\n");

        bus->errorCount++;

        return;
    }

    printf("Enter Source ECU ID: ");
    scanf("%d",
          &bus->frames[bus->count].sourceECU);

    printf("Enter CAN ID: ");
    scanf("%d",
          &bus->frames[bus->count].can_id);

    printf("Enter DLC (1-8): ");
    scanf("%d",
          &bus->frames[bus->count].dlc);

    if(bus->frames[bus->count].dlc < 1 ||
       bus->frames[bus->count].dlc > 8)
    {
        printf("Invalid DLC\n");

        bus->errorCount++;

        return;
    }

    for(i = 0;
        i < bus->frames[bus->count].dlc;
        i++)
    {
        printf("Data[%d]: ", i);

        scanf("%d",
              &bus->frames[bus->count].data[i]);
    }

    bus->count++;

    bus->totalFramesSent++;

    printf("CAN Frame Sent Successfully\n");
    
}

void receiveCANFrame(CANBus *bus)
{
    int i;
    CANFrame frame;

    if(bus->count == 0)
    {
        printf("No CAN Frames Available\n");

        bus->errorCount++;

        return;
    }

    frame = bus->frames[0];

    printf("\n=====================================\n");
    printf("         CAN FRAME RECEIVED\n");
    printf("=====================================\n");

    printf("Source ECU : %d\n",
           frame.sourceECU);

    printf("CAN ID     : %d\n",
           frame.can_id);

    printf("DLC        : %d\n",
           frame.dlc);

    printf("DATA       : ");

    for(i = 0; i < frame.dlc; i++)
    {
        printf("%d ",
               frame.data[i]);
    }

    printf("\n");

    for(i = 0; i < bus->count - 1; i++)
    {
        bus->frames[i] =
        bus->frames[i + 1];
    }

    bus->count--;

    bus->totalFramesReceived++;
    
}

void displayCANFrames(CANBus *bus)
{
    int i;
    int j;

    if(bus->count == 0)
    {
        printf("No CAN Frames Available\n");
        return;
    }

    printf("\n=====================================\n");
    printf("          CAN BUS TRAFFIC\n");
    printf("=====================================\n");

    for(i = 0; i < bus->count; i++)
    {
        printf("Frame %d\n", i + 1);

        printf("Source ECU : %d\n",
               bus->frames[i].sourceECU);

        printf("CAN ID     : %d\n",
               bus->frames[i].can_id);

        printf("DLC        : %d\n",
               bus->frames[i].dlc);

        printf("DATA       : ");

        for(j = 0;
            j < bus->frames[i].dlc;
            j++)
        {
            printf("%d ",
                   bus->frames[i].data[j]);
        }

        printf("\n-------------------------------------\n");
    }
}

void displayCANStatistics(CANBus *bus)
{
    int busLoad;

    busLoad =
    (bus->count * 100) /
    MAX_CAN_FRAMES;

    printf("\n=====================================\n");
    printf("        CAN BUS STATISTICS\n");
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