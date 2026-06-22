#include <stdio.h>
#include "../include/semaphore.h"

void initSemaphore(Semaphore *sem, int value)
{
    sem->count = value;
}

int waitSemaphore(Semaphore *sem)
{
    if(sem->count > 0)
    {
        sem->count--;

        printf("Semaphore Acquired\n");
      

        return 1;
    }

    printf("Semaphore Busy\n");

    return 0;
}

void signalSemaphore(Semaphore *sem)
{
    sem->count++;

    printf("Semaphore Released\n");
    
}