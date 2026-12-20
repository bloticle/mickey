#pragma once
#include "Scripting/ScriptArgs.h"

struct TriggerContext {
    char unknown00[12];
    Handle self, activator, previous;
};

struct EntityDirectory;
struct ScriptVector { float x, y, z, w; } __attribute__((aligned(16)));
struct ScriptEvent {
    unsigned short type;
    unsigned instigator, activator;
    const void* dispatch;
};

extern "C" {
extern TriggerContext* context;
extern EntityDirectory* directory;
extern const char eventTable[];
void SendEvent(EntityDirectory*, ScriptEvent*, int);
}
