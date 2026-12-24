// Read the cached length or hash word of an interned name. Text inside the fixed
// table has no header, so its value is computed from the characters instead.
struct Name {
    const char* text;
};
struct NameHeader {
    unsigned references;
    unsigned properties;
};
struct NameTable {
    char unknown00[24];
    const char* end;
};

extern "C" {
extern unsigned char nameTableState;
extern NameTable* nameTables[];
unsigned strlen(const char* text);
unsigned HashText(const char* text, unsigned length);

inline bool IsFixedText(const char* text)
{
    if (nameTableState == 1)
        return text < nameTables[2]->end;
    else
        return text < nameTables[0]->end;
}

inline const NameHeader* GetHeader(const char* text)
{
    return reinterpret_cast<const NameHeader*>(IsFixedText(text) ? text : text - sizeof(NameHeader));
}

inline const char* ReadText(Name* name) { return name->text; }

// The const parameter lets the compiler load the text before the table state.
unsigned GetNameHash(const Name* name)
{
    const char* text = name->text;
    if (IsFixedText(text))
        return HashText(text, strlen(text));
    return GetHeader(ReadText(const_cast<Name*>(name)))->properties >> 16;
}
}
