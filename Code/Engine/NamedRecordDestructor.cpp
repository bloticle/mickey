// Deleting destructor of a named record with an optional extension block.
// The record and extension types are unidentified.
struct Extension {
    void* resource;
    int word;
    void* object;
};

struct NamedRecord {
    char* name;
    int word;
    int count;
    Extension* extension;
    int tail[2];
};

extern "C" {
void ReleaseResource(void* resource);
void DestroyObject(void* object, int deleting);
void NiDeleteObject(void*, unsigned bytes);
void FreeMemory(void*);
}

inline void DestroyName(NamedRecord* self)
{
    if (self)
        FreeMemory(self->name);
}

inline void DestroyBase(NamedRecord* self)
{
    if (self)
        DestroyName(self);
}

extern "C" NamedRecord* DestroyRecord(NamedRecord* self, short deleting)
{
    if (self) {
        self->count = 0;
        Extension* extension = self->extension;
        if (extension) {
            ReleaseResource(extension->resource);
            DestroyObject(extension->object, 1);
            NiDeleteObject(extension, sizeof(Extension));
        }
        DestroyBase(self);
        if (deleting > 0)
            NiDeleteObject(self, sizeof(NamedRecord));
    }
    return self;
}
