#pragma once
#include "Components/ComponentProperties.h"

struct LogicTimer : ComponentProperties {
    float remaining;
    bool alternate;
};

struct TimerProperties {
    PropertyDescriptor* disabled;
    PropertyDescriptor* interval;
    PropertyDescriptor* useRandomInterval;
    PropertyDescriptor* minRandomInterval;
    PropertyDescriptor* maxRandomInterval;
};

extern "C" {
extern TimerProperties timerProperties;
void FireTimer(LogicTimer*);
void SetNewInterval(LogicTimer*);
}
