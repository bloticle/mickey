// Collect a numbered series of names from a property set: read the element count, then one name per index.
// The property reader and both record layouts are only known from the fields used here.
#include "Name.h"
#include "ReferenceCount.h"

struct Property {
    virtual void Destructor();
    virtual void DeleteThis();

    unsigned int references;
    int unknown08;
    const char* text;
    int unknown10[2];
    int count;
};

struct NameArray {
    int unknown;
    unsigned short count;
};

// Temporaries are closed by hand: with destructors the code is the same, but the compiler also emits each destructor
// as a separate function. The reader's hidden return slot is written as its first argument for the same reason.
// Retail reloads the pointer around the counter update, hence volatile.
struct PropertyPointer {
    Property* volatile object;
};

static inline unsigned int DropReference(PropertyPointer& pointer)
{
    bool enabled = OSDisableInterrupts() != 0;
    unsigned int remaining = --pointer.object->references;
    OSRestoreInterrupts(enabled);
    return remaining;
}

extern "C" {
void FormatText(char* buffer, unsigned int size, const char* format, ...);
int FixedString_Length(const Name* name);
extern const char strings[];
void ReadProperty(PropertyPointer* result, void* source, void* set, const Name* name, const char* type);
void SetName(NameArray* array, unsigned int index, const Name* name);

void CollectNames(NameArray* names, void* set, void** source, Name* countName, const char* format)
{
    Name name;
    RetainName(countName);
    Name countKey = {countName->text};
    PropertyPointer countProperty;
    ReadProperty(&countProperty, *source, set, &countKey, strings + 0x4C7);
    Property* counted = countProperty.object;
    int count = counted->count;
    if (counted && DropReference(countProperty) == 0)
        countProperty.object->DeleteThis();
    ReleaseName(&countKey);
    for (int i = 0; i < count; i++) {
        char buffer[64];
        FormatText(buffer, sizeof(buffer), format, i);
        Name key = {Intern(buffer)};
        PropertyPointer property;
        ReadProperty(&property, *source, set, &key, strings + 0x52A);
        name.text = Intern(property.object->text);
        if (property.object && DropReference(property) == 0)
            property.object->DeleteThis();
        ReleaseName(&key);
        if (FixedString_Length(&name))
            SetName(names, names->count, &name);
        ReleaseName(&name);
    }
}
}
