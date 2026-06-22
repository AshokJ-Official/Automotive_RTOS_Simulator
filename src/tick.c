#include <stdio.h>
#include "../include/tick.h"

int systemTick = 0;

void incrementTick()
{
    systemTick++;

    printf("\n========== SYSTEM TICK %d ==========\n",
           systemTick);
}

int getCurrentTick()
{
    return systemTick;
}