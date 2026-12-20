#pragma once
#include "Name.h"

struct JPSGeneralEntity;

struct JPSPropertyTemplate {
    Name name;
    unsigned char type, flags;
    char unknown06[2];
    void** items;
    unsigned short count;
};

struct JPSComponentTemplate {
    Name name;
    unsigned id, parentID;
    JPSPropertyTemplate** entries;
    unsigned short count, capacity;
    JPSComponentTemplate* parent;
    unsigned dataOffset;
};

// Provisional names. The Wii release path walks the parent at 0x18.
struct JPSEntityTemplate {
    Name name;
    unsigned id, parentID;
    void* unknown0C;
    JPSComponentTemplate** defaults;
    unsigned short count, capacity;
    JPSEntityTemplate* parent;
    void* unknown1C;
    unsigned references;
    JPSGeneralEntity* instance;
};

struct EntityReference {
    unsigned id;
    JPSGeneralEntity* instance;
};

struct JPSTemplateManager;
extern "C" {
void* memset(void*, int, unsigned long);
extern JPSTemplateManager* registry;
JPSEntityTemplate* FindEntityTemplate(JPSTemplateManager*, const unsigned*);
JPSComponentTemplate* DestroyDefaults(JPSComponentTemplate*, short);
void UpdateEntityPointer(JPSPropertyTemplate*);
JPSGeneralEntity* FindEntity(JPSTemplateManager*, const unsigned*);
JPSEntityTemplate* DestroyEntityTemplate(JPSEntityTemplate*, short);
}
inline bool IsNullID(const unsigned* id) {
    unsigned empty;
    memset(&empty, 0, sizeof(empty));
    return *id == empty;
}

template<class T>
inline void ClearArray(T*** items, unsigned short* count, unsigned short* capacity, void (*release)(void*, T**)) {
    if (items) {
        if (*items) {
            char allocator;
            *count = 0;
            release(&allocator, *items);
            *items = 0;
        }
        *capacity = 0;
    }
}
