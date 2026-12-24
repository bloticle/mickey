// Deleting destructors: tear down the bases or members, then free the object when release is positive.
// One body per shape and one unit per class. The classes are unknown, so names describe behaviour only.
extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
void NiDeleteObject(void* object, unsigned size);
void DestroyBase(void* object, int release);
void DestroyMember(void* member, int release);
void FreeObject(void* object);

#ifdef DESTROY_DERIVED
void* Destroy(void* object, int release)
{
    if (object != 0) {
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef DESTROY_EMPTY
void* Destroy(void* object, int release)
{
    if (object != 0) {
        if (release > 0)
            NiDeleteObject(object, 1);
    }
    return object;
}
#endif

#ifdef DESTROY_NESTED_BASE
// Two empty base levels separate the class from the base that does the work.
inline void DestroyInnerBase(void* object)
{
    if (object != 0)
        DestroyBase(object, 0);
}
inline void DestroyOuterBase(void* object)
{
    if (object != 0)
        DestroyInnerBase(object);
}

void* Destroy(void* object, int release)
{
    if (object != 0) {
        DestroyOuterBase(object);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef DESTROY_MEMBER_AND_BASE
void* Destroy(char* object, int release)
{
    if (object != 0) {
        DestroyMember(object + MEMBER_OFFSET, 0);
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef DESTROY_IN_PLACE
void* Destroy(void* object)
{
    if (object != 0)
        DestroyBase(object, 0);
    return object;
}
#endif

#ifdef DESTROY_RELEASED_BASE
void ReleaseBase(void* object);

inline void ReleaseInline(void* object)
{
    if (object != 0)
        ReleaseBase(object);
}

void* Destroy(void* object, int release)
{
    if (object != 0) {
        ReleaseInline(object);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef DESTROY_OFFSET_MEMBER
struct Holder {
    int field00;
    char member[4];
};

inline void DestroyInnerMember(void* member)
{
    if (member != 0)
        DestroyBase(member, 0);
}
inline void DestroyMiddleMember(void* member)
{
    if (member != 0)
        DestroyInnerMember(member);
}
inline void DestroyOuterMember(void* member)
{
    if (member != 0)
        DestroyMiddleMember(member);
}

Holder* Destroy(Holder* object, int release)
{
    if (object != 0) {
        DestroyOuterMember(object->member);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif

#ifdef DESTROY_TABLE_HOLDER
struct TableEntry {
    void* table;
    int field04;
    char value[8];
};
void ReleaseTable(void* table);

inline void ReleaseEntryTable(TableEntry* entry)
{
    if (entry != 0)
        ReleaseTable(entry->table);
}

TableEntry* Destroy(TableEntry* entry, int release)
{
    if (entry != 0) {
        DestroyMember(entry->value, -1);
        ReleaseEntryTable(entry);
        if (release > 0)
            FreeObject(entry);
    }
    return entry;
}
#endif

#ifdef DESTROY_POOLED
struct Heap {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Free(void* storage, int size);
};
struct MemoryRouter {
    int unknown0[4];
    Heap* heap;
};
MemoryRouter* GetMemoryRouter();
void ReleaseStorage(void* object, Heap* heap);

inline void DestroyContents(void* object)
{
    if (object != 0) {
        ReleaseStorage(object, GetMemoryRouter()->heap);
        DestroyBase(object, 0);
    }
}
inline void FreePooled(void* object)
{
    if (object != 0)
        GetMemoryRouter()->heap->Free(object, OBJECT_SIZE);
}

void* Destroy(void* object, int release)
{
    if (object != 0) {
        DestroyContents(object);
        if (release > 0)
            FreePooled(object);
    }
    return object;
}
#endif

#if defined(DESTROY_COUNTED) || defined(DESTROY_COUNTED_NESTED)
// Base of every counted class. It keeps a global count of live objects.
struct CountedBase {
    const void* dispatch;
    unsigned references;
};
extern const void* const CountedDispatch[];
extern unsigned liveObjects;

inline void DecrementCount(unsigned& count)
{
    bool enabled = OSDisableInterrupts() != 0;
    --count;
    OSRestoreInterrupts(enabled);
}
#endif

#ifdef DESTROY_COUNTED
CountedBase* Destroy(CountedBase* object, int release)
{
    if (object != 0) {
        object->dispatch = CountedDispatch;
        DecrementCount(liveObjects);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef DESTROY_COUNTED_NESTED
inline void DestroyCountedBase(CountedBase* object)
{
    if (object != 0) {
        object->dispatch = CountedDispatch;
        DecrementCount(liveObjects);
    }
}
inline void DestroyMiddleBase(CountedBase* object)
{
    if (object != 0)
        DestroyCountedBase(object);
}

CountedBase* Destroy(CountedBase* object, int release)
{
    if (object != 0) {
        DestroyMiddleBase(object);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif
}
