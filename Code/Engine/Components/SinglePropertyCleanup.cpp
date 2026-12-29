// MouseTrap single property descriptor shutdown cleanup (REL).
struct Descriptor {
    virtual void Destroy(int mode) = 0; // +0x08
    const char* name0;
    const char* name1;
    const char* name2;
    const char* name3;
};

extern "C" {
extern char bssBase[];
void ClearName(const char** field, const char* value);
const char* InternName(const char* text);
void ReleaseName(const char** handle);

void Entry() {
    char* base = bssBase;
    Descriptor* desc = *reinterpret_cast<Descriptor**>(base + DESC_OFF);
    ClearName(&desc->name0, 0);
    ClearName(&desc->name1, 0);
    ClearName(&desc->name2, 0);
    ClearName(&desc->name3, 0);
    if (desc) {
        desc->Destroy(1);
    }
    const char** slot1 = reinterpret_cast<const char**>(base + NAME1_OFF);
    if (*slot1 != 0) {
        const char* saved = *slot1;
        *slot1 = InternName(0);
        ReleaseName(&saved);
    }
    const char** slot2 = reinterpret_cast<const char**>(base + NAME2_OFF);
    if (*slot2 != 0) {
        const char* saved = *slot2;
        *slot2 = InternName(0);
        ReleaseName(&saved);
    }
}
}
