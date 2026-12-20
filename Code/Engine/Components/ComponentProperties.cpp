#include "Components/ComponentProperties.h"

// Each retail specialization has its own default reader and array accessor.
// The name scalar is separated from the array reader by RetainName in the REL.
typedef PROPERTY_TYPE ValueType;

#ifdef ARRAY_ACCESSOR
extern "C" PropertyArray<ValueType>* GetItems(PropertyValue* value) {
    return &static_cast<ArrayValue<ValueType>*>(value)->items;
}
#else

template<class T> inline void CopyValue(T* out, const T& value) {
    *out = value;
}

inline void CopyValue(Name* out, const Name& value) {
    const char* text = value.text;
    if (out->text != text) {
        Name copy = {text};
        RetainName(&copy);
        ReleaseName(out);
        *out = copy;
    }
}

extern "C" {
int ReadInherited(PropertyDefaults*, const Name*, ValueType*, int);
PropertyArray<ValueType>* GetItems(PropertyValue*);

__declspec(noinline) int ReadByName(ComponentProperties*, const Name*, ValueType*, unsigned);
__declspec(noinline) int ReadByDescriptor(ComponentProperties*, PropertyDescriptor*, ValueType*, unsigned);
__declspec(noinline) unsigned char ReadArray(ComponentProperties*, PropertyValue*, ValueType*, unsigned);
__declspec(noinline) unsigned char ReadScalar(ComponentProperties*, PropertyValue*, ValueType*);

#ifndef SCALAR_ONLY
int ReadProperty(ComponentProperties* self, const Name* name, ValueType* out, unsigned index) {
    return ReadByName(self, name, out, index);
}

int ReadByName(ComponentProperties* self, const Name* name, ValueType* out, unsigned index) {
    PropertyDescriptor* descriptor = self->FindDescriptor(name);
    if (!descriptor)
        return 0;
    return ReadByDescriptor(self, descriptor, out, index);
}

int ReadByDescriptor(ComponentProperties* self, PropertyDescriptor* descriptor, ValueType* out, unsigned index) {
    PropertyValue* value = FindValue(self, descriptor, 0);
    // An unset scalar can still inherit a value or use its descriptor default.
    if (!value) {
        if (!ReadInherited(self->defaults, &descriptor->fields[0], out, index)) {
            if (descriptor->IsArray())
                return 0;
            if (index)
                return 0;
            descriptor->ReadDefault(out);
        }
        return 1;
    }
    if (value->IsArray()) {
        if (index < value->Size())
            return ReadArray(self, value, out, index);
    } else if (!index) {
        return ReadScalar(self, value, out);
    }
    return 0;
}

unsigned char ReadArray(ComponentProperties*, PropertyValue* value, ValueType* out, unsigned index) {
    CopyValue(out, GetItems(value)->data[static_cast<unsigned short>(index)]);
    return 1;
}

#endif
#ifndef ARRAY_ONLY
unsigned char ReadScalar(ComponentProperties* self, PropertyValue* value, ValueType* out) {
    CopyValue(out, *static_cast<const ValueType*>(value->Read(self)));
    return 1;
}
#endif
}
#endif
