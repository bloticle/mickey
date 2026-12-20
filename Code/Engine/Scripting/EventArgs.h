#pragma once
#include "Scripting/ScriptArgs.h"

struct EventVector { float x, y, z, w; };
struct EventHeader {
    unsigned short type;
    unsigned short unknown02;
    Handle instigator, activator;
    unsigned unknown0C;
};
struct Stimulus : EventHeader {
    bool directHit;
    char unknown11[15];
    EventVector direction, center;
    char unknown40[8];
    const char* alias;
};
struct DamageEvent : EventHeader {
    char unknown10[8];
    Stimulus* stimulus;
};
struct BrainEvent : EventHeader {
    int message;
    char unknown14[12];
    EventVector vector;
    Handle entity;
};
struct TargetSetEvent : EventHeader { Handle newTarget, oldTarget; };
struct IntegerEvent : EventHeader { int value; };
struct StringEvent : EventHeader { const char* text; };
struct JigsawEvent : EventHeader { EventVector position; int ammoType; };

extern "C" {
void PopPointer(ScriptArgs*, const void*&);
void PushVector(ScriptArgs*, const EventVector&);
void PushString(ScriptArgs*, const char*);
}
