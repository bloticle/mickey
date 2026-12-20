// Recovered property-name enumeration shared by several component types.
// Property identity and vector ownership remain provisional.
struct PropertyDescriptor {
    unsigned unknown;
    char name[1];
};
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
    void* name;
    PropertyDescriptor** entry = descriptors;
    for (unsigned i = 0; i < PROPERTY_COUNT; ++i, ++entry) {
        name = (*entry)->name;
        if (output->size == output->capacity)
            ReserveNames(output, output->capacity ? output->capacity * 2 : 1);
        StoreName(&output->data[output->size++], name);
    }
}
}
