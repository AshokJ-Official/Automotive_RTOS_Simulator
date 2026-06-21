#ifndef LIN_H
#define LIN_H

#define MAX_LIN_FRAMES 20

typedef struct
{
    int sourceECU;

    char sourceName[30];
    
    int lin_id;

    int data;

} LINFrame;

typedef struct
{
    LINFrame frames[MAX_LIN_FRAMES];

    int count;

    int totalFramesSent;

    int totalFramesReceived;

    int errorCount;

} LINBus;

void initLINBus(LINBus *bus);

void sendLINFrame(LINBus *bus);

void receiveLINFrame(LINBus *bus);

void displayLINFrames(LINBus *bus);

void displayLINStatistics(LINBus *bus);

#endif