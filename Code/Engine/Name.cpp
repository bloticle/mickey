#include "Name.h"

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
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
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
    bool enabled = OSDisableInterrupts() != 0;
    unsigned remaining = --header->refs;
    OSRestoreInterrupts(enabled);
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
    bool enabled = OSDisableInterrupts() != 0;
    ++header->refs;
    OSRestoreInterrupts(enabled);
}
#endif
}
