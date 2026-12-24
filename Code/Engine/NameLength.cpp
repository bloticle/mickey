// Length of an interned engine string. Strings inside the string heap keep a
// header of eight bytes before the text: reference count, then a word whose
// low half is the length. Addresses below the heap are plain literals.
struct StringHeap {
    char unknown[0x18];
    const char* start;
};
struct StringHeaps {
    StringHeap* first;
    int unknown;
    StringHeap* second;
};
struct StringHeader {
    unsigned references;
    unsigned lengthAndHash;
};

extern "C" {
extern const char* const emptyName;
extern unsigned char activeHeap;
extern StringHeaps stringHeaps;
unsigned strlen(const char* text);
}

struct EngineString {
    const char* text;

    static bool IsLiteral(const char* text)
    {
        if (activeHeap == 1)
            return text < stringHeaps.second->start;
        return text < stringHeaps.first->start;
    }
    static const StringHeader* GetHeader(const char* text)
    {
        if (IsLiteral(text))
            return (const StringHeader*)text;
        return (const StringHeader*)(text - sizeof(StringHeader));
    }
};

#ifdef LENGTH_OF_OBJECT
extern "C" unsigned GetLength(const EngineString* string)
{
    if (string->text == emptyName)
        return 0;
    if (EngineString::IsLiteral(string->text))
        return strlen(string->text);
    const char* owned = *(char* const*)string;
    return (unsigned short)EngineString::GetHeader(owned)->lengthAndHash;
}
#else
extern "C" unsigned GetLength(const EngineString* string)
{
    const char* text = string->text;
    if (text == emptyName)
        return 0;
    if (EngineString::IsLiteral(text))
        return strlen(text);
    return (unsigned short)EngineString::GetHeader(text)->lengthAndHash;
}
#endif
