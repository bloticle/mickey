// Load a list of linked objects from a stream: the base data, a count, then one
// object per entry, each appended to a growable array that retains it.
#include "Containers/RetainedPointer.h"

struct Stream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual RetainedObject* ReadObject();
};

// Address-taken owner, so the pointer is read again around each count change.
struct StreamedPointer {
    RetainedObject* object;
};

struct ObjectArray {
    RetainedPointer* items;
    unsigned capacity;
    unsigned size;
};

struct ObjectList {
    char base[0x38];
    ObjectArray objects;
};

extern "C" {
void LoadBase(ObjectList* list, Stream* stream);
void ReadCount(Stream* stream, unsigned* count);
void SetCapacity(ObjectArray* array, unsigned capacity);
void ConstructCopy(RetainedPointer* target, const StreamedPointer* source);
}

inline void Retain(StreamedPointer& owner)
{
    if (owner.object) {
        bool enabled = OSDisableInterrupts() != 0;
        ++owner.object->references;
        OSRestoreInterrupts(enabled);
    }
}

inline void Release(StreamedPointer& owner)
{
    if (owner.object) {
        bool enabled = OSDisableInterrupts() != 0;
        unsigned remaining = --owner.object->references;
        OSRestoreInterrupts(enabled);
        if (remaining == 0)
            owner.object->DeleteThis();
    }
}

inline void Append(ObjectArray* array, const StreamedPointer& value)
{
    if (array->size == array->capacity)
        SetCapacity(array, array->capacity ? array->capacity * 2 : 1);
    ConstructCopy(&array->items[array->size++], &value);
}

extern "C" void LoadObjects(ObjectList* list, Stream* stream)
{
    LoadBase(list, stream);
    unsigned count;
    ReadCount(stream, &count);
    for (unsigned i = 0; i < count; i++) {
        StreamedPointer object;
        object.object = stream->ReadObject();
        Retain(object);
        Append(&list->objects, object);
        Release(object);
    }
}
