#include <stdio.h>
#include "../include/mutex.h"

void initMutex(Mutex *m)
{
    m->locked = 0;
    m->ownerTaskId = -1;
}

int lockMutex(Mutex *m,
              int taskId)
{
    if(m->locked == 0)
    {
        m->locked = 1;
        m->ownerTaskId = taskId;

        printf("Mutex Acquired By Task %d\n",
               taskId);
        

        return 1;
    }

    printf("Mutex Busy\n");

    return 0;
}

void unlockMutex(Mutex *m)
{
    printf("Mutex Released By Task %d\n",
           m->ownerTaskId);

    m->locked = 0;
    m->ownerTaskId = -1;
    
}