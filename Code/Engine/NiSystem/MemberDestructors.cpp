// Deleting destructors of small classes with one or more owned members.
// The classes are unknown; members are described by the call that ends them.
extern "C" {
void NiDeleteObject(void* object, unsigned bytes);
void FreeObject(void* object);
void DestroyMember(void* member, int release);
void DestroyBase(void* object, int release);
void ReleaseMember(void* member);
}

#ifdef OWNED_NAME_AT
// One interned name at a fixed offset.
struct Object {
    char data[OWNED_NAME_AT];
    const char* name;
};

inline void DestroyName(const char** name)
{
    if (name)
        ReleaseMember(name);
}

extern "C" Object* DestroyObject(Object* object, int release)
{
    if (object) {
        DestroyName(&object->name);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif

#ifdef OWNED_POINTER
struct Object {
    void* owned;
};

inline void DestroyOwned(Object* object)
{
    if (object->owned)
        ReleaseMember(object->owned);
}

extern "C" Object* DestroyObject(Object* object, int release)
{
    if (object) {
        DestroyOwned(object);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif

#ifdef ELEVEN_MEMBERS
// Eleven four-byte members follow a base of 0xAC bytes.
struct Object {
    char base[0xAC];
    void* members[11];
};

inline void DestroyMembers(Object* object)
{
    if (object) {
        DestroyMember(&object->members[10], -1);
        DestroyMember(&object->members[9], -1);
        DestroyMember(&object->members[8], -1);
        DestroyMember(&object->members[7], -1);
        DestroyMember(&object->members[6], -1);
        DestroyMember(&object->members[5], -1);
        DestroyMember(&object->members[4], -1);
        DestroyMember(&object->members[3], -1);
        DestroyMember(&object->members[2], -1);
        DestroyMember(&object->members[1], -1);
        DestroyMember(&object->members[0], -1);
        DestroyBase(object, 0);
    }
}

extern "C" Object* DestroyObject(Object* object, int release)
{
    if (object) {
        DestroyMembers(object);
        if (release > 0)
            NiDeleteObject(object, sizeof(Object));
    }
    return object;
}
#endif

#ifdef MEMBER_AND_BASE_AT
// One member at a fixed offset, then the base class.
struct Object {
    char base[MEMBER_AND_BASE_AT];
    int member;
};

extern "C" Object* DestroyObject(Object* object, int release)
{
    if (object) {
        DestroyMember(&object->member, -1);
        DestroyBase(object, 0);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif
