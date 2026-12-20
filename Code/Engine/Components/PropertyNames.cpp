#include "Components/PropertyDescriptor.h"

#ifdef CLEAR_PROPERTIES
// The registry holds an array of descriptor pointers and two interned names.
// Their relative positions vary between component registrations.
extern "C" {
extern char registry[];

inline void ClearName(Name& name) {
    if (name.text) {
        Name old = name;
        name.text = Intern(0);
        ReleaseName(&old);
    }
}

inline void ClearDescriptor(PropertyDescriptor* descriptor) {
    AssignName(&descriptor->fields[0], 0);
    AssignName(&descriptor->fields[1], 0);
    AssignName(&descriptor->fields[2], 0);
    AssignName(&descriptor->fields[3], 0);
    if (descriptor)
        descriptor->Destroy(1);
}

void ClearProperties() {
    char* base = registry;
    PropertyDescriptor* descriptor;
    PropertyDescriptor** entry = reinterpret_cast<PropertyDescriptor**>(base + PROPERTY_OFFSET);
    for (int i = 0; i < PROPERTY_COUNT; ++i, ++entry) {
        descriptor = *entry;
        ClearDescriptor(descriptor);
    }
    ClearName(*reinterpret_cast<Name*>(base + FIRST_NAME));
    ClearName(*reinterpret_cast<Name*>(base + SECOND_NAME));
}
}

#else
// Recovered property-name enumeration shared by several component types.
// Property identity and vector ownership remain provisional.
struct PropertyNames {
    void** data;
    unsigned capacity;
    unsigned size;
};

extern "C" {
extern PropertyDescriptor* descriptors[PROPERTY_COUNT];
void ReserveNames(PropertyNames*, unsigned);
void StoreName(void**, void*);

void AppendPropertyNames(void*, PropertyNames* output) {
    Name* name;
    PropertyDescriptor** entry = descriptors;
    for (unsigned i = 0; i < PROPERTY_COUNT; ++i, ++entry) {
        name = &(*entry)->fields[0];
        if (output->size == output->capacity)
            ReserveNames(output, output->capacity ? output->capacity * 2 : 1);
        StoreName(&output->data[output->size++], name);
    }
}
}
#endif
