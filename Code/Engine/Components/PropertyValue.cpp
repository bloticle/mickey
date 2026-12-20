#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

struct JPSPropertyTemplate;

extern "C" {
void InsertValue(PropertyValue***, unsigned, PropertyValue* const&);
PropertyValue* InheritValue(ComponentProperties*, PropertyDescriptor*);

inline PropertyValue* WritableInstance(ComponentProperties* self, PropertyDescriptor* descriptor) {
    PropertyValue* value = FindValue(self, descriptor, 0);
    if (!value)
        value = InheritValue(self, descriptor);
    if (!value) {
        value = descriptor->CreateValue();
        InsertValue(&self->values, self->count, value);
    }
    return value;
}

#ifdef RANGE_InheritValue
JPSPropertyTemplate* FindProperty(JPSComponentTemplate*, const Name*);
void TransferEntry(const JPSPropertyTemplate*, PropertyValue*);

PropertyValue* InheritValue(ComponentProperties* self, PropertyDescriptor* descriptor) {
    JPSPropertyTemplate* entry = FindProperty(self->defaults, &descriptor->fields[0]);
    if (!entry)
        return 0;
    PropertyValue* value = descriptor->CreateValue();
    TransferEntry(entry, value);
    InsertValue(&self->values, self->count, value);
    return value;
}
#elif defined(RANGE_ApplyDefaults)
extern Name entityType;
JPSPropertyTemplate* FindProperty(JPSComponentTemplate*, const Name*);
void TransferEntry(const JPSPropertyTemplate*, PropertyValue*);
void TransferEntity(const JPSPropertyTemplate*, PropertyValue*, EntityView*);

__declspec(noinline) PropertyValue* InheritEntity(ComponentProperties* self, PropertyDescriptor* descriptor) {
    JPSPropertyTemplate* entry = FindProperty(self->defaults, &descriptor->fields[0]);
    if (!entry)
        return 0;
    PropertyValue* value = descriptor->CreateValue();
    TransferEntity(entry, value, self->owner);
    InsertValue(&self->values, self->count, value);
    return value;
}

__declspec(noinline) void ApplyAccessor(ComponentProperties* self, PropertyDescriptor* descriptor) {
    JPSPropertyTemplate* entry = FindProperty(self->defaults, &descriptor->fields[0]);
    if (entry) {
        PropertyValue* value = descriptor->Access(self);
        if (descriptor->PrimitiveType()->text == entityType.text)
            TransferEntity(entry, value, self->owner);
        else
            TransferEntry(entry, value);
    }
}

int CanResetProperty(ComponentProperties*, const Name*, unsigned char*) { return 0; }

__declspec(noinline) void ApplyDefaults(ComponentProperties* self) {
    unsigned count = self->GetPropertyDescCount();
    for (unsigned i = 0; i < count; ++i) {
        PropertyDescriptor* descriptor = self->GetPropertyDescription(i);
        if (descriptor->HasAccessor())
            ApplyAccessor(self, descriptor);
        else if (descriptor->PrimitiveType()->text == entityType.text)
            InheritEntity(self, descriptor);
    }
}
#elif defined(RANGE_PropertyCounts)
struct AllocationTag {
    unsigned value;
    AllocationTag() : value(0) {}
};
struct PropertyAllocator { PropertyAllocator() {} };
PropertyValue** ResizeStorage(const PropertyAllocator&, PropertyValue**, unsigned, unsigned, const AllocationTag&);
void FreeStorage(const PropertyAllocator&, PropertyValue**);
void ApplyDefaults(ComponentProperties*);

void InitializeProperties(ComponentProperties* self) {
    ApplyDefaults(self);
    if (self->count != self->capacity && self->values) {
        PropertyAllocator allocator;
        if (self->count) {
            self->values = ResizeStorage(PropertyAllocator(), self->values, self->count,
                                         self->count, AllocationTag());
        } else {
            FreeStorage(allocator, self->values);
            self->values = 0;
        }
        self->capacity = self->count;
    }
}

int GetLength(JPSComponentTemplate*, const Name*, unsigned*);

// These three base implementations return success without changing the output.
int IsPropertyUnique(ComponentProperties*, const Name*, unsigned char*) { return 1; }
int IsPropertySerializable(ComponentProperties*, const Name*, unsigned char*) { return 1; }
int IsPropertyInheritable(ComponentProperties*, const Name*, unsigned char*) { return 1; }

int GetElementCount(ComponentProperties* self, const Name* name, unsigned* out) {
    PropertyDescriptor* descriptor = self->FindDescriptor(name);
    if (!descriptor)
        return 0;
    if (!descriptor->IsArray()) {
        *out = 1;
        return 1;
    }
    PropertyValue* value = FindValue(self, descriptor, 0);
    if (!value) {
        if (!GetLength(self->defaults, name, out)) {
            *out = 0;
            return 1;
        }
        return 1;
    }
    *out = value->Size();
    return 1;
}

int SetElementCount(ComponentProperties* self, const Name* name, unsigned count, unsigned char* out) {
    PropertyDescriptor* descriptor = self->FindDescriptor(name);
    if (!descriptor)
        return 0;
    if (!descriptor->IsArray()) {
        *out = 0;
        return 1;
    }
    PropertyValue* value = WritableInstance(self, descriptor);
    value->Resize(count);
    *out = 1;
    return 1;
}

#else
__declspec(noinline) PropertyValue* FindValue(ComponentProperties*, PropertyDescriptor*, int);

PropertyValue* GetWritableValue(ComponentProperties* self, const Name* name) {
    PropertyDescriptor* descriptor = self->FindDescriptor(name);
    if (!descriptor)
        return 0;
    return WritableInstance(self, descriptor);
}

PropertyValue* FindValue(ComponentProperties* self, PropertyDescriptor* descriptor, int) {
    if (descriptor->HasAccessor())
        return descriptor->Access(self);
    unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i) {
        PropertyValue* value = self->values[static_cast<unsigned short>(i)];
        if (value->GetName()->text == descriptor->fields[0].text)
            return value;
    }
    return 0;
}
#endif
}
