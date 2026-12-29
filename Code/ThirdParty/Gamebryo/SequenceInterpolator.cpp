// Gamebryo NiInterpolator::GetSequenceInterpolator sub-data pattern (DOL, 292 B).
#include "Containers/RetainedPointer.h"

struct RawRetainedPtr {
    RetainedObject* object;

    inline void ReleaseMember() {
        if (object) {
            int enabled = OSDisableInterrupts();
            unsigned int count = --object->references;
            OSRestoreInterrupts(enabled != 0);
            if (count == 0) {
                object->DeleteThis();
            }
        }
    }
};

struct KeyDataHost {
    char pad[8];
    unsigned int numKeys; // +0x08
    void* keys;           // +0x0C
    unsigned int keySize; // +0x10
};

extern "C" {
void CreateInterp(RawRetainedPtr* out);
void CreateKeysFromRange(unsigned int keyType, unsigned int keySize, void* keys, unsigned int numKeys,
                         unsigned int* outNumKeys, void** outKeys, float startTime, float endTime);
void ReplaceKeys(RetainedObject* interp, unsigned int numKeys, void* keys, unsigned int keySize);

void Entry(RawRetainedPtr* out, KeyDataHost* self, float startTime, float endTime) {
    unsigned int outNumKeys;
    void* outKeys;
    RawRetainedPtr temp;
    CreateInterp(&temp);
    RetainedObject* obj = temp.object;
    out->object = obj;
    if (obj) {
        obj->Retain();
    }
    temp.ReleaseMember();
    if (self->numKeys != 0) {
        outNumKeys = 0;
        outKeys = 0;
        CreateKeysFromRange(KEY_TYPE, self->keySize, self->keys, self->numKeys,
                            &outNumKeys, &outKeys, startTime, endTime);
        ReplaceKeys(out->object, outNumKeys, outKeys, self->keySize);
    }
}
}
