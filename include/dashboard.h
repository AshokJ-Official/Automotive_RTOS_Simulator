#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "task.h"
#include "can.h"
#include "lin.h"
#include "message_queue.h"
#include "sensor.h"

void displaySystemDashboard(
        TCB tasks[],
        int taskCount,
        CANBus *canBus,
        LINBus *linBus,
        MessageQueue *msgQueue,
        SensorData *sensors);

#endif