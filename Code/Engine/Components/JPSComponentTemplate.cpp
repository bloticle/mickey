#include "Components/ComponentProperties.h"
#include "Components/JPSComponentTemplate.h"

#if defined(DRAFT_TransferEntry)

struct PropertySink : Unresolved<8, 0xC> {
    virtual int IsArray() = 0;
};
struct ArraySink : Unresolved<0x10, 0x14, PropertySink> {
    virtual void SetCount(int) = 0;
};
struct ValueSink : Unresolved<0x18, 0x38, ArraySink> {
    virtual void SetValue(void*) = 0;
    virtual void SetElement(void*, int) = 0;
};

extern "C" {
void TransferEntry(JPSPropertyTemplate* entry, ValueSink* sink) {
    int count = entry->count;
    if (count < 1)
        return;
    if (!sink->IsArray()) {
        sink->SetValue(entry->items[0]);
    } else {
        sink->SetCount(count);
        for (int i = 0; i < entry->count; ++i)
            sink->SetElement(entry->items[(unsigned short)i], i);
    }
}
}

#elif defined(RANGE_PropertyLifetime)
#include "NiSystem/NiMemObject.h"

extern "C" {
JPSComponentTemplate* InitDefaults(JPSComponentTemplate* self) {
    self->name.text = emptyName;
    memset(&self->id, 0, sizeof(self->id));
    memset(&self->parentID, 0, sizeof(self->parentID));
    self->entries = 0;
    self->count = 0;
    self->capacity = 0;
    self->parent = 0;
    self->dataOffset = 0;
    return self;
}

void DestroyEntry(JPSPropertyTemplate*, short);
void FreeEntries(void*, JPSPropertyTemplate**);
JPSComponentTemplate* DestroyDefaults(JPSComponentTemplate* self, short destroy) {
    if (self) {
        int count = self->count;
        while (count--)
            DestroyEntry(self->entries[(unsigned short)count], 1);
        ClearArray(&self->entries, &self->count, &self->capacity, FreeEntries);
        if (self)
            ReleaseName(&self->name);
        if (destroy > 0)
            NiDeleteObject(self, sizeof(JPSComponentTemplate));
    }
    return self;
}
}

#else

inline void SetPair(PropertyPair* out, float x, float y) {
    out->x = x;
    out->y = y;
}

inline void SetTriple(PropertyTriple* out, float x, float y, float z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

inline void SetQuad(PropertyQuad* out, float x, float y, float z, float w) {
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

extern "C" {
extern signed char initialized;
extern const void* emptyValue;
extern const float zeroValue;

__declspec(noinline) JPSPropertyTemplate* FindProperty(JPSComponentTemplate* self, const Name* name) {
    int count = self->count;
    for (int i = 0; i < count; ++i) {
        JPSPropertyTemplate* entry = self->entries[(unsigned short)i];
        if (entry->name.text == name->text)
            return entry;
    }
    if (self->parent == 0) {
        return 0;
    } else {
        return FindProperty(self->parent, name);
    }
}

int GetLength(JPSComponentTemplate* self, const Name* name, unsigned* length) {
    JPSPropertyTemplate* entry = FindProperty(self, name);
    if (!entry)
        return 0;
    *length = entry->count;
    if (!*length && !(entry->flags & 1))
        *length = 1;
    return 1;
}

__declspec(noinline) int GetItem(JPSComponentTemplate* self, const Name* name, const void** out, int index, int type) {
    if (!initialized) {
        emptyValue = 0;
        initialized = 1;
    }
    JPSPropertyTemplate* entry = FindProperty(self, name);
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
inline int ReadValue(JPSComponentTemplate* self, const Name* name, T* out, int index) {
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
int DefaultFloat(JPSComponentTemplate* self, const Name* name, float* out, int index) {
    return ReadValue<float, 1>(self, name, out, index);
}

int DefaultBool(JPSComponentTemplate* self, const Name* name, unsigned char* out, int index) {
    return ReadValue<unsigned char, 2>(self, name, out, index);
}

int DefaultInt(JPSComponentTemplate* self, const Name* name, int* out, int index) {
    return ReadValue<int, 3>(self, name, out, index);
}

int DefaultUnsigned(JPSComponentTemplate* self, const Name* name, unsigned* out, int index) {
    return ReadValue<unsigned, 4>(self, name, out, index);
}

int DefaultShort(JPSComponentTemplate* self, const Name* name, short* out, int index) {
    return ReadValue<short, 5>(self, name, out, index);
}

int DefaultUShort(JPSComponentTemplate* self, const Name* name, unsigned short* out, int index) {
    return ReadValue<unsigned short, 6>(self, name, out, index);
}

int DefaultName(JPSComponentTemplate* self, const Name* name, Name* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 7))
        return 0;
    if (!value) {
        Name empty = {emptyName};
        CopyInternedName(out, empty);
        ReleaseName(&empty);
        return 1;
    }
    CopyInternedName(out, *static_cast<const Name*>(value));
    return 1;
}

void MakeRotation(PropertyQuad*, float, float, float, float);

extern PropertyPair zeroPoint2;
int DefaultPoint2(JPSComponentTemplate* self, const Name* name, PropertyPair* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 8))
        return 0;
    if (!value) {
        *out = zeroPoint2;
        return 1;
    }
    const PropertyPair* data = static_cast<const PropertyPair*>(value);
    PropertyPair result;
    SetPair(&result, data->x, data->y);
    *out = result;
    return 1;
}

extern PropertyTriple zeroPoint3;
int DefaultPoint3(JPSComponentTemplate* self, const Name* name, PropertyTriple* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 9))
        return 0;
    if (!value) {
        *out = zeroPoint3;
        return 1;
    }
    const PropertyTriple* data = static_cast<const PropertyTriple*>(value);
    PropertyTriple result;
    SetTriple(&result, data->x, data->y, data->z);
    *out = result;
    return 1;
}

extern PropertyQuad zeroRotation;
int DefaultRotation(JPSComponentTemplate* self, const Name* name, PropertyQuad* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 10))
        return 0;
    if (!value) {
        *out = zeroRotation;
        return 1;
    }
    const PropertyQuad* data = static_cast<const PropertyQuad*>(value);
    PropertyQuad result;
    MakeRotation(&result, data->x, data->y, data->z, data->w);
    *out = result;
    return 1;
}

extern PropertyMatrix defaultMatrix;
extern const float columnScale;
void ScaleVector(const PropertyTriple*, PropertyTriple*, float);

int DefaultMatrix(JPSComponentTemplate* self, const Name* name, PropertyMatrix* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 11))
        return 0;
    if (!value) {
        *out = defaultMatrix;
        return 1;
    }
    const float* data = static_cast<const float*>(value);
    PropertyTriple first, second, third;
    SetTriple(&first, data[0], data[1], data[2]);
    SetTriple(&second, data[3], data[4], data[5]);
    SetTriple(&third, data[6], data[7], data[8]);
    // The Wii build assigns a default-constructed matrix before filling all nine entries.
    *out = PropertyMatrix();
    PropertyTriple scaled;
    ScaleVector(&first, &scaled, columnScale);
    out->SetColumn(0, scaled);
    out->SetColumn(1, second);
    out->SetColumn(2, third);
    return 1;
}

extern PropertyTriple zeroColor;
int DefaultColor(JPSComponentTemplate* self, const Name* name, PropertyTriple* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 12))
        return 0;
    if (!value) {
        *out = zeroColor;
        return 1;
    }
    const PropertyTriple* data = static_cast<const PropertyTriple*>(value);
    PropertyTriple result;
    SetTriple(&result, data->x, data->y, data->z);
    *out = result;
    return 1;
}

extern PropertyQuad zeroColorA;
int DefaultColorA(JPSComponentTemplate* self, const Name* name, PropertyQuad* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 13))
        return 0;
    if (!value) {
        *out = zeroColorA;
        return 1;
    }
    const PropertyQuad* data = static_cast<const PropertyQuad*>(value);
    PropertyQuad result;
    SetQuad(&result, data->x, data->y, data->z, data->w);
    *out = result;
    return 1;
}

int DefaultObject(JPSComponentTemplate* self, const Name* name, unsigned* out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 14))
        return 0;
    *out = 0;
    return 1;
}

int DefaultEntity(JPSComponentTemplate* self, const Name* name, JPSGeneralEntity** out, int index) {
    const void* value = 0;
    if (!GetItem(self, name, &value, index, 15))
        return 0;
    if (!value) {
        *out = 0;
        return 1;
    }
    const unsigned* id = static_cast<const unsigned*>(value);
    if (IsNullID(id)) {
        *out = 0;
        return 1;
    }
    *out = FindEntity(registry, id);
    return 1;
}

void FixupEntityPointers(JPSComponentTemplate* self) {
    int count = self->count;
    for (int i = 0; i < count; ++i) {
        JPSPropertyTemplate* entry = self->entries[(unsigned short)i];
        if ((int)entry->type == 15)
            UpdateEntityPointer(entry);
    }
}
}

#endif
