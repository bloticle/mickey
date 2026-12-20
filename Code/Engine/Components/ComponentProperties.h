#pragma once
#include "Components/Dispatch.h"
#include "Components/PropertyDescriptor.h"

struct PropertyDefaults;

// Offsets from the primary dispatch pointer. These ranges describe the
// observed Wii slots, not an inferred hierarchy of original base classes.
struct ComponentBase : Unresolved<0x08, 0x100> {};
struct NamedComponent : Unresolved<0x100, 0x1EC, ComponentBase> {
    virtual void CopyName(Name*) = 0;
};
struct PropertyInterface : Unresolved<0x1F0, 0x274, NamedComponent> {
    virtual int ReadBool(const Name*, unsigned char*, unsigned) = 0;
};

struct TypedComponent : Unresolved<0x278, 0x304, PropertyInterface> {
    virtual unsigned char GetFastLookupID() const = 0;
};

struct ComponentProperties : TypedComponent {
    virtual unsigned GetPropertyDescCount() const = 0;
    virtual PropertyDescriptor* GetPropertyDescription(unsigned) const = 0;

    char unknown04[0x10];
    PropertyValue** values;
    unsigned short count;
    char unknown1A[0xE];
    PropertyDefaults* defaults;

    PropertyDescriptor* FindDescriptor(const Name* name) {
        unsigned length = GetPropertyDescCount();
        for (unsigned i = 0; i < length; ++i) {
            PropertyDescriptor* descriptor = GetPropertyDescription(i);
            if (descriptor->fields[0].text == name->text)
                return descriptor;
        }
        return 0;
    }
};

struct PropertyCollection : Unresolved<8, 0xC> {
    virtual int IsArray() = 0;
    virtual unsigned Size() = 0;
};
struct NamedValue : Unresolved<0x14, 0x20, PropertyCollection> {
    virtual const Name* GetName() = 0;
};
struct PropertyValue : Unresolved<0x24, 0x48, NamedValue> {
    virtual const unsigned char* Read(ComponentProperties*) = 0;
};
struct BoolArray {
    unsigned char* data;
};
struct BoolArrayValue : PropertyValue {
    BoolArray items;
};

extern "C" {
PropertyValue* FindValue(ComponentProperties*, PropertyDescriptor*, int);
int DefaultBool(PropertyDefaults*, const Name*, unsigned char*, int);
BoolArray* GetArray(PropertyValue*);
}
