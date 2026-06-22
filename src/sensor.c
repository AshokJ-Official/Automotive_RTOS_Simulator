#include <stdio.h>
#include <stdlib.h>
#include "../include/sensor.h"

void initSensors(SensorData *s)
{
    s->engineTemp = 85;
    s->vehicleSpeed = 0;
    s->fuelLevel = 100;
    s->batteryVoltage = 12;
    s->radarDistance = 50;
}

void updateSensors(SensorData *s)
{
    s->engineTemp =
        80 + rand() % 21;

    s->vehicleSpeed =
        rand() % 121;

    s->fuelLevel =
        rand() % 101;

    s->batteryVoltage =
        11 + rand() % 3;

    s->radarDistance =
        1 + rand() % 100;

    printf("Sensor Values Updated\n");
    
}

void displaySensors(SensorData *s)
{
    printf("\n=====================================\n");
    printf("         SENSOR DASHBOARD\n");
    printf("=====================================\n");

    printf("Engine Temperature : %d C\n",
           s->engineTemp);

    printf("Vehicle Speed      : %d km/h\n",
           s->vehicleSpeed);

    printf("Fuel Level         : %d %%\n",
           s->fuelLevel);

    printf("Battery Voltage    : %d V\n",
           s->batteryVoltage);

    printf("Radar Distance     : %d m\n",
           s->radarDistance);

    printf("=====================================\n");
}