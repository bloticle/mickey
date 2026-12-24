// Creation, cloning and copying of reference counted Gamebryo objects, one unit per class.
// CREATE is the registered factory: with the arguments (-1, object) it rebuilds an existing object in place and
// restores its reference count, otherwise it allocates a new one. The class names are not known yet.
#include "ReferenceCount.h"

extern "C" {
void* NiNewObject(unsigned int size, const unsigned int* hint);
void NiDeleteObject(void* object, unsigned int size);
}

struct Object {
    virtual ~Object();
    virtual void DeleteThis();

    unsigned int references;
};

static inline void* AllocateObject()
{
    unsigned int hint = 0;
    return NiNewObject(OBJECT_SIZE, &hint);
}

extern "C" {
#ifdef INLINE_CONSTRUCTOR
// Constructor inlined by retail: parent constructor, vtable, then one 16 bit value at 0x18.
extern const char objectVtable[];
void ConstructParent(void* object);

struct Constructed {
    const void* vtable;
    char parent[0x14];
    unsigned short value;

    void* operator new(unsigned long) { return AllocateObject(); }
    void* operator new(unsigned long, void* place) { return place; }
    Constructed()
    {
        ConstructParent(this);
        vtable = objectVtable;
        value = 0;
    }
};

static inline Object* NewObject() { return (Object*)new Constructed; }
static inline void RebuildObject(Object* object) { new (object) Constructed; }
#else
Object* ConstructObject(void* memory);

static inline Object* NewObject()
{
    Object* object = (Object*)AllocateObject();
    if (object)
        object = ConstructObject(object);
    return object;
}
static inline void RebuildObject(Object* object)
{
    if (object)
        ConstructObject(object);
}
#endif

#ifdef CREATE
Object* CreateObject(void** arguments, unsigned int argumentCount)
{
    Object* object = 0;
    if (argumentCount == 2 && arguments && *(int*)arguments[0] == -1) {
        object = (Object*)arguments[1];
        unsigned int references = object->references;
        object->~Object();
        RebuildObject(object);
        for (unsigned int i = 0; i < references; i++)
            IncrementReference(object->references);
    }
    if (!object)
        object = NewObject();
    return object;
}
#endif

#ifdef CLONE
void CopyMembers(const void* source, Object* target, void* cloning);

Object* CloneObject(const void* source, void* cloning)
{
    Object* object = NewObject();
    CopyMembers(source, object, cloning);
    return object;
}
#endif

#ifdef SET_SHARED
extern Object* sharedObject;

void CreateSharedObject()
{
    Object* object = NewObject();
    Object* previous = sharedObject;
    if (previous != object) {
        if (previous && DecrementReference(previous->references) == 0)
            previous->DeleteThis();
        sharedObject = object;
        if (object)
            IncrementReference(object->references);
    }
}
#endif
}
