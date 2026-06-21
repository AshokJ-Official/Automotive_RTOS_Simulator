#ifndef SEMAPHORE_H
#define SEMAPHORE_H

typedef struct
{
    int count;
} Semaphore;

void initSemaphore(Semaphore *sem, int value);

int waitSemaphore(Semaphore *sem);

void signalSemaphore(Semaphore *sem);

#endif