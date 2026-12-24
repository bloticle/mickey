// Small constructors, destructors and copy helpers shared by many engine classes.
// The classes are unknown; each body is described by what it does.
#include "Containers/RetainedPointer.h"

extern "C" {
void DestroyBase(void* object, int release);
void FreeObject(void* object);
extern const void* const Dispatch[];
extern void (*FreeStorage)(void* storage);

#ifdef DESTROY_DERIVED
inline void DestroyMembers(void* object)
{
    if (object != 0)
        DestroyBase(object, 0);
}

void* DestroyDerived(void* object, int release)
{
    if (object != 0) {
        DestroyMembers(object);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif

#ifdef DESTROY_BUFFER_OWNER
struct BufferOwner {
    const void* dispatch;
    int field04;
    void* buffer;
};

inline void ReleaseBuffer(BufferOwner* owner)
{
    if (owner != 0) {
        owner->dispatch = Dispatch;
        FreeStorage(owner->buffer);
    }
}

BufferOwner* DestroyBufferOwner(BufferOwner* owner, int release)
{
    if (owner != 0) {
        ReleaseBuffer(owner);
        if (release > 0)
            FreeStorage(owner);
    }
    return owner;
}
#endif

#ifdef INITIALIZE_WITH_DISPATCH
struct Object {
    const void* dispatch;
};

void InitializeMembers(Object* object, void* argument);

Object* InitializeObject(Object* object, void* argument)
{
    object->dispatch = Dispatch;
    InitializeMembers(object, argument);
    return object;
}
#endif

#ifdef COPY_RETAINED_MEMBER
struct RetainedOwner {
    char base[0x24];
    RetainedPointer target;
};

void CopyBase(const RetainedOwner* source, RetainedOwner* copy, void* context);

void CopyMembers(const RetainedOwner* source, RetainedOwner* copy, void* context)
{
    CopyBase(source, copy, context);
    copy->target = source->target;
}
#endif

#ifdef SAVE_THEN_MEMBER
struct Record {
    char base[MEMBER_OFFSET];
    int member;
};

void SaveBase(Record* record, void* stream);
void SaveMember(void* stream, int* member);

void SaveRecord(Record* record, void* stream)
{
    SaveBase(record, stream);
    SaveMember(stream, &record->member);
}
#endif

#ifdef FORWARD_TO_MEMBER
struct Record {
    char base[MEMBER_OFFSET];
    int member;
};

void ForwardBase(Record* record, void* argument);
void ForwardMember(int* member, void* argument);

void ForwardRecord(Record* record, void* argument)
{
    ForwardBase(record, argument);
    ForwardMember(&record->member, argument);
}
#endif

#ifdef CLEAR_TWO_HANDLES
struct Handle {
    void* target;
    Handle(void* object) : target(object) {}
};

extern void* FirstTarget;
extern void* SecondTarget;
void* ResolveTarget(void* object);
void ReleaseHandle(Handle* handle);

inline void ClearHandle(void*& slot)
{
    if (slot != 0) {
        Handle old(slot);
        slot = ResolveTarget(0);
        ReleaseHandle(&old);
    }
}

void ClearHandles()
{
    ClearHandle(FirstTarget);
    ClearHandle(SecondTarget);
}
#endif

#ifdef RELEASE_REFERENCE
void ReleaseReference(RetainedObject* object)
{
    object->Release();
}
#endif

#ifdef RETAIN_REFERENCE
void RetainReference(RetainedObject* object)
{
    object->Retain();
}
#endif

#ifdef DESTROY_RETAINED_OWNER
void NiDeleteObject(void* storage, unsigned size);

struct RetainedMember {
    RetainedObject* object;
};

struct RetainedOwner {
    char base[MEMBER_OFFSET];
    RetainedMember target;
};

inline void ReleaseMember(RetainedMember* member)
{
    if (member != 0) {
        if (member->object != 0)
            member->object->Release();
    }
}

RetainedOwner* DestroyRetainedOwner(RetainedOwner* owner, int release)
{
    if (owner != 0) {
        ReleaseMember(&owner->target);
        DestroyBase(owner, 0);
        if (release > 0)
            NiDeleteObject(owner, sizeof(RetainedOwner));
    }
    return owner;
}
#endif

#ifdef INITIALIZE_PAIR
extern int FirstObject;
extern int SecondObject;
void InitializeFirst(int* object);
void InitializeSecond(int* object);

void InitializePair()
{
    InitializeFirst(&FirstObject);
    InitializeSecond(&SecondObject);
}
#endif

#ifdef CONSTRUCT_WITH_CALLBACK
struct CallbackOwner {
    char base[0xC];
    const void* dispatch;
    const void* secondDispatch;
};

extern const char CallbackDispatch[];
void Callback();
void fn_800872C8(CallbackOwner* owner, void* argument, void (*callback)());

CallbackOwner* ConstructWithCallback(CallbackOwner* owner, void* argument)
{
    fn_800872C8(owner, argument, Callback);
    owner->dispatch = CallbackDispatch;
    owner->secondDispatch = CallbackDispatch + 0x14;
    return owner;
}
#endif

#ifdef RESET_BUFFER
struct BufferState {
    void* storage;
    int field04;
    int field08;
    int field0C;
};

void ClearContents(BufferState* state);
void fn_8050063C(void* storage);

void ResetBuffer(BufferState* state)
{
    ClearContents(state);
    if (state->storage != 0)
        fn_8050063C(state->storage);
    state->storage = 0;
    state->field04 = 0;
    state->field0C = 0;
    state->field08 = 0;
}
#endif

#ifdef FORWARD_TO_ITEMS
struct ItemOwner {
    char base[0x34];
    void** items;
    unsigned count;
};

void ForwardBase(ItemOwner* owner);
void ForwardItem(void* item);

void ForwardToItems(ItemOwner* owner)
{
    ForwardBase(owner);
    unsigned i;
    unsigned count = owner->count;
    for (i = 0; i < count; i++) {
        void* item = owner->items[i];
        if (item != 0)
            ForwardItem(item);
    }
}
#endif

#ifdef FORWARD_TO_LISTS
struct ItemList {
    void** items;
    unsigned count;
};

struct ListOwner {
    char base[0x38];
    int first[3];
    int second[3];
    ItemList* list;
};

void ForwardBase(ListOwner* owner);
void ForwardMember(int* member);
void ForwardItem(void* item);

void ForwardToLists(ListOwner* owner)
{
    ForwardBase(owner);
    ForwardMember(owner->first);
    ForwardMember(owner->second);
    if (owner->list != 0) {
        unsigned count = owner->list->count;
        for (unsigned i = 0; i < count; i++) {
            void* item = owner->list->items[i];
            if (item != 0)
                ForwardItem(item);
        }
    }
}
#endif

#ifdef COPY_IF_SAME_CLASS
struct TypedValue {
    virtual void unknown08();
    virtual void unknown0C();
    virtual const void* GetType() const;

    float value;
};

TypedValue* CopyIfSameClass(TypedValue* target, const TypedValue* source)
{
    const void* type = target->GetType();
    if (source->GetType() == type)
        target->value = source->value;
    return target;
}
#endif

#ifdef DESTROY_NODE_LIST
struct ListNode {
    int field00;
    int field04;
    int field08;
    ListNode* next;
};

struct NodePool {
    int field00;
    int field04;
    ListNode* free;
};

struct NodeList {
    const void* dispatch;
    NodePool* pool;
    ListNode* first;
    ListNode* last;
    int count;
};

inline void ReturnNodes(NodeList* list)
{
    while (list->first != 0) {
        ListNode* node = list->first;
        ListNode* next = node->next;
        node->next = list->pool->free;
        list->pool->free = list->first;
        list->first = next;
    }
    list->last = 0;
    list->count = 0;
}

NodeList* DestroyNodeList(NodeList* list, int release)
{
    if (list != 0) {
        list->dispatch = Dispatch;
        ReturnNodes(list);
        if (release > 0)
            FreeStorage(list);
    }
    return list;
}
#endif

#ifdef FIND_BY_HASH
struct HashStorage {
    unsigned count;
    unsigned mask;
};

struct HashSet {
    HashStorage* storage;
};

unsigned fn_8003CA9C(const void* key, unsigned size, unsigned seed);
int FindInBucket(HashSet* set, const void* key, unsigned bucket);

int FindByHash(HashSet* set, const void* key)
{
    if (set->storage == 0)
        return -1;
    unsigned hash = fn_8003CA9C(key, 4, 0x1505);
    return FindInBucket(set, key, set->storage->mask & hash);
}
#endif

#ifdef ALLOCATE_ARRAY
void* NiNewArray(unsigned bytes, unsigned* tag);
void ConstructElement(void* element);
void DestroyElement(void* element, int release);
void* fn_8000D334(void* storage, void (*construct)(void*), void (*destroy)(void*, int),
                  unsigned size, unsigned count);

void* AllocateArray(unsigned count)
{
    unsigned tag = 0;
    void* storage = NiNewArray(count * 16 + 16, &tag);
    return fn_8000D334(storage, ConstructElement, DestroyElement, 16, count);
}
#endif

#ifdef CREATE_EMPTY_LIST
void* NiNewObject(unsigned size, unsigned* tag);

struct EmptyList {
    int items;
    int capacity;
    int count;
};

EmptyList* CreateEmptyList()
{
    unsigned tag = 0;
    EmptyList* list = (EmptyList*)NiNewObject(sizeof(EmptyList), &tag);
    list->count = 0;
    list->items = 0;
    list->capacity = 0;
    return list;
}
#endif
}
