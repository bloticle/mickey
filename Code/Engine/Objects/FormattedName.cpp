// Return an object's interned identifier, building it on first use from the base
// text and an index with the format "%s[%d]".
struct Name {
    const char* text;
};

extern "C" {
extern const char* const emptyName;
extern const char formatText[];
unsigned strlen(const char* text);
int FormatText(char* buffer, unsigned size, const char* format, ...);
char* AllocateText(unsigned size, unsigned* flags);
void FreeText(char* text);
const char* InternName(const char* text);
void ReleaseName(Name* name);
}

struct CachedName : Name {
    void Set(const char* value) {
        if (text != value) {
            Name old;
            old.text = text;
            text = InternName(value);
            ReleaseName(&old);
        }
    }
};
struct IndexedObject {
    char unknown00[56];
    const char* baseText;
    unsigned unknown3C;
    int index;
    CachedName identifier;
};

extern "C" const char* GetIdentifier(IndexedObject* object)
{
    if (object->identifier.text != emptyName)
        return object->identifier.text;
    object->identifier.Set(0);
    const char* base = object->baseText;
    if (base) {
        unsigned size = strlen(base) + 15;
        unsigned flags = 0;
        char* buffer = AllocateText(size, &flags);
        FormatText(buffer, size, formatText, base, object->index);
        object->identifier.Set(buffer);
        FreeText(buffer);
    }
    return object->identifier.text;
}
