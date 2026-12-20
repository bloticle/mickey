#include "NiSystem/NiMemObject.h"
// Factories with a floating-point member immediately after the dispatch pointer.
// Most have a companion accessor that writes the same default to caller storage.
struct FloatInstance {
    const void* dispatch;
    float value;
};

extern "C" {
void Initialize(FloatInstance*);
extern const char dispatchTable[];
extern const float initialValue;

FloatInstance* Create() {
    unsigned tag = 0;
    FloatInstance* instance = static_cast<FloatInstance*>(NiNewObject(sizeof(FloatInstance), &tag));
    if (instance) {
        Initialize(instance);
        instance->dispatch = dispatchTable;
        instance->value = initialValue;
    }
    return instance;
}

#ifdef WriteDefault
void WriteDefault(const FloatInstance*, float& out) {
    out = initialValue;
}
#endif
}
