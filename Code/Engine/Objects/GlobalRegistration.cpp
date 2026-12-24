// Start-up and shut-down helpers that fill global tables, register types or release global handles.
// One body per shape and one unit per copy. The registered types are not named yet; units bind every address.
extern "C" {

#ifdef CLEAR_FOUR
struct Handle {
    void* target;
};
extern void* handles[4];
void* ResolveTarget(void* object);
void ReleaseHandle(Handle* handle);

inline void ClearHandle(void*& slot)
{
    if (slot != 0) {
        Handle old;
        old.target = slot;
        slot = ResolveTarget(0);
        ReleaseHandle(&old);
    }
}

void ClearHandles()
{
    ClearHandle(handles[0]);
    ClearHandle(handles[1]);
    ClearHandle(handles[2]);
    ClearHandle(handles[3]);
}
#endif

#ifdef FILL_TABLES
typedef void (*Function)();
extern Function table1[], table2[], table3[], table4[], table5[];
extern Function table6[], table7[], table8[], table9[];
void First();
void Second();
void Third();
void Fourth();
void Fifth();
void Sixth();

void FillTables(int row, int column)
{
    int index = row * 6 + column;
    table1[index] = First;
    table2[index] = Second;
    table3[index] = Third;
    table4[index] = Fourth;
    table5[index] = Fifth;
    table6[index] = Sixth;
    table7[index] = 0;
    table8[index] = 0;
    table9[index] = 0;
}
#endif

#ifdef CREATE_LOCKED
extern char mutex[];
extern void* instance;
void Lock(void* mutex);
void Unlock(void* mutex);
void* NiNewObject(unsigned size, unsigned* flags);
void* Construct(void* storage, void* argument);

void CreateInstance(void* argument)
{
    Lock(mutex);
    unsigned flags = 0;
    void* object = NiNewObject(0x18, &flags);
    if (object != 0)
        Construct(object, argument);
    instance = object;
    Unlock(mutex);
}
#endif

#ifdef REGISTER_CLASS
typedef void (*Function)();
struct ClassRecord {
    const char* name;
    Function create;
    Function destroy;
    void* extra;
};
extern char parents[];
extern char descriptor[];
extern const char className[];
extern ClassRecord record;
void Create();
void Destroy();
void Register(void* descriptor, const char* name, int, int size, int, int, int, int, void* parents, int parentCount,
              int, int, int, int);

void RegisterClass()
{
    Register(descriptor, className, 0, SIZE, 0, 0, 0, 0, parents, PARENTS, 0, 0, 0, 0);
    record.name = className;
#ifdef NO_CREATE
    record.create = 0;
#else
    record.create = Create;
#endif
    record.destroy = Destroy;
    record.extra = 0;
}
#endif

#if defined(REGISTER_SIX) || defined(REGISTER_ONE) || defined(REGISTER_AFTER_GUARD)
extern const char names[];
extern char base[];
void RegisterName(void* descriptor, const char* name, void* base);
#endif

#ifdef REGISTER_AFTER_GUARD
extern char guard[];
extern char descriptor[];
void InitializeGuard(void* guard);

void RegisterType()
{
    InitializeGuard(guard);
    RegisterName(descriptor, names + NAME_OFFSET, base);
}
#endif

#ifdef USE_STATIC
extern signed char initialized;
extern char object[];
void Construct(void* object);
void Use(void* target, void* object, void* argument);

void UseStatic(void* target, void* argument)
{
    if (!initialized) {
        Construct(object);
        initialized = 1;
    }
    Use(target, object, argument);
}
#endif

#ifdef SELECT_ALLOCATOR
struct Context {
    char unknown0[0x48];
    void* allocator;
};
extern Context* current;
extern void* active;
extern void* fallback;
void Continue(Context* context, void* first, void* second);

void SelectAllocator(Context* context, void* first, void* second)
{
    current = context;
    if (context != 0 && context->allocator != 0)
        active = context->allocator;
    else
        active = fallback;
    Continue(context, first, second);
}
#endif

#if defined(RELEASE_THREE) || defined(RELEASE_ONE)
struct Object {
    const void* dispatch;
    int unknown4;
    void* members[3];
};
extern const char Dispatch[];
extern const char BaseDispatch[];
void ReleaseMember(void** member, void* const* allocator);

inline void ReleaseWith(void** member, void* allocator)
{
    ReleaseMember(member, &allocator);
}
#endif

#ifdef RELEASE_THREE
void ReleaseThree(Object* object, void* allocator)
{
    if (object != 0) {
        object->dispatch = Dispatch;
        void* third;
        void* second;
        void* first = allocator;
        ReleaseMember(&object->members[0], &first);
        second = allocator;
        ReleaseMember(&object->members[1], &second);
        third = allocator;
        ReleaseMember(&object->members[2], &third);
    }
}
#endif

#ifdef RELEASE_ONE
void ReleaseOne(Object* object, void* allocator)
{
    if (object != 0) {
        object->dispatch = Dispatch;
        ReleaseWith(&object->members[0], allocator);
        object->dispatch = BaseDispatch;
    }
}
#endif

#ifdef RELEASE_ITEMS
struct Item {
    int unknown0[3];
    void* storage;
};
struct ItemList {
    int unknown0[2];
    Item** items;
    int count;
};
struct Owner {
    char unknown0[0x5c];
    ItemList* list;
};
void PrepareBase(Owner* owner);
void* GetStorage(Item* item);
void FreeStorage(void* storage);
void FinishBase(Owner* owner);

void ReleaseItems(Owner* owner)
{
    PrepareBase(owner);
    ItemList* list = owner->list;
    if (list != 0) {
        for (int i = 0; i < list->count; ++i) {
            FreeStorage(GetStorage(list->items[i]));
            list->items[i]->storage = 0;
        }
    }
    FinishBase(owner);
}
#endif

#ifdef FORWARD_INDEX
#define SLOTS8(n) \
    virtual void Slot##n##0(); virtual void Slot##n##1(); virtual void Slot##n##2(); virtual void Slot##n##3(); \
    virtual void Slot##n##4(); virtual void Slot##n##5(); virtual void Slot##n##6(); virtual void Slot##n##7();
struct Visitor {
    SLOTS8(0) SLOTS8(1) SLOTS8(2) SLOTS8(3) SLOTS8(4)
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54();
    virtual void Visit(unsigned index, void* context);
};
struct Source {
    int unknown0[5];
    unsigned unused : 24;
    unsigned index : 5;
    unsigned remaining : 3;
};
void* GetContext(Source* source);

void ForwardIndex(Source* source, Visitor* visitor)
{
    unsigned index = source->index;
    visitor->Visit(index, GetContext(source));
}
#endif
}
