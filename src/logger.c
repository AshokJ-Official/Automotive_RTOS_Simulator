#include <stdio.h>
#include <string.h>
#include "../include/logger.h"

void initLogger(Logger *logger)
{
    logger->count = 0;
}

void addLog(Logger *logger,
            const char *message)
{
    if(logger->count >= MAX_LOGS)
    {
        printf("Log Buffer Full\n");
        return;
    }

    strcpy(logger->logs[logger->count],
           message);

    logger->count++;
}

void displayLogs(Logger *logger)
{
    int i;

    printf("\n=====================================\n");
    printf("          SYSTEM LOGS\n");
    printf("=====================================\n");

    if(logger->count == 0)
    {
        printf("No Logs Available\n");
        return;
    }

    for(i = 0; i < logger->count; i++)
    {
        printf("%d. %s\n",
               i + 1,
               logger->logs[i]);
    }

    printf("=====================================\n");
}