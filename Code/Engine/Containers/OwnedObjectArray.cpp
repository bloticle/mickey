// Array that owns polymorphic objects, with a context word handed to each one.
// Only the two virtual slots used here are established.
class OwnedObject {
public:
    int word;
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Destroy(int deleting);
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void SetContext(void* context);
};

struct Allocator { Allocator() {} };

extern "C" {
void FreeStorage(const Allocator&, OwnedObject** data);
void NiDeleteObject(void*, unsigned bytes);
}

struct OwnedObjectArray {
    OwnedObject** data;
    unsigned short count;
    unsigned short capacity;
    void* context;

    void Reset()
    {
        if (data) {
            count = 0;
            FreeStorage(Allocator(), data);
            data = 0;
        }
        capacity = 0;
    }
};

inline void DestroyStorage(OwnedObjectArray* self)
{
    if (self)
        self->Reset();
}

extern "C" {
#if defined(SET_CONTEXT)
void SetContext(OwnedObjectArray* self, void* context)
{
    self->context = context;
    int i = 0;
    int count = self->count;
    for (; i < count; ++i)
        self->data[(unsigned short)i]->SetContext(self->context);
}
#else
OwnedObjectArray* DestroyArray(OwnedObjectArray* self, short deleting)
{
    if (self) {
        int i = 0;
        int count = self->count;
        for (; i < count; ++i) {
            OwnedObject* object = self->data[(unsigned short)i];
            if (object)
                object->Destroy(1);
        }
        DestroyStorage(self);
        if (deleting > 0)
            NiDeleteObject(self, sizeof(OwnedObjectArray));
    }
    return self;
}
#endif
}
