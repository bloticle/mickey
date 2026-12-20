#include "Components/ComponentProperties.h"

struct JPSPropertyTemplate;

extern "C" {
void InsertValue(PropertyValue***, unsigned, PropertyValue* const&);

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
#else
PropertyValue* InheritValue(ComponentProperties*, PropertyDescriptor*);
__declspec(noinline) PropertyValue* FindValue(ComponentProperties*, PropertyDescriptor*, int);

PropertyValue* GetWritableValue(ComponentProperties* self, const Name* name) {
    PropertyDescriptor* descriptor = self->FindDescriptor(name);
    if (!descriptor)
        return 0;
    PropertyValue* value = FindValue(self, descriptor, 0);
    if (!value)
        value = InheritValue(self, descriptor);
    if (!value) {
        value = descriptor->CreateValue();
        InsertValue(&self->values, self->count, value);
    }
    return value;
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
