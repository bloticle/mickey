// Destructors and release helpers that tear down members in reverse order.
// The classes are unknown; offsets and call order come from retail.
extern "C" {
void NiDeleteObject(void* object, unsigned size);
void DestroyBase(void* object, int release);

struct Disposable {
    virtual ~Disposable();
    virtual void DeleteThis();
};

#ifdef DELETE_NINE_MEMBERS
struct Members {
    char base[0x2C];
    int at2C[2];
    int at34[2];
    int at3C[2];
    int at44[2];
    int at4C[3];
    int at58;
    int at5C[2];
    int at64[2];
};
void DestroyMember2C(void* member, int release);
void DestroyMember34(void* member, int release);
void DestroyMember3C(void* member, int release);
void DestroyMember44(void* member, int release);
void DestroyMember4C(void* member, int release);
void DestroyMember58(void* member, int release);
void DestroyMember5C(void* member, int release);
void DestroyMember64(void* member, int release);

inline void DestroyObject(Members* object)
{
    if (object) {
        DestroyMember64(object->at64, -1);
        DestroyMember5C(object->at5C, -1);
        DestroyMember58(&object->at58, -1);
        DestroyMember4C(object->at4C, -1);
        DestroyMember44(object->at44, -1);
        DestroyMember3C(object->at3C, -1);
        DestroyMember34(object->at34, -1);
        DestroyMember2C(object->at2C, 0);
        DestroyBase(object, 0);
    }
}

Members* DeleteObject(Members* object, int release)
{
    if (object) {
        DestroyObject(object);
        if (release > 0)
            NiDeleteObject(object, sizeof(Members));
    }
    return object;
}
#endif

#ifdef DELETE_INTERFACE_OWNER
struct InterfaceOwner {
    Disposable* target;
};

InterfaceOwner* DeleteOwner(InterfaceOwner* owner, int release)
{
    if (owner) {
        if (owner->target)
            owner->target->DeleteThis();
        if (release > 0)
            NiDeleteObject(owner, sizeof(InterfaceOwner));
    }
    return owner;
}
#endif

#ifdef DELETE_DERIVED
inline void DestroyObject(void* object)
{
    if (object)
        DestroyBase(object, 0);
}

void* DeleteObject(void* object, int release)
{
    if (object) {
        DestroyObject(object);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef FREE_TABLES
struct TableOwner {
    char unknown00[0x38];
    void* buffer;
    char unknown3C[0xC];
    int tables;
};
void FreeTables(int* tables);
void FreeBuffer(void* buffer);
void FinishRelease(TableOwner* owner);

void ReleaseTables(TableOwner* owner)
{
    FreeTables(&owner->tables);
    if (owner->buffer)
        FreeBuffer(owner->buffer);
    FinishRelease(owner);
}
#endif

#ifdef RELEASE_THREE_HANDLES
struct HandleManager {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void ReleaseHandle(unsigned short handle, void* context);
};
struct HandleOwner {
    virtual ~HandleOwner();
    int unknown04;
    HandleManager* manager;
    unsigned short handles[3];
};

void DeleteHandleOwner(HandleOwner* owner, void* context)
{
    for (int i = 0; i < 3; i++) {
        if (owner->handles[i] != 0xFFFF)
            owner->manager->ReleaseHandle(owner->handles[i], context);
    }
    delete owner;
}
#endif
}
