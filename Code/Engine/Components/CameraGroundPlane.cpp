#include "CachedObject.h"

struct GroundPlane {
    char unknown[0x3C];
    void* samples;
    unsigned short count, capacity;
    char unknown44[0x20];
    CachedObject* speedUp;
    CachedObject* speedDown;
    CachedObject* jumpSpeedUp;
    CachedObject* movingSpeedUp;
    char unknown74[12];
    CachedObject* transitionSpeed;
    CachedObject* syncDistance;
    char unknown88[12];
};
struct SampleAllocator { unsigned state; };

extern "C" {
void Free(SampleAllocator*,void*);
void DestroyComponent(GroundPlane*,int);
void NiDeleteObject(void*,unsigned);

#ifdef RANGE_DestroyGroundPlane
GroundPlane* DestroyGroundPlane(GroundPlane* self,int deleting) {
    if (self) {
        ReleaseSlot(&self->syncDistance);
        ReleaseSlot(&self->transitionSpeed);
        ReleaseSlot(&self->movingSpeedUp);
        ReleaseSlot(&self->jumpSpeedUp);
        ReleaseSlot(&self->speedDown);
        ReleaseSlot(&self->speedUp);
        if (&self->samples) {
            if (self->samples) {
                SampleAllocator allocator;
                self->count = 0;
                Free(&allocator,self->samples);
                self->samples = 0;
            }
            self->capacity = 0;
        }
        DestroyComponent(self,0);
        if (deleting > 0)
            NiDeleteObject(self,sizeof(GroundPlane));
    }
    return self;
}
#endif
}
