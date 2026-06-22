#ifndef LOGGER_H
#define LOGGER_H

#define MAX_LOGS 100

typedef struct
{
    char logs[MAX_LOGS][100];
    int count;

} Logger;

void initLogger(Logger *logger);

void addLog(Logger *logger,
            const char *message);

void displayLogs(Logger *logger);

#endif