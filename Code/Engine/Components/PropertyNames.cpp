#ifdef CLEAR_PROPERTIES
// The registry holds an array of descriptor pointers and two interned names.
// Their relative positions vary between component registrations.
struct Name { const char* text; };
struct Descriptor {
    virtual void Destroy(int mode);
    Name fields[4];
};

extern "C" {
extern char registry[];
Name* Assign(Name*, const char*);
const char* Intern(const char*);
void Release(Name*);

inline void ClearName(Name& name) {
    if (name.text) {
        Name old = name;
        name.text = Intern(0);
        Release(&old);
    }
}

inline void ClearDescriptor(Descriptor* descriptor) {
    Assign(&descriptor->fields[0], 0);
    Assign(&descriptor->fields[1], 0);
    Assign(&descriptor->fields[2], 0);
    Assign(&descriptor->fields[3], 0);
    if (descriptor)
        descriptor->Destroy(1);
}

void ClearProperties() {
    char* base = registry;
    Descriptor* descriptor;
    Descriptor** entry = reinterpret_cast<Descriptor**>(base + PROPERTY_OFFSET);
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
#endif
