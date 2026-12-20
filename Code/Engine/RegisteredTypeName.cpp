#include "Name.h"

// The two accessors copy an interned name into caller-owned storage.
// Retail determines the initializer, string literal and storage for each
// specialization. See config/type_names.json for the actual names.
extern "C" {
extern Name registeredName;
extern const char names[];

void CopyTypeName(Name* out) {
    RetainName(&registeredName);
    out->text = registeredName.text;
}

void CopyInstanceName(Name* out) {
    RetainName(&registeredName);
    out->text = registeredName.text;
}

inline void AssignRegisteredName(const char* text) {
    const char* current = registeredName.text;
    if (current != text) {
        Name previous = {current};
        registeredName.text = Intern(text);
        ReleaseName(&previous);
    }
}

void InitializeName() { AssignRegisteredName(names + NAME_OFFSET); }
void ClearName() { AssignRegisteredName(0); }
}
