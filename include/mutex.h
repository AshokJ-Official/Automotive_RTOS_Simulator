#ifndef MUTEX_H
#define MUTEX_H

typedef struct
{
    int locked;
    int ownerTaskId;
} Mutex;

void initMutex(Mutex *m);

int lockMutex(Mutex *m,
              int taskId);

void unlockMutex(Mutex *m);

#endif