#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "queue.h"
#include "task.h"

void roundRobinScheduler(Queue *q,
                         TCB tasks[],
                         int taskCount);

#endif