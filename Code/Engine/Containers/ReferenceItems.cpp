// List items and small records that hold one counted reference or interned name, plus the helpers around them.
// Item layout: two links followed by the element at 0x8. Owners and element classes are unknown.
#include "Name.h"
#include "ReferenceCount.h"

struct CountedObject {
    virtual void Destructor();
    virtual void DeleteThis();

    unsigned int references;
};

static inline void Retain(CountedObject* object) { IncrementReference(object->references); }
static inline void Release(CountedObject* object)
{
    if (DecrementReference(object->references) == 0)
        object->DeleteThis();
}

struct CountedPointer {
    CountedObject* object;

    CountedPointer(CountedObject* value) : object(value)
    {
        if (object)
            Retain(object);
    }
    ~CountedPointer()
    {
        if (object)
            Release(object);
    }
    CountedPointer& operator=(CountedObject* value)
    {
        if (object != value) {
            if (object)
                Release(object);
            object = value;
            if (object)
                Retain(object);
        }
        return *this;
    }
};

struct NameHolder {
    Name name;

    ~NameHolder() { ReleaseName(&name); }
};

extern "C" {
void* NiNewObject(unsigned int size, const unsigned int* hint);
void NiDeleteObject(void* object, unsigned int size);
void FreeObject(void* object);

struct ReferenceItem {
    ReferenceItem* next;
    ReferenceItem* previous;
    CountedPointer element;
};

struct NameItem {
    ReferenceItem* next;
    ReferenceItem* previous;
    NameHolder element;
};

#ifdef DESTROY_REFERENCE_ITEM
ReferenceItem* DestroyItem(ReferenceItem* self, int deleteFlag)
{
    if (self) {
        self->element.~CountedPointer();
        if (deleteFlag > 0)
            NiDeleteObject(self, sizeof(ReferenceItem));
    }
    return self;
}
#endif

#ifdef DELETE_REFERENCE_ITEM
ReferenceItem* DestroyItem(ReferenceItem* self, int deleteFlag);

// Pool method: the first argument is the owning list.
void DeleteItem(void*, ReferenceItem* item)
{
    item->element = 0;
    DestroyItem(item, 1);
}
#endif

#ifdef NEW_REFERENCE_ITEM
ReferenceItem* NewItem()
{
    unsigned int hint = 0;
    ReferenceItem* item = (ReferenceItem*)NiNewObject(sizeof(ReferenceItem), &hint);
    item->element.object = 0;
    return item;
}
#endif

#ifdef DESTROY_NAME_ITEM
NameItem* DestroyItem(NameItem* self, int deleteFlag)
{
    if (self) {
        self->element.~NameHolder();
        if (deleteFlag > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef INIT_GLOBAL_REFERENCE
// Static initialiser of a global that copies one engine-wide value and registers its destructor.
void __register_global_object(void* object, void* destructor, void* node);
extern void* const initialValue;
extern void* globalValue;
extern char globalDestructorNode[];
void DestroyGlobal();

void InitGlobal()
{
    globalValue = initialValue;
    __register_global_object(&globalValue, (void*)DestroyGlobal, globalDestructorNode);
}
#endif
}
