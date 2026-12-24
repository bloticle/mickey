// Deleting destructors of classes that own references, handles or arrays.
// One body per define and one unit per class. The classes are unknown, so names
// describe the shape and the member offsets; unknown members stay generic.
#include "Containers/SharedLink.h"

extern "C" {
void NiDeleteObject(void* object, unsigned size);
void NiDeleteArray(void* storage);
void DestroyBase(void* object, int release);
void DestroyMember(void* member, int release);
void ReleaseHandle(void* handle);
void FreeObject(void* object);

// Destroying a member in place still checks its address.
inline void DestroyLink(SharedLink* link)
{
    if (link != 0 && link->target != 0)
        link->target->Release();
}
inline void DestroyHandle(void* handle)
{
    if (handle != 0)
        ReleaseHandle(handle);
}

#ifdef DestroyLinkOwner
struct LinkOwner {
    char base[0x3c];
    SharedLink link;
};

LinkOwner* DestroyLinkOwner(LinkOwner* self, int release)
{
    if (self != 0) {
        DestroyLink(&self->link);
        DestroyBase(self, 0);
        if (release > 0)
            NiDeleteObject(self, 0x40);
    }
    return self;
}
#endif

#ifdef DestroySingleLink
SharedLink* DestroySingleLink(SharedLink* self, int release)
{
    if (self != 0) {
        DestroyLink(self);
        if (release > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef DestroyRecordOwner
struct Record {
    int first;
    int second;
};
struct RecordOwner {
    const char* dispatch;
    char unknown04[0x18];
    const char* secondDispatch;
    char unknown20[0x5c];
    Record* begin;
    Record* end;
    Record* limit;
};
extern const char OwnerDispatch[];
extern void* recordAllocator;
void FreeRecords(void* allocator, Record* records);

inline void DestroyRecords(Record* first, Record* last)
{
    while (first != last)
        ++first;
}
inline void ClearRecords(RecordOwner* self)
{
    if (self->begin != 0) {
        DestroyRecords(self->begin, self->end);
        self->end = self->begin;
        FreeRecords(recordAllocator, self->begin);
        self->begin = 0;
        self->end = 0;
        self->limit = 0;
    }
}
inline void DestroyOwnerBase(RecordOwner* self)
{
    if (self != 0) {
        self->dispatch = OwnerDispatch;
        self->secondDispatch = OwnerDispatch + 0xa4;
        ClearRecords(self);
        DestroyBase(self, 0);
    }
}
inline void DestroyMiddleOwner(RecordOwner* self)
{
    if (self != 0)
        DestroyOwnerBase(self);
}

RecordOwner* DestroyRecordOwner(RecordOwner* self, int release)
{
    if (self != 0) {
        DestroyMiddleOwner(self);
        if (release > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef DestroyKeyedHandle
struct KeyedHandle {
    int key;
    void* handle;
};

KeyedHandle* DestroyKeyedHandle(KeyedHandle* self, int release)
{
    if (self != 0) {
        DestroyHandle(&self->handle);
        if (release > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef DestroyHandleTriple
struct HandleTriple {
    void* first;
    void* second;
    void* third;
};

HandleTriple* DestroyHandleTriple(HandleTriple* self, int release)
{
    if (self != 0) {
        DestroyHandle(&self->third);
        DestroyHandle(&self->second);
        DestroyHandle(&self->first);
        if (release > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef DestroyTrailingHandles
struct TrailingHandles {
    int unknown00[4];
    void* first;
    void* second;
    void* third;
};

TrailingHandles* DestroyTrailingHandles(TrailingHandles* self, int release)
{
    if (self != 0) {
        DestroyHandle(&self->third);
        DestroyHandle(&self->second);
        DestroyHandle(&self->first);
        if (release > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef DestroyActiveRequest
struct RequestTarget {
#define UNKNOWN_METHOD(n) virtual void Unknown##n();
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1) UNKNOWN_METHOD(2) UNKNOWN_METHOD(3) UNKNOWN_METHOD(4)
    UNKNOWN_METHOD(5) UNKNOWN_METHOD(6) UNKNOWN_METHOD(7) UNKNOWN_METHOD(8) UNKNOWN_METHOD(9)
    UNKNOWN_METHOD(10) UNKNOWN_METHOD(11) UNKNOWN_METHOD(12) UNKNOWN_METHOD(13) UNKNOWN_METHOD(14)
    UNKNOWN_METHOD(15) UNKNOWN_METHOD(16) UNKNOWN_METHOD(17) UNKNOWN_METHOD(18) UNKNOWN_METHOD(19)
    UNKNOWN_METHOD(20) UNKNOWN_METHOD(21) UNKNOWN_METHOD(22) UNKNOWN_METHOD(23) UNKNOWN_METHOD(24)
    UNKNOWN_METHOD(25) UNKNOWN_METHOD(26) UNKNOWN_METHOD(27) UNKNOWN_METHOD(28) UNKNOWN_METHOD(29)
    UNKNOWN_METHOD(30) UNKNOWN_METHOD(31) UNKNOWN_METHOD(32) UNKNOWN_METHOD(33) UNKNOWN_METHOD(34)
    UNKNOWN_METHOD(35) UNKNOWN_METHOD(36) UNKNOWN_METHOD(37) UNKNOWN_METHOD(38)
    virtual void Cancel(unsigned char channel);

    char unknown04[0x32];
    unsigned char accepting;

    void CancelIfAccepting(unsigned char channel)
    {
        if (accepting != 0)
            Cancel(channel);
    }
};
struct TargetSlot {
    RequestTarget* target;
};
struct ActiveRequest {
    const void* dispatch;
    TargetSlot* slot;
    char unknown08[0xc];
    int pending;
    unsigned char channel;
    char unknown19[3];
};
extern const void* const RequestDispatch[];

inline void CancelRequest(ActiveRequest* self)
{
    if (self->pending != 0 && self->slot != 0) {
        RequestTarget* target = self->slot->target;
        if (target != 0)
            target->CancelIfAccepting(self->channel);
        self->pending = 0;
        self->slot = 0;
    }
}

ActiveRequest* DestroyActiveRequest(ActiveRequest* self, int release)
{
    if (self != 0) {
        self->dispatch = RequestDispatch;
        CancelRequest(self);
        if (release > 0)
            NiDeleteObject(self, 0x1c);
    }
    return self;
}
#endif

#if defined(DestroyArrayOwner) || defined(DestroyBucketOwner)
struct ArrayOwner {
    void* items;
    int unknown04[2];
};
#endif

#ifdef DestroyArrayOwner
void DestroyArrayItems(void* items, void (*destructor)(void*, int), void (*deallocate)(void*), int prefixed);

inline void DestroyItems(ArrayOwner* self)
{
    if (self != 0)
        DestroyArrayItems(self->items, 0, NiDeleteArray, 1);
}

ArrayOwner* DestroyArrayOwner(ArrayOwner* self, int release)
{
    if (self != 0) {
        DestroyItems(self);
        if (release > 0)
            NiDeleteObject(self, 0xc);
    }
    return self;
}
#endif

#ifdef DestroyBucketOwner
void FreeBuckets(void* items);

inline void DestroyItems(ArrayOwner* self)
{
    if (self != 0)
        FreeBuckets(self->items);
}

ArrayOwner* DestroyBucketOwner(ArrayOwner* self, int release)
{
    if (self != 0) {
        DestroyItems(self);
        if (release > 0)
            NiDeleteObject(self, 0xc);
    }
    return self;
}
#endif

#ifdef DestroySlotTable
struct SlotTable {
    char unknown00[0xf8];
    char slots[20][16];
};
void DestroySlot(void* slot, int release);
void DestroySlots(void* slots, void (*destructor)(void*, int), int size, int count);
extern void (*deallocate)(void* object);

SlotTable* DestroySlotTable(SlotTable* self, int release)
{
    if (self != 0) {
        DestroySlots(self->slots, DestroySlot, 16, 20);
        if (release > 0)
            deallocate(self);
    }
    return self;
}
#endif

#ifdef DestroyMemberThenBase
// The member's own destructor may be asked not to run its virtual bases.
void* DestroyMemberThenBase(char* self, int release)
{
    if (self != 0) {
        DestroyMember(self + MEMBER_OFFSET, MEMBER_RELEASE);
        DestroyBase(self, 0);
        if (release > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef DestroyNestedMember
inline void DestroyInnerMember(void* member)
{
    if (member != 0)
        DestroyMember(member, 0);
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

void* DestroyNestedMember(char* self, int release)
{
    if (self != 0) {
        DestroyOuterMember(self + 0x10);
        if (release > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef DestroyWithOneBase
inline void DestroyEmptyDerived(void* self)
{
    if (self != 0)
        DestroyBase(self, 0);
}

void* DestroyWithOneBase(void* self, int release)
{
    if (self != 0) {
        DestroyEmptyDerived(self);
        if (release > 0)
            NiDeleteObject(self, OBJECT_SIZE);
    }
    return self;
}
#endif

#ifdef DestroySingleton
extern void* instance;

void* DestroySingleton(void* self, int release)
{
    if (self != 0) {
        instance = 0;
        if (release > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef DestroyHeapObject
struct Heap {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Free(void* storage, int size);
};
struct MemoryRouter {
    int unknown0[4];
    Heap* heap;
};
struct HeapObject {
    const void* dispatch;
    unsigned short size;
    unsigned short references;
    int unknown08;
    void* target;
};
MemoryRouter* GetMemoryRouter();
void RemoveReference(void* target);
extern const void* const HeapObjectDispatch[];

HeapObject* DestroyHeapObject(HeapObject* self, int release)
{
    if (self != 0) {
        self->dispatch = HeapObjectDispatch;
        RemoveReference(self->target);
        if (release > 0)
            GetMemoryRouter()->heap->Free(self, self->size);
    }
    return self;
}
#endif

#ifdef DestroyTripleInPlace
struct Triple {
    void* first;
    void* second;
    void* third;
};

// Allocator-style destroy call; the allocator itself is not used.
void DestroyTripleInPlace(void*, Triple* value)
{
    if (value != 0) {
        DestroyMember(&value->third, -1);
        DestroyMember(&value->second, -1);
        DestroyMember(&value->first, -1);
    }
}
#endif

#ifdef DestroyPairInPlace
struct Pair {
    void* first;
    void* second;
};

void DestroyPairInPlace(Pair* value)
{
    if (value != 0) {
        DestroyMember(&value->second, -1);
        DestroyMember(&value->first, -1);
    }
}
#endif

#ifdef ResetInterfaceTables
// Seven dispatch tables of one class with several interfaces, stored back to back.
struct InterfaceObject {
    const char* dispatch;
    int unknown04;
    const char* interface08;
    const char* interface0C;
    const char* interface10;
    const char* interface14;
    int unknown18[6];
    const char* interface30;
};
extern const char InterfaceTables[];

void ResetInterfaceTables(InterfaceObject* self)
{
    if (self != 0) {
        self->dispatch = InterfaceTables;
        self->interface08 = InterfaceTables + 0x14;
        self->interface0C = InterfaceTables + 0x24;
        self->interface10 = InterfaceTables + 0x3c;
        self->interface14 = InterfaceTables + 0x4c;
        self->interface30 = InterfaceTables + 0x74;
    }
}
#endif

#ifdef ResetWithMember
void ResetBase(void* self);

void ResetWithMember(char* self)
{
    DestroyMember(self + 0x30, -1);
    ResetBase(self);
}
#endif

#ifdef RemoveReferenceAndDelete
struct Referenced {
    int unknown00;
    virtual ~Referenced();
};
int AddToCount(Referenced* object, int amount);

void RemoveReferenceAndDelete(Referenced* object)
{
    if (AddToCount(object, -1) - 1 == 0)
        delete object;
}
#endif
}
