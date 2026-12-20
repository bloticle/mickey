#pragma once
#include "Components/Dispatch.h"
#include "Components/PropertyDescriptor.h"

struct JPSComponentTemplate;
struct JPSGeneralEntity;
struct EntityView;

// Offsets from the primary dispatch pointer. These ranges describe the
// observed Wii slots, not an inferred hierarchy of original base classes.
struct ComponentBase : Unresolved<0x08, 0x100> {};
struct NamedComponent : Unresolved<0x100, 0x1EC, ComponentBase> {
    virtual void CopyName(Name*) = 0;
};
struct PropertyPair { float x, y; };
struct PropertyTriple { float x, y, z; };
struct PropertyQuad { float x, y, z, w; };
struct PropertyMatrix {
    PropertyMatrix() {}
    float values[3][3];
    void SetColumn(int i, const PropertyTriple& v) {
        values[0][i] = v.x;
        values[1][i] = v.y;
        values[2][i] = v.z;
    }
};
typedef unsigned char PropertyByte;
typedef unsigned short PropertyUShort;
// The aggregate labels are provisional. The Wii readers establish the
// number of elements and the dispatch order, independently of EM2.
struct PropertyInterface : Unresolved<0x1F0, 0x270, NamedComponent> {
    virtual int ReadFloat(const Name*, float*, unsigned) = 0;
    virtual int ReadBool(const Name*, PropertyByte*, unsigned) = 0;
    virtual int ReadInt(const Name*, int*, unsigned) = 0;
    virtual int ReadUnsigned(const Name*, unsigned*, unsigned) = 0;
    virtual int ReadShort(const Name*, short*, unsigned) = 0;
    virtual int ReadUShort(const Name*, PropertyUShort*, unsigned) = 0;
    virtual int ReadName(const Name*, Name*, unsigned) = 0;
    virtual int ReadPoint2(const Name*, PropertyPair*, unsigned) = 0;
    virtual int ReadPoint3(const Name*, PropertyTriple*, unsigned) = 0;
    virtual int ReadRotation(const Name*, PropertyQuad*, unsigned) = 0;
    virtual int ReadMatrix(const Name*, PropertyMatrix*, unsigned) = 0;
    virtual int ReadColor(const Name*, PropertyTriple*, unsigned) = 0;
    virtual int ReadColorA(const Name*, PropertyQuad*, unsigned) = 0;
    virtual int ReadObject(const Name*, unsigned*, unsigned) = 0;
    virtual int ReadEntity(const Name*, EntityView**, unsigned) = 0;
};

struct PropertyWriter : Unresolved<0x2AC, 0x2B0, PropertyInterface> {
    virtual int WriteFloat(const Name*, float, unsigned) = 0;
    virtual int WriteBool(const Name*, PropertyByte, unsigned) = 0;
    virtual int WriteInt(const Name*, int, unsigned) = 0;
    virtual int WriteUnsigned(const Name*, unsigned, unsigned) = 0;
    virtual int WriteShort(const Name*, short, unsigned) = 0;
    virtual int WriteUShort(const Name*, PropertyUShort, unsigned) = 0;
    virtual int WriteName(const Name*, const Name*, unsigned) = 0;
    virtual int WritePoint2(const Name*, const PropertyPair*, unsigned) = 0;
    virtual int WritePoint3(const Name*, const PropertyTriple*, unsigned) = 0;
    virtual int WriteRotation(const Name*, const PropertyQuad*, unsigned) = 0;
    virtual int WriteMatrix(const Name*, const PropertyMatrix*, unsigned) = 0;
    virtual int WriteColor(const Name*, const PropertyTriple*, unsigned) = 0;
    virtual int WriteColorA(const Name*, const PropertyQuad*, unsigned) = 0;
    virtual int WriteObject(const Name*, unsigned, unsigned) = 0;
    virtual int WriteEntity(const Name*, EntityView*, unsigned) = 0;
};

struct TypedComponent : Unresolved<0x2EC, 0x304, PropertyWriter> {
    virtual unsigned char GetFastLookupID() const = 0;
};

struct ComponentProperties : TypedComponent {
    virtual unsigned GetPropertyDescCount() const = 0;
    virtual PropertyDescriptor* GetPropertyDescription(unsigned) const = 0;

    char unknown04[0x10];
    PropertyValue** values;
    unsigned short count;
    char unknown1A[0xE];
    JPSComponentTemplate* defaults;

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
    virtual void Resize(unsigned) = 0;
};
struct NamedValue : Unresolved<0x18, 0x20, PropertyCollection> {
    virtual const Name* GetName() = 0;
};
struct IndexedValue : Unresolved<0x24, 0x38, NamedValue> {
    virtual void InitValue(const void*) = 0;
    virtual void InitElement(const void*, unsigned) = 0;
    virtual void SetElement(ComponentProperties*, const void*, unsigned) = 0;
};
struct PropertyValue : Unresolved<0x44, 0x48, IndexedValue> {
    virtual const void* Read(ComponentProperties*) = 0;
    virtual void SetValue(ComponentProperties*, const void*) = 0;
};
template<class T> struct PropertyArray { T* data; };
template<class T> struct ArrayValue : PropertyValue {
    PropertyArray<T> items;
};

extern "C" {
PropertyValue* GetWritableValue(ComponentProperties*, const Name*);
PropertyValue* FindValue(ComponentProperties*, PropertyDescriptor*, int);
int DefaultBool(JPSComponentTemplate*, const Name*, unsigned char*, int);
}
