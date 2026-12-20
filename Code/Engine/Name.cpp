#include "Name.h"
#include "NiSystem/NiMemObject.h"
#include "ReferenceCount.h"

// Managed strings store the reference count and bucket metadata before the text.
struct NameHeader {
    unsigned refs;
    unsigned metadata;
};
struct Arena {
    char unknown[0x18];
    const char* start;
};
struct NameTable;

extern "C" {
extern Arena* arenas[];
extern unsigned char arenaMode;
extern NameTable* names;
unsigned strlen(const char*);
unsigned HashName(const char*, unsigned);
void RemoveName(NameTable*, Name*, unsigned);

inline bool IsStatic(const char* text) {
    if (arenaMode == 1)
        return text < arenas[2]->start;
    return text < arenas[0]->start;
}

inline NameHeader* Header(const char* text) {
    return IsStatic(text) ? (NameHeader*)text : (NameHeader*)text - 1;
}

inline unsigned Bucket(const char* text) {
    if (IsStatic(text))
        return HashName(text, strlen(text));
    return Header(text)->metadata >> 16;
}

inline const char* ReadText(const Name* name) { return name->text; }

#ifdef RANGE_NameRelease
void ReleaseName(Name* name) {
    const char* sentinel = emptyName;
    if (name->text == sentinel)
        return;
    if (IsStatic(name->text))
        return;
    const char* text = ReadText(name);
    NameHeader* header = Header(text);
    unsigned bucket = Bucket(text);
    unsigned remaining = DecrementReference(header->refs);
    // The table itself holds the last reference.
    if (remaining == 1)
        RemoveName(names, name, bucket);
}
#endif

#ifdef RANGE_NameRetain
void RetainName(Name* name) {
    const char* sentinel = emptyName;
    if (name->text == sentinel)
        return;
    if (IsStatic(name->text))
        return;
    NameHeader* header = Header(ReadText(name));
    IncrementReference(header->refs);
}
#endif

#if defined(RANGE_NameDestroy) || defined(RANGE_NameAssignment)
unsigned DropReference(NameHeader*);
unsigned NameBucket(Name*);
NameHeader* GetHeader(const Name*);
bool IsStaticText(const char*);

inline void ReleaseStorage(Name* name) {
    if (name->text == emptyName || IsStaticText(name->text))
        return;
    NameHeader* header = GetHeader(name);
    unsigned bucket = NameBucket(name);
    if (DropReference(header) == 1)
        RemoveName(names, name, bucket);
}
#endif

#ifdef RANGE_NameDestroy
Name* DestroyName(Name* name, int mode) {
    if (name) {
        ReleaseStorage(name);
        if (mode > 0)
            NiDeleteObject(name, sizeof(Name));
    }
    return name;
}

unsigned DropReference(NameHeader* header) {
    return DecrementReference(header->refs);
}
#endif

#ifdef RANGE_NameStorage
NameHeader* GetHeader(const Name* name) {
    const char* text = ReadText(name);
    if (IsStatic(text))
        return (NameHeader*)text;
    return (NameHeader*)text - 1;
}

bool IsStaticText(const char* text) {
    return IsStatic(text);
}
#endif

#ifdef RANGE_NameAssignment
Name* AssignName(Name* name, const char* text) {
    if (name->text != text) {
        Name previous = *name;
        name->text = Intern(text);
        ReleaseStorage(&previous);
    }
    return name;
}
#endif
}
