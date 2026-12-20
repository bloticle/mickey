#include "Components/ComponentProperties.h"

#if defined(DRAFT_EntityReader) || defined(ENTITY_WRITER)
#include "Entities/EntityLookup.h"
// Only the eight-byte displacement to the entity interface is established.
struct EntityBase {
    virtual void Destroy() = 0;
    unsigned references;
};
struct JPSGeneralEntity : EntityBase, EntityView {};
#endif

// Each retail specialization has its own default reader and array accessor.
// The name scalar is separated from the array reader by RetainName in the REL.
typedef PROPERTY_TYPE ValueType;

#ifdef WRITE_PROPERTY
extern "C" {
__declspec(noinline) int WriteByName(ComponentProperties*, const Name*, const ValueType*, unsigned);
__declspec(noinline) void WriteArray(ComponentProperties*, PropertyValue*, const ValueType*, unsigned);
__declspec(noinline) void WriteScalar(ComponentProperties*, PropertyValue*, const ValueType*);

#ifdef ENTITY_WRITER
int WriteProperty(ComponentProperties* self, const Name* name, EntityView* view, unsigned index) {
    ValueType entity = static_cast<JPSGeneralEntity*>(view);
    return WriteByName(self, name, &entity, index);
}
#elif defined(REFERENCE_WRITER)
int WriteProperty(ComponentProperties* self, const Name* name, const ValueType* input, unsigned index) {
    return WriteByName(self, name, input, index);
}
#else
int WriteProperty(ComponentProperties* self, const Name* name, ValueType input, unsigned index) {
    return WriteByName(self, name, &input, index);
}
#endif

int WriteByName(ComponentProperties* self, const Name* name, const ValueType* input, unsigned index) {
    PropertyValue* value = GetWritableValue(self, name);
    if (!value)
        return 0;
    if (value->IsArray()) {
        if (index >= value->Size())
            value->Resize(index + 1);
        WriteArray(self, value, input, index);
        return 1;
    }
    if (!index) {
        WriteScalar(self, value, input);
        return 1;
    }
    return 0;
}

void WriteArray(ComponentProperties* self, PropertyValue* value, const ValueType* input, unsigned index) {
    value->SetElement(self, input, index);
}

void WriteScalar(ComponentProperties* self, PropertyValue* value, const ValueType* input) {
    value->SetValue(self, input);
}
}
#elif defined(ARRAY_ACCESSOR)
extern "C" PropertyArray<ValueType>* GetItems(PropertyValue* value) {
    return &static_cast<ArrayValue<ValueType>*>(value)->items;
}
#else

template<class T> inline void CopyValue(T* out, const T& value) {
    *out = value;
}

inline void CopyValue(Name* out, const Name& value) {
    CopyInternedName(out, value);
}

extern "C" {
int ReadInherited(JPSComponentTemplate*, const Name*, ValueType*, int);
PropertyArray<ValueType>* GetItems(PropertyValue*);

__declspec(noinline) int ReadByName(ComponentProperties*, const Name*, ValueType*, unsigned);
__declspec(noinline) int ReadByDescriptor(ComponentProperties*, PropertyDescriptor*, ValueType*, unsigned);
__declspec(noinline) unsigned char ReadArray(ComponentProperties*, PropertyValue*, ValueType*, unsigned);
__declspec(noinline) unsigned char ReadScalar(ComponentProperties*, PropertyValue*, ValueType*);

#ifndef SCALAR_ONLY
#ifdef DRAFT_EntityReader
void WriteEntity(ComponentProperties*, const Name*, ValueType*, unsigned);
int ReadProperty(ComponentProperties* self, const Name* name, EntityView** out, unsigned index) {
    ValueType entity;
    if ((unsigned char)ReadByName(self, name, &entity, index)) {
        *out = static_cast<EntityView*>(entity);
        if (*out && !HandleFor(*out).id) {
            entity = 0;
            *out = 0;
            WriteEntity(self, name, &entity, index);
        }
        return 1;
    }
    return 0;
}
#elif !defined(RANGE_ReadEntityProperty)
int ReadProperty(ComponentProperties* self, const Name* name, ValueType* out, unsigned index) {
    return ReadByName(self, name, out, index);
}
#endif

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
