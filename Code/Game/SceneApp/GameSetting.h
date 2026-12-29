#pragma once
#include "Components/ComponentProperties.h"
#include "ReferenceCount.h"

struct GameSetting : ReferenceCounted {
    unsigned references;
    char unknown08[16];
    int integer;
    float value;
};

extern "C" {
extern void* settings;
extern const float minimum, maximum;
GameSetting* FindSetting(void*,const char*,const char*,float,float);
}

inline void AssignSetting(GameSetting*& slot, const char* name,const char* fallback) {
    GameSetting* next = FindSetting(settings,name,fallback,minimum,maximum);
    if (slot != next) {
        GameSetting* previous = slot;
        if (previous && !DecrementReference(previous->references))
            previous->DeleteThis();
        slot = next;
        if (slot)
            IncrementReference(slot->references);
    }
}

struct SettingSlot {
    GameSetting* setting;
    char unknown04[12];
};
