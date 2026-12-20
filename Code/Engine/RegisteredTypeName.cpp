// The two accessors copy an interned name into caller-owned storage.
// Retail determines the initializer, string literal and storage for each
// specialization. See config/type_names.json for the actual names.
extern "C" {
struct Name { const char* text; };
extern Name registeredName;
extern const char names[];
void Retain(const Name&);
void Release(Name&);
const char* Intern(const char*);

void CopyTypeName(Name* out) {
    Retain(registeredName);
    out->text = registeredName.text;
}

void CopyInstanceName(Name* out) {
    Retain(registeredName);
    out->text = registeredName.text;
}

inline void AssignName(const char* text) {
    const char* current = registeredName.text;
    if (current != text) {
        Name previous = {current};
        registeredName.text = Intern(text);
        Release(previous);
    }
}

void InitializeName() { AssignName(names + NAME_OFFSET); }
void ClearName() { AssignName(0); }
}
