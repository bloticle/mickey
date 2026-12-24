// Destroy an object that owns three string-like members, then free it when asked.
// The object is 16 bytes long and starts with a field the destructor leaves alone.
struct StringValue {
    void* data;
};

struct Owner {
    int field00;
    StringValue first;
    StringValue second;
    StringValue third;
};

extern "C" {
void DestroyString(StringValue* value, int release);
void NiDeleteObject(void* object, unsigned size);
}

inline void DestroyMembers(Owner* owner)
{
    if (owner) {
        DestroyString(&owner->third, -1);
        DestroyString(&owner->second, -1);
        DestroyString(&owner->first, -1);
    }
}

extern "C" Owner* DestroyOwner(Owner* owner, int release)
{
    if (owner) {
        DestroyMembers(owner);
        if (release > 0)
            NiDeleteObject(owner, sizeof(Owner));
    }
    return owner;
}
