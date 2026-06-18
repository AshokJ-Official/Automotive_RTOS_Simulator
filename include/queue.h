#ifndef QUEUE_H
#define QUEUE_H

#define QUEUE_SIZE 10

typedef struct
{
    int data[QUEUE_SIZE];
    int front;
    int rear;
} Queue;

void initQueue(Queue *q);
void enqueue(Queue *q, int taskId);
int dequeue(Queue *q);
void displayQueue(Queue *q);

#endif