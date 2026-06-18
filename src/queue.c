#include <stdio.h>
#include "../include/queue.h"

void initQueue(Queue *q)
{
    q->front = -1;
    q->rear = -1;
}
void enqueue(Queue *q, int taskId)
{
    if(q->rear == QUEUE_SIZE - 1)
    {
        printf("Queue Full\n");
        return;
    }

    if(q->front == -1)
    {
        q->front = 0;
    }

    q->rear++;

    q->data[q->rear] = taskId;
}
int dequeue(Queue *q)
{
    int taskId;

    if(q->front == -1)
    {
        printf("Queue Empty\n");
        return -1;
    }

    taskId = q->data[q->front];

    if(q->front == q->rear)
    {
        q->front = -1;
        q->rear = -1;
    }
    else
    {
        q->front++;
    }

    return taskId;
}
void displayQueue(Queue *q)
{
    int i;

    if(q->front == -1)
    {
        printf("Queue Empty\n");
        return;
    }

    printf("\nReady Queue\n");

    for(i = q->front; i <= q->rear; i++)
    {
        printf("%d\n", q->data[i]);
    }
}