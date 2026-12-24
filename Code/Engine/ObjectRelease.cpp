// Small constructors and deleting destructors that only differ in the functions
// and method tables they use. Mode zero destroys a base; positive modes also free.
#include "NiSystem/NiMemObject.h"

extern "C" {
void ReleaseStorage(void* object);
void DestroyBase(void* object);

#ifdef RELEASE_ONLY
void* ReleaseObject(void* object, int mode)
{
    if (object) {
        if (mode > 0)
            ReleaseStorage(object);
    }
    return object;
}
#endif

#ifdef RELEASE_DERIVED
void* ReleaseDerived(void* object, int mode)
{
    if (object) {
        if (object)
            DestroyBase(object);
        if (mode > 0)
            ReleaseStorage(object);
    }
    return object;
}
#endif

#ifdef RELEASE_MEMBER
void DestroyMember(void* object, int mode);

void* ReleaseOwner(void* object, int mode)
{
    if (object) {
        if (object)
            DestroyMember(object, -1);
        if (mode > 0)
            ReleaseStorage(object);
    }
    return object;
}
#endif

#ifdef CONSTRUCT_FLAGGED
extern const char flaggedMethods[];
struct FlaggedObject {
    const void* methods;
    char reserved[52];
    bool flag;
};
void ConstructFlaggedBase(FlaggedObject* object);

FlaggedObject* ConstructFlagged(FlaggedObject* object)
{
    ConstructFlaggedBase(object);
    object->methods = flaggedMethods;
    object->flag = false;
    return object;
}
#endif

#ifdef DELETE_DERIVED
void DestroyTypedBase(void* object, int mode);

void* DeleteDerived(void* object, int mode)
{
    if (object) {
        if (object)
            DestroyTypedBase(object, 0);
        if (mode > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef CONSTRUCT_WITH_VALUE
extern const char baseMethods[];
extern const char derivedMethods[];
struct ValueObject {
    const void* methods;
    char reserved[12];
    unsigned member;
};
struct Value {
    unsigned word;
    Value(unsigned initial) : word(initial) {}
};
void InitMember(unsigned* member, const Value& value);

inline void ConstructBase(ValueObject* object, unsigned value)
{
    object->methods = baseMethods;
    InitMember(&object->member, value);
}

void ConstructWithValue(ValueObject* object, unsigned value)
{
    if (object) {
        ConstructBase(object, value);
        object->methods = derivedMethods;
    }
}
#endif
}
