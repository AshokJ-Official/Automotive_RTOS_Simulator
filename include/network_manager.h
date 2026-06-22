#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include "can.h"
#include "lin.h"

void displayNetworkStatus(CANBus *canBus,
                          LINBus *linBus);

#endif