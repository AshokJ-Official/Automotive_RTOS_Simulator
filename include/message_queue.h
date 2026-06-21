#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#define MAX_MESSAGES 10

typedef struct
{
    int data[MAX_MESSAGES];
    int front;
    int rear;
} MessageQueue;

void initMessageQueue(MessageQueue *mq);

int sendMessage(MessageQueue *mq,
                int message);

int receiveMessage(MessageQueue *mq);

void displayMessages(MessageQueue *mq);

#endif