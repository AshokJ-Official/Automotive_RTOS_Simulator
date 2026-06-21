#ifndef CAN_H
#define CAN_H

#define MAX_CAN_FRAMES 20

typedef struct
{
    int can_id;
    char sourceName[30];
    int dlc;
    int data[8];

    int sourceECU;

} CANFrame;

typedef struct
{
    CANFrame frames[MAX_CAN_FRAMES];

    int count;

    int totalFramesSent;
    int totalFramesReceived;

    int errorCount;

} CANBus;

void initCANBus(CANBus *bus);

void sendCANFrame(CANBus *bus);

void receiveCANFrame(CANBus *bus);

void displayCANFrames(CANBus *bus);

void displayCANStatistics(CANBus *bus);

#endif