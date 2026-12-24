// Copy an interned name. Text below the active pool's limit is a permanent
// literal; any other text has a reference count stored eight bytes before it.
#include "ReferenceCount.h"

struct StringPool {
    char unknown[0x18];
    const char* limit;
};

extern "C" {
extern const char* const emptyText;
extern unsigned char activePool;
extern StringPool* stringPools[];
}

inline bool IsPermanent(const char* text)
{
    if (activePool == 1)
        return text < stringPools[2]->limit;
    return text < stringPools[0]->limit;
}

inline unsigned* Counter(const char* text) { return (unsigned*)(IsPermanent(text) ? text : text - 8); }

extern "C" const char** CopyName(const char** self, const char* const* other)
{
    const char* text = *other;
    if (text != emptyText && !IsPermanent(text))
        IncrementReference(*Counter(text));
    *self = *other;
    return self;
}
