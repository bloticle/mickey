// MouseTrap/Gamebryo GetViewerStrings single-field pattern (REL, 180 B).
struct NiString {
    char* str;
};

extern "C" {
void FormatInt(NiString* out, int val);
void ConcatPrefix(NiString* out, const char* prefix, const NiString* rhs);
void ConcatSuffix(NiString* out, const NiString* lhs, const char* suffix);
const char* CopyCString(const NiString* s);
void AddString(void* arr, const char* s);
void DestroyString(NiString* s, int mode);
void BaseGetViewerStrings(void* self, void* arr);
extern const char strPool[];
}

struct ViewerHost {
    char pad[FIELD_OFF];
    int field;
};

extern "C" void Entry(ViewerHost* self, void* arr) {
    NiString s0, s1, s2;
    FormatInt(&s0, self->field);
    ConcatPrefix(&s1, strPool + PREFIX_OFF, &s0);
    ConcatSuffix(&s2, &s1, strPool + SUFFIX_OFF);
    AddString(arr, CopyCString(&s2));
    DestroyString(&s2, -1);
    DestroyString(&s1, -1);
    DestroyString(&s0, -1);
    BaseGetViewerStrings(self, arr);
}
