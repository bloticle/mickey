#pragma once
#include "Components/PropertyInterface.h"
#include "Components/ComponentProperties.h"

struct ComponentHeader {
    const char* dispatch;
    unsigned references;
    InterfaceStorage secondary;
    PropertyValue** values;
    unsigned short count, capacity;
    JPSGeneralEntity* owner;
    unsigned char flags;
    Name category;
    JPSComponentTemplate* defaults;
};

// Common prefix before property storage and optional additional interfaces.
extern "C" {
ComponentHeader* InitBase(ComponentHeader*, Name*, void*, unsigned);
ComponentHeader* InitWithContext(ComponentHeader*, Name*, void*, unsigned, void*);
const char** InitListener(const char**);
void InitHandle(unsigned*);
void InitChannels(float*);
void InitAudioLink(PropertyArray<void*>*, unsigned);
}
