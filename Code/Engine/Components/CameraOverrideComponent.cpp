#include "NiSystem/NiMemObject.h"
// Names are provisional; retail registration proves the component association.
extern "C" void* ConstructCameraOverride(void* storage);
extern "C" void* CreateCameraOverride() {
    unsigned allocationTag = 0;
    void* object = NiNewObject(0x30, &allocationTag);
    if (object) object = ConstructCameraOverride(object);
    if (object) object = static_cast<char*>(object) + 8;
    return object;
}
