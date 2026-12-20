#include "Components/ComponentProperties.h"

extern "C" {
#ifdef AccessValue
PropertyValue* AccessValue(PropertyDescriptor*, ComponentProperties* owner) {
#ifdef ACCESS_OFFSET
    char* base = reinterpret_cast<char*>(owner);
#ifdef OWNER_ADJUST
    if (base)
        base -= OWNER_ADJUST;
#endif
    return reinterpret_cast<PropertyValue*>(base + ACCESS_OFFSET);
#else
    return 0;
#endif
}
#endif

#ifdef CopyProperty
const void* ReadStorage(PropertyValue*);
void WriteStorage(ComponentProperties*, PropertyValue*, const void*);

void CopyProperty(PropertyDescriptor* self, ComponentProperties* dest, ComponentProperties* source) {
    PropertyValue* input = self->Access(source);
    PropertyValue* output = self->Access(dest);
    WriteStorage(dest, output, ReadStorage(input));
}

int HasAccessor(PropertyDescriptor*) { return 1; }
#endif

#ifdef NoAccessor
int HasAccessor(PropertyDescriptor*) { return 0; }
void CopyUnbound(PropertyDescriptor*, ComponentProperties*, ComponentProperties*) {}
PropertyValue* UnboundValue(PropertyDescriptor*, ComponentProperties*) { return 0; }
#endif

#ifdef PrimitiveName
extern Name primitiveName;
const Name* PrimitiveName(PropertyDescriptor*) { return &primitiveName; }
#endif

#ifdef IsArrayValue
int IsArrayValue(PropertyDescriptor*) { return IS_ARRAY; }
#endif

#ifdef ReadDefaultValue
typedef SCALAR_TYPE DefaultType;
#ifdef initialValue
#ifdef VECTOR_WIDTH
extern DefaultType initialValue;
#else
extern const DefaultType initialValue;
#endif
#endif
#ifdef EmptyItem
extern const char* const emptyName;
void EmptyItem(Name*);
#endif
void ReadDefaultValue(PropertyDescriptor*, DefaultType* out) {
#ifdef EmptyItem
    Name name;
    EmptyItem(&name);
    CopyInternedName(out, name);
    ReleaseName(&name);
#elif defined(VECTOR_WIDTH)
    out->x = initialValue.x;
    out->y = initialValue.y;
#if VECTOR_WIDTH > 2
    out->z = initialValue.z;
#endif
#if VECTOR_WIDTH > 3
    out->w = initialValue.w;
#endif
#elif defined(initialValue)
    *out = initialValue;
#else
    *out = 0;
#endif
}
#ifdef EmptyItem
void EmptyItem(Name* value) { value->text = emptyName; }
#endif
#endif
}
