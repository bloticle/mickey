#include "NiSystem/NiMemObject.h"

// The factory returns the primary object pointer. Its constructor can be
// shared by several factories. The concrete class names remain unknown.
extern "C" {
struct Instance {
    const void* dispatch;
};

#ifdef FACTORY
Instance* Construct(void* storage);

Instance* CreateInstance() {
    unsigned flags = 0;
    Instance* instance = static_cast<Instance*>(NiNewObject(OBJECT_SIZE, &flags));
    if (instance)
        instance = Construct(instance);
    return instance;
}
#else
void InitializeBase(Instance* object);
extern const char dispatchTable[];

Instance* Construct(Instance* object) {
    InitializeBase(object);
    object->dispatch = dispatchTable;
    return object;
}
#endif
}
