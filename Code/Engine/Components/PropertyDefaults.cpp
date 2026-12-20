#include "Name.h"

struct Entry {
    Name name;
    unsigned char unknown04, flags;
    char unknown06[2];
    const void** items;
    unsigned short count;
};
struct PropertyDefaults {
    char unknown00[12];
    Entry** entries;
    unsigned short count;
    char unknown12[2];
    PropertyDefaults* parent;
};

extern "C" {
extern signed char initialized;
extern const void* emptyValue;
extern const float zeroValue;

__declspec(noinline) Entry* FindEntry(PropertyDefaults* self, const Name* name) {
    int count = self->count;
    for (int i = 0; i < count; ++i) {
        Entry* entry = self->entries[(unsigned short)i];
        if (entry->name.text == name->text)
            return entry;
    }
    if (self->parent == 0) {
        return 0;
    } else {
        return FindEntry(self->parent, name);
    }
}

int GetLength(PropertyDefaults* self, const Name* name, unsigned* length) {
    Entry* entry = FindEntry(self, name);
    if (!entry)
        return 0;
    *length = entry->count;
    if (!*length && !(entry->flags & 1))
        *length = 1;
    return 1;
}

__declspec(noinline) int GetItem(PropertyDefaults* self, const Name* name, const void** out, int index, int type) {
    if (!initialized) {
        emptyValue = 0;
        initialized = 1;
    }
    Entry* entry = FindEntry(self, name);
    if (!entry)
        return 0;
    // An empty array has no elements. An unset scalar still has index zero.
    if (!entry->count) {
        if (entry->flags & 1)
            return 0;
        if (index > 0)
            return 0;
        *out = emptyValue;
        return 1;
    }
    if (index >= entry->count)
        return 0;
    *out = entry->items[(unsigned short)index];
    return 1;
}
}

template <class T> inline void ClearValue(T* out) { *out = 0; }
inline void ClearValue(float* out) { *out = zeroValue; }

template <class T, int Type>
inline int ReadValue(PropertyDefaults* self, const Name* name, T* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, Type))
        return 0;
    if (!value) {
        ClearValue(out);
        return 1;
    }
    *out = *static_cast<const T*>(value);
    return 1;
}

extern "C" {
int DefaultFloat(PropertyDefaults* self, const Name* name, float* out, int index) {
    return ReadValue<float, 1>(self, name, out, index);
}

int DefaultBool(PropertyDefaults* self, const Name* name, unsigned char* out, int index) {
    return ReadValue<unsigned char, 2>(self, name, out, index);
}

int DefaultInt(PropertyDefaults* self, const Name* name, int* out, int index) {
    return ReadValue<int, 3>(self, name, out, index);
}

int DefaultUnsigned(PropertyDefaults* self, const Name* name, unsigned* out, int index) {
    return ReadValue<unsigned, 4>(self, name, out, index);
}

int DefaultShort(PropertyDefaults* self, const Name* name, short* out, int index) {
    return ReadValue<short, 5>(self, name, out, index);
}

int DefaultUShort(PropertyDefaults* self, const Name* name, unsigned short* out, int index) {
    return ReadValue<unsigned short, 6>(self, name, out, index);
}
}
