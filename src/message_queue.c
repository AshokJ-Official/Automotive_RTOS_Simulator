#include <stdio.h>
#include "../include/message_queue.h"

void initMessageQueue(MessageQueue *mq)
{
    mq->front = -1;
    mq->rear = -1;
}

int sendMessage(MessageQueue *mq,
                int message)
{
    if(mq->rear == MAX_MESSAGES - 1)
    {
        printf("Message Queue Full\n");
        return 0;
    }

    if(mq->front == -1)
    {
        mq->front = 0;
    }

    mq->rear++;

    mq->data[mq->rear] = message;

    printf("Message %d Sent\n",
           message);
    
    

    return 1;
}

int receiveMessage(MessageQueue *mq)
{
    int message;
    int i;

    if(mq->front == -1)
    {
        printf("Message Queue Empty\n");
        return -1;
    }

    message = mq->data[mq->front];

    for(i = 0; i < mq->rear; i++)
    {
        mq->data[i] = mq->data[i + 1];
    }

    mq->rear--;

    if(mq->rear < 0)
    {
        mq->front = -1;
        mq->rear = -1;
    }

    printf("Message %d Received\n",
           message);

   

    return message;
}

void displayMessages(MessageQueue *mq)
{
    int i;

    if(mq->front == -1)
    {
        printf("No Messages\n");
        return;
    }

    printf("\nMessage Queue:\n");

    for(i = mq->front;
        i <= mq->rear;
        i++)
    {
        printf("%d ",
               mq->data[i]);
    }

    printf("\n");
}