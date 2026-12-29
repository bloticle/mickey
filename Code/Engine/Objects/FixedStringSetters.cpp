// NiFixedString global and member setter patterns (REL).
extern "C" {
#ifdef VARIANT_GLOBAL
extern const char* targetGlobal;
extern const char namePool[];
const char* InternName(const char* text);
void ReleaseName(const char** handle);

void Entry() {
    const char* next = namePool + NAME_OFF;
    const char* prev = targetGlobal;
    if (prev != next) {
        const char* saved = prev;
        targetGlobal = InternName(next);
        ReleaseName(&saved);
    }
}
#endif

#ifdef VARIANT_MEMBER
struct FixedStringHost {
    char pad[FIELD_OFF];
    const char* value;
};
void RetainName(const char** handle);
void ReleaseName(const char** handle);

void Entry(FixedStringHost* self, const char* const* src) {
    const char* next = *src;
    if (self->value != next) {
        const char* temp = next;
        RetainName(&temp);
        ReleaseName(&self->value);
        self->value = temp;
    }
}
#endif
}
