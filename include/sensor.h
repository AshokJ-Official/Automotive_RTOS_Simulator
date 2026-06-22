#ifndef SENSOR_H
#define SENSOR_H

typedef struct
{
    int engineTemp;
    int vehicleSpeed;
    int fuelLevel;
    int batteryVoltage;
    int radarDistance;

} SensorData;

void initSensors(SensorData *s);
void updateSensors(SensorData *s);
void displaySensors(SensorData *s);

#endif