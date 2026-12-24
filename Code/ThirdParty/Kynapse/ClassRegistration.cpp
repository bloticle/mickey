// Shared shapes of the AI middleware classes: the static metaclass initializer that names a
// class (CActionAcceleration and others), named objects, and doubly linked node pools.
extern "C" {
struct Allocator {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual int Allocate(unsigned size, void** result);
};
extern Allocator* allocator;
extern void (*allocationHook)(void* storage, unsigned size, int result);

static inline void* AllocateTracked(unsigned size)
{
    void* storage = 0;
    int result = allocator->Allocate(size, &storage);
    if (allocationHook != 0)
        allocationHook(storage, size, result);
    return storage;
}

#ifdef REGISTER_CLASS
extern char metaClass[];
extern char destructorLink[];
extern const char className[];
void* CreateInstance();
void* DestroyMetaClass(void* metaClass, int release);
void ConstructMetaClass(void* metaClass, const char* name, void* (*create)(), void* parent);
void __register_global_object(void* object, void* (*destroy)(void*, int), void* link);

void RegisterClass()
{
    ConstructMetaClass(metaClass, className, CreateInstance, 0);
    __register_global_object(metaClass, DestroyMetaClass, destructorLink);
}
#endif

#ifdef NAMED_OBJECT
unsigned strlen(const char* text);
char* strcpy(char* to, const char* from);
extern const void* const BaseDispatch[];
extern const void* const ObjectDispatch[];

struct NamedObject {
    const void* const* dispatch;
    void* owner;
    char* name;
};

NamedObject* ConstructNamed(NamedObject* self, void* owner, const char* name)
{
    self->dispatch = BaseDispatch;
    self->owner = owner;
    self->name = (char*)AllocateTracked(strlen(name) + 1);
    strcpy(self->name, name);
    self->dispatch = ObjectDispatch;
    return self;
}
#endif

#ifdef NODE_POOL
struct Node {
    int value[2];
    Node* previous;
    Node* next;
};
struct NodePool {
    const void* const* dispatch;
    Node* nodes;
    Node* first;
    unsigned count;
};
extern const void* const PoolDispatch[];
void* ConstructNode(void* node);
void* DestroyNode(void* node, int release);
void* ConstructArray(void* storage, void* (*construct)(void*), void* (*destroy)(void*, int),
                     unsigned size, unsigned count);

static inline Node* NewNodes(unsigned count)
{
    void* storage = AllocateTracked(count * sizeof(Node) + 16);
    return (Node*)ConstructArray(storage, ConstructNode, DestroyNode, sizeof(Node), count);
}

NodePool* ConstructPool(NodePool* self, unsigned count)
{
    self->dispatch = PoolDispatch;
    self->count = count;
    if (count != 0) {
        self->nodes = NewNodes(self->count);
        self->first = self->nodes;
        self->nodes->previous = 0;
        Node* last = self->first;
        for (unsigned i = 1; i < self->count; i++) {
            Node* node = &self->nodes[i];
            last->next = node;
            node->previous = last;
            last = node;
        }
        self->nodes[self->count - 1].next = 0;
    } else {
        self->nodes = 0;
        self->first = 0;
    }
    return self;
}
#endif

struct MetaClass {
    const void* unknown0;
    const void* const* dispatch;
};
struct MetaClassList {
    MetaClass* items[0xf00];
    int count;
};
extern signed char metaClassListReady;
extern MetaClassList metaClassList;

static inline MetaClassList& GetMetaClassList()
{
    if (!metaClassListReady) {
        metaClassList.count = 0;
        metaClassListReady = 1;
    }
    return metaClassList;
}

// The first instance of a class records its dispatch table in the metaclass.
static inline void NoteDispatch(MetaClass* metaClass, const void* const* dispatch)
{
    if (metaClass->dispatch == 0) {
        metaClass->dispatch = dispatch;
        MetaClassList& list = GetMetaClassList();
        list.items[list.count++] = metaClass;
    }
}

#ifdef CREATE_ACTION
extern const void* const ActionDispatch[];
extern MetaClass actionClass;

struct Action {
    const void* const* dispatch;
    bool enabled;
    float value;
};

static inline Action* ConstructAction(void* storage)
{
    Action* action = (Action*)storage;
    if (action != 0) {
        action->enabled = false;
        action->dispatch = ActionDispatch;
    }
    return action;
}

Action* CreateAction()
{
    Action* action = ConstructAction(AllocateTracked(sizeof(Action)));
    NoteDispatch(&actionClass, action->dispatch);
    return action;
}
#endif

#ifdef CREATE_VECTOR_ACTION
extern const void* const ActionDispatch[];
extern const float kInitialValue;
extern MetaClass actionClass;

struct VectorAction {
    const void* const* dispatch;
    float value[3];
};

static inline VectorAction* ConstructAction(void* storage)
{
    VectorAction* action = (VectorAction*)storage;
    if (action != 0) {
        action->dispatch = ActionDispatch;
        float value = kInitialValue;
        action->value[0] = value;
        action->value[1] = value;
        action->value[2] = value;
    }
    return action;
}

VectorAction* CreateAction()
{
    VectorAction* action = ConstructAction(AllocateTracked(sizeof(VectorAction)));
    NoteDispatch(&actionClass, action->dispatch);
    return action;
}
#endif

#ifdef CREATE_WITH_ARGUMENTS
struct Instance {
    const void* const* dispatch;
    char unknown4[0x80];
};
extern MetaClass instanceClass;
Instance* ConstructInstance(void* storage, void* first, void* second);

Instance* CreateInstanceWith(void* first, void* second)
{
    Instance* instance = (Instance*)AllocateTracked(sizeof(Instance));
    if (instance != 0)
        instance = ConstructInstance(instance, first, second);
    NoteDispatch(&instanceClass, instance->dispatch);
    return instance;
}
#endif

#ifdef COPY_CLAMPED
struct Action {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual unsigned GetTypeId();
    bool enabled;
    float value;
};
extern const float kMinimum;
extern const float kMaximum;
int IsRepeating(int unknown);

Action* CopyValue(Action* self, Action* other)
{
    unsigned type = self->GetTypeId();
    unsigned otherType = other->GetTypeId();
    if (otherType == type) {
        float value = other->value;
        do {
            if (kMinimum <= value && value <= kMaximum)
                self->value = value;
        } while (IsRepeating(1));
        self->enabled = true;
    }
    return self;
}
#endif

#ifdef COPY_VECTOR
struct Vector {
    float x, y, z;
    Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Action {
    virtual void Unknown0();
    virtual void Unknown1();
    virtual unsigned GetTypeId();
    Vector value;
};

Action* CopyValue(Action* self, Action* other)
{
    unsigned type = self->GetTypeId();
    unsigned otherType = other->GetTypeId();
    if (otherType == type)
        self->value = other->value;
    return self;
}
#endif

#ifdef DESTROY_TRACKED
struct Object {
    const void* const* dispatch;
};
extern const void* const ObjectDispatch[];
extern void (*freeHook)(void* storage);
void Cleanup(Object* self);

Object* DestroyTracked(Object* self, int release)
{
    if (self != 0) {
        self->dispatch = ObjectDispatch;
        Cleanup(self);
        if (release > 0)
            freeHook(self);
    }
    return self;
}
#endif

}
