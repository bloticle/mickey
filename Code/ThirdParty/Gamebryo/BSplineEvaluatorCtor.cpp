// Gamebryo NiBSplineEvaluator 2-pointer constructor pattern (DOL, 196 B).
#include "Containers/RetainedPointer.h"

struct Evaluator {
    const void* vtbl;
    char pad[0x20];
    float f24;
    float f28;
    RetainedPointer p2C;
    RetainedPointer p30;
};

extern "C" {
void BaseCtor(Evaluator* self);
extern const void* gVtable;
extern const float gFloat0;
extern const float gFloat1;

Evaluator* Entry(Evaluator* self, RetainedObject* a, RetainedObject* b) {
    BaseCtor(self);
    self->vtbl = &gVtable;
    self->f24 = gFloat0;
    self->f28 = gFloat1;
    self->p2C.object = a;
    if (a) {
        a->Retain();
    }
    self->p30.object = b;
    if (b) {
        b->Retain();
    }
    return self;
}
}
