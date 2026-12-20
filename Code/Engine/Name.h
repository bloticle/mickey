#pragma once

struct Name {
    const char* text;
    const char* GetText() const { return text; }
};

// A nontrivial copy constructor selects the Wii caller-owned return slot.
struct ReturnedName : Name {
    explicit ReturnedName(const char* retained) { text = retained; }
    ReturnedName(const ReturnedName&);
};

extern "C" {
extern const char* const emptyName;
const char* Intern(const char*);
void RetainName(Name*);
void ReleaseName(Name*);
Name* AssignName(Name*, const char*);
int CompareNames(const char*, const char*);
}

inline void CopyInternedName(Name* out, const Name& value) {
    const char* text = value.text;
    if (out->text != text) {
        Name copy = {text};
        RetainName(&copy);
        ReleaseName(out);
        *out = copy;
    }
}
