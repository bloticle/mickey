#include "Components/ComponentProperties.h"
#include "NiSystem/NiMemObject.h"

// A value's descriptor creates an instance and can also report its default
// without allocating an instance. The two paths use the same value.
typedef SCALAR_TYPE DefaultType;
struct DefaultInstance {
    const void* dispatch;
    DefaultType value;
};

extern "C" {
extern const char valueDispatch[];
void InitializeValue(DefaultInstance*);

#ifdef NAME_DEFAULT
extern char initialName[], reportedName[];

#endif

#ifdef POINT_DEFAULT
extern const float horizontal, vertical;
inline void SetPoint(PropertyTriple& point, float x, float y, float z) {
    point.x = x;
    point.y = y;
    point.z = z;
}
#endif

DefaultInstance* CreateDefault() {
    unsigned tag = 0;
    DefaultInstance* instance = static_cast<DefaultInstance*>(NiNewObject(sizeof(DefaultInstance), &tag));
    if (instance) {
        InitializeValue(instance);
        instance->dispatch = valueDispatch;
#ifdef NAME_DEFAULT
        AssignName(&instance->value, initialName);
#elif defined(POINT_DEFAULT)
        PropertyTriple point;
        SetPoint(point, horizontal, vertical, horizontal);
        instance->value = point;
#else
        instance->value = INITIAL_VALUE;
#endif
    }
    return instance;
}

#ifdef ACCESS_OFFSET
PropertyValue* AccessValue(PropertyDescriptor*, ComponentProperties* owner) {
    char* base = reinterpret_cast<char*>(owner);
#ifdef OWNER_ADJUST
    if (base)
        base -= OWNER_ADJUST;
#endif
    return reinterpret_cast<PropertyValue*>(base + ACCESS_OFFSET);
}
#endif

void ReadDefaultValue(PropertyDescriptor*, DefaultType* out) {
#ifdef NAME_DEFAULT
    if (out->text != reportedName) {
        Name old = *out;
        out->text = Intern(reportedName);
        ReleaseName(&old);
    }
#elif defined(POINT_DEFAULT)
    PropertyTriple point;
    SetPoint(point, horizontal, vertical, horizontal);
    *out = point;
#else
    *out = INITIAL_VALUE;
#endif
}
}
