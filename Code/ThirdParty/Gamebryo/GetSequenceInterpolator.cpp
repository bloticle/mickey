// Gamebryo NiKeyBasedInterpolator::GetSequenceInterpolator pattern (DOL, 336 B).
#include "Containers/RetainedPointer.h"

struct RawRetainedPtr {
    RetainedObject* object;
};

struct InterpHost {
#if LAST_OFF < DATA_OFF
    char pad0[LAST_OFF];
    unsigned int lastIdx;
#if DATA_OFF > LAST_OFF + 4
    char pad1[DATA_OFF - LAST_OFF - 4];
#endif
    RetainedPointer data;
#else
    char pad[DATA_OFF];
    RetainedPointer data;
#if LAST_OFF > DATA_OFF + 4
    char pad2[LAST_OFF - DATA_OFF - 4];
#endif
    unsigned int lastIdx;
#endif
};

extern "C" {
InterpHost* BaseClone(InterpHost* self);
void CreateSubData(RawRetainedPtr* out, RetainedObject* data, float startTime, float endTime);

InterpHost* Entry(InterpHost* self, float startTime, float endTime) {
    InterpHost* clone = BaseClone(self);
    RetainedObject* data = self->data.object;
    if (data) {
        RawRetainedPtr sub;
        CreateSubData(&sub, data, startTime, endTime);
        RetainedObject* newObj = sub.object;
        if (clone->data.object != newObj) {
            if (clone->data.object) {
                clone->data.object->Release();
            }
            clone->data.object = newObj;
            if (newObj) {
                newObj->Retain();
            }
        }
        clone->lastIdx = 0;
        if (sub.object) {
            sub.object->Release();
        }
    }
    return clone;
}
}
