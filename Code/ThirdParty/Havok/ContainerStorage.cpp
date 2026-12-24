// Storage release, creation and copy steps of small physics containers and counted
// objects. Memory comes from the heap of the current thread; a set top bit in a
// capacity marks storage the container does not own. Class names are not known.
#include "Objects/UnknownSlots.h"

extern "C" {
struct Heap : UnknownSlots<1> {
    virtual void* Allocate(int size);
    virtual void Free(void* block, int size);
    virtual void* AllocateArray(int count, int elementSize);
    virtual void FreeArray(void* block, int count, int elementSize);
};
struct ThreadMemory {
    int unknown0[4];
    Heap* heap;
};
ThreadMemory* GetThreadMemory();

enum { NotOwned = 0x80000000, CapacityMask = 0x3FFFFFFF };

#ifdef APPEND_TO_OWNED_ARRAY
struct Array {
    void** data;
    int size;
    unsigned capacity;
};
struct Storage {
    char unknown0[0x34];
    Array items;
};
struct Owner {
    int unknown0[2];
    Storage* storage;
};
void GrowArray(Heap* heap, Array* array, int elementSize);

void AppendToOwnedArray(Owner* owner, void* value)
{
    Storage* storage = owner->storage;
    Heap* heap = GetThreadMemory()->heap;
    if (storage->items.size == (int)(storage->items.capacity & CapacityMask))
        GrowArray(heap, &storage->items, sizeof(void*));
    storage->items.data[storage->items.size] = value;
    storage->items.size++;
}
#endif

#ifdef DESTROY_COUNTED_POINTER
struct CountedObject {
    virtual ~CountedObject();
    unsigned short size;
    short references;
    int uses;
};
struct CountedPointer {
    CountedObject* object;
};
inline void ReleaseObject(CountedObject* object)
{
    if (object) {
        object->references--;
        if (--object->uses == 0)
            delete object;
    }
}
inline void FreeBlock(void* block, int size)
{
    if (block)
        GetThreadMemory()->heap->Free(block, size);
}

CountedPointer* DestroyCountedPointer(CountedPointer* pointer, int release)
{
    if (pointer) {
        ReleaseObject(pointer->object);
        if (release > 0)
            FreeBlock(pointer, sizeof(CountedPointer));
    }
    return pointer;
}
#endif

#ifdef ASSIGN_COUNTED_POINTER
struct CountedObject {
    const void* dispatch;
    unsigned short size;
    short references;
    int uses;
};
struct CountedPointer {
    CountedObject* object;
};

CountedPointer* AssignCountedPointer(CountedPointer* pointer, CountedObject* object)
{
    pointer->object = object;
    if (object) {
        object->references++;
        object->uses++;
    }
    return pointer;
}
#endif

#ifdef DESTROY_MAP
struct Map {
    void* entries;
    unsigned size;
    int mask;
};
inline void FreeBlock(void* block, int size)
{
    if (block)
        GetThreadMemory()->heap->Free(block, size);
}

Map* DestroyMap(Map* map, int release)
{
    if (map) {
        if ((map->size & NotOwned) == 0)
            GetThreadMemory()->heap->Free(map->entries, (map->mask + 1) * 8);
        if (release > 0)
            FreeBlock(map, sizeof(Map));
    }
    return map;
}
#endif

#ifdef DESTROY_SHARED_OWNER
struct SharedOwner {
    const void* dispatch;
    unsigned short size;
    short references;
    void* shared;
};
extern const void* const OwnerDispatch[];
void ReleaseShared(void* shared);

SharedOwner* DestroySharedOwner(SharedOwner* owner, int release)
{
    if (owner) {
        owner->dispatch = OwnerDispatch;
        ReleaseShared(owner->shared);
        if (release > 0)
            GetThreadMemory()->heap->Free(owner, owner->size);
    }
    return owner;
}
#endif

#ifdef CREATE_AGENT
extern const void* const AgentDispatch[];
struct Agent {
    const void* dispatch;
    unsigned short size;
    short references;
    void* manager;
    unsigned short index;
};

Agent* CreateAgent(void*, void*, void*, void* manager)
{
    Agent* agent = (Agent*)GetThreadMemory()->heap->Allocate(sizeof(Agent));
    agent->size = sizeof(Agent);
    if (agent) {
        agent->references = 1;
        agent->manager = manager;
#ifdef DISPATCH_FIRST
        agent->dispatch = AgentDispatch;
        agent->index = 0xFFFF;
#else
        agent->index = 0xFFFF;
        agent->dispatch = AgentDispatch;
#endif
    }
    return agent;
}
#endif

#ifdef DESTROY_AGENT
struct Manager : UnknownSlots<5> {
    virtual void RemoveAgent(unsigned index, void* argument);
};
struct Agent {
    virtual ~Agent();
    unsigned short size;
    short references;
    Manager* manager;
    unsigned short index;
};

void DestroyAgent(Agent* agent, void* argument)
{
    if (agent->index != 0xFFFF)
        agent->manager->RemoveAgent(agent->index, argument);
    delete agent;
}
#endif

#ifdef INITIALIZE_VERSIONED
struct Record {
    int unknown0;
    int first;
    int limit;
    int second;
};
struct RecordBase {
    char unknown0[0x10];
    char member[1];
};
void InitializeMember(void* member);

void InitializeVersioned(Record* record)
{
    InitializeMember(((RecordBase*)record)->member);
    record->first = 0;
    record->limit = 0x7FFFFFFF;
    record->second = 0;
}
#endif

#ifdef PROCESS_PAIR
struct Shape : UnknownSlots<4> {
    virtual int GetType();
};
struct Body {
    Shape* shape;
};
struct PairInput {
    void* first;
    Body* second;
    int unknown8;
    int type;
    void* filter;
    void* collector;
    void* context;
};
void DispatchPair(void* target, PairInput* input);

void ProcessPair(void*, void* target, void* first, Body* second, void* filter, void* collector, void* context)
{
    PairInput input;
    input.type = second->shape->GetType();
    input.first = first;
    input.second = second;
    input.filter = filter;
    input.collector = collector;
    input.context = context;
    DispatchPair(target, &input);
}
#endif

#ifdef WRITE_RAW
void WriteBytes(void* stream, const void* bytes, int size, int swap);

void WriteRaw(void* stream, RAW_TYPE value)
{
    WriteBytes(stream, &value, sizeof(value), 1);
}
#endif

#ifdef RESET_AND_START
struct Holder {
    void* object;
};
struct Owner {
    char unknown0[0x38];
    int active;
    Holder* holder;
};
void ReleaseShared(void* shared);
#ifdef THREE_ARGUMENTS
#define ARGUMENTS void* first, void* second, void* third
#define FORWARDED first, second, third
#else
#define ARGUMENTS void* first
#define FORWARDED first
#endif
void Start(Owner* owner, ARGUMENTS);

inline void ClearHolder(Holder* holder)
{
    if (holder->object)
        ReleaseShared(holder->object);
    holder->object = 0;
}

void ResetAndStart(Owner* owner, ARGUMENTS)
{
    owner->active = 1;
    ClearHolder(owner->holder);
    Start(owner, FORWARDED);
}
#endif

#ifdef CONSTRUCT_MEMBER
struct FinishFlag {
    int value;
    FinishFlag(int flag) : value(flag) {}
};
struct Object {
    const void* dispatch;
    char unknown4[MEMBER_OFFSET - 4];
    char member[1];
};
void InitializeMember(void* member, const FinishFlag& flag);

#ifdef INSTALL_DISPATCH
extern const void* const ObjectDispatch[];
#endif

void ConstructMember(Object* object, int flag)
{
    if (object) {
#ifdef INSTALL_DISPATCH
        object->dispatch = ObjectDispatch;
#endif
        InitializeMember(object->member, FinishFlag(flag));
    }
}
#endif

#ifdef REGISTER_CLASS
void ConstructClass(void* object, const char* name, const void* parent, int size, const void* interfaces,
                    int interfaceCount, const void* enums, int enumCount, const void* members, int memberCount,
                    const void* defaults, const void* attributes, unsigned flags, unsigned version);
extern char ClassObject[];
extern const char ClassName[];

void RegisterClass()
{
    ConstructClass(ClassObject, ClassName, 0, 4, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0);
}
#endif
}
