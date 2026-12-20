#include "Components/ComponentProperties.h"

extern "C" {
__declspec(noinline) int ReadByName(ComponentProperties*, const Name*, unsigned char*, unsigned);
__declspec(noinline) int ReadByDescriptor(ComponentProperties*, PropertyDescriptor*, unsigned char*, unsigned);
__declspec(noinline) unsigned char ReadArray(ComponentProperties*, PropertyValue*, unsigned char*, unsigned);
__declspec(noinline) unsigned char ReadScalar(ComponentProperties*, PropertyValue*, unsigned char*);

int ReadBool(ComponentProperties* self, const Name* name, unsigned char* out, unsigned index) {
    return ReadByName(self, name, out, index);
}

int ReadByName(ComponentProperties* self, const Name* name, unsigned char* out, unsigned index) {
    PropertyDescriptor* descriptor = self->FindDescriptor(name);
    if (!descriptor)
        return 0;
    return ReadByDescriptor(self, descriptor, out, index);
}

int ReadByDescriptor(ComponentProperties* self, PropertyDescriptor* descriptor, unsigned char* out, unsigned index) {
    PropertyValue* value = FindValue(self, descriptor, 0);
    // An unset scalar can still inherit a value or use its descriptor default.
    if (!value) {
        if (!DefaultBool(self->defaults, &descriptor->fields[0], out, index)) {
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

unsigned char ReadArray(ComponentProperties*, PropertyValue* value, unsigned char* out, unsigned index) {
    *out = GetArray(value)->data[static_cast<unsigned short>(index)];
    return 1;
}

unsigned char ReadScalar(ComponentProperties* self, PropertyValue* value, unsigned char* out) {
    *out = *value->Read(self);
    return 1;
}
}
