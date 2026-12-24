// Copy, stream, construct and destroy steps that call a base step and then handle one or two members.
// One body per define. The classes are unknown; offsets, sizes and table slots come from retail.
#include "Containers/RetainedPointer.h"
#include "VirtualSlots.h"

struct AllocationHint { unsigned value; };

extern "C" {
void* NiNewObject(unsigned bytes, const AllocationHint& hint);
void NiDeleteObject(void* object, unsigned bytes);
void FreeObject(void* object);
extern const char derivedDispatch[];

#ifdef DELETE_SINGLE_BASE
void DestroyBase(void* object, int release);

void* DeleteObject(void* object, int release)
{
    if (object) {
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef DELETE_BUFFER_AT_00
struct Buffer {
    void* storage;
    int unknown[3];
};
void FreeStorage(void* storage);

Buffer* DeleteBuffer(Buffer* object, int release)
{
    if (object) {
        FreeStorage(object->storage);
        if (release > 0)
            NiDeleteObject(object, sizeof(Buffer));
    }
    return object;
}
#endif

#ifdef DELETE_ONE_MEMBER
struct Object {
    char unknown[MEMBER_OFFSET];
    int member;
};
void DestroyMember(int* member, int release);

Object* DeleteObject(Object* object, int release)
{
    if (object) {
        DestroyMember(&object->member, -1);
        if (release > 0)
            FreeObject(object);
    }
    return object;
}
#endif

#ifdef PUSH_BACK
struct Element { int words[ELEMENT_WORDS]; };
struct Vector {
    Element* items;
    unsigned size;
    unsigned capacity;
};
void ChangeSize(Vector* vector, void* allocator, unsigned size);
void ConstructCopy(Element* element, const Element* value);

void PushBack(Vector* vector, const Element* value)
{
    ChangeSize(vector, vector, vector->size + 1);
    Element* last = vector->items + vector->size - 1;
    if (last)
        ConstructCopy(last, value);
}
#endif

#ifdef CONSTRUCT_BINDING
struct Bound {
    virtual void Slot0();
    virtual void Bind(void* argument);
};
struct Binding {
    Bound* object;
    void* argument;
};

Binding* ConstructBinding(Binding* self, Bound* object, void* argument)
{
    if (object)
        object->Bind(argument);
    self->object = object;
    self->argument = argument;
    return self;
}
#endif

#ifdef LOAD_THREE_MEMBERS
struct Object {
    char base[0x18];
    int first;
    int second;
    int third;
};
void LoadBase(Object* object, void* stream);
void LoadFirst(void* stream, int* value);
void LoadSecond(void* stream, int* value);
void LoadThird(int* value, void* stream);

void LoadObject(Object* object, void* stream)
{
    LoadBase(object, stream);
    LoadFirst(stream, &object->first);
    LoadSecond(stream, &object->second);
    LoadThird(&object->third, stream);
}
#endif

#ifdef COPY_WORD_AT_04
struct Object {
    int base;
    int value;
};
void CopyBase(Object* self, const Object* other);

Object* CopyObject(Object* self, const Object* other)
{
    CopyBase(self, other);
    self->value = other->value;
    return self;
}
#endif

#ifdef CONSTRUCT_BORROWED_ARRAY
struct Object {
    const void* dispatch;
    unsigned short size;
    unsigned short references;
    int unknown08;
    void* items;
    int count;
    unsigned capacity;
};

void ConstructObject(Object* object)
{
    object->references = 0;
    object->unknown08 = 0;
    object->items = 0;
    object->count = 0;
    object->capacity = 0x80000000;
    object->dispatch = derivedDispatch;
}
#endif

#ifdef SAVE_WORD_ARRAY
struct Object {
    char base[0xC];
    unsigned count;
    int* items;
};
void SaveBase(Object* object, void* stream);
void SaveCount(void* stream, unsigned* count);
void SaveWords(void* stream, int* items, unsigned count);

void SaveWordArray(Object* object, void* stream)
{
    SaveBase(object, stream);
    SaveCount(stream, &object->count);
    SaveWords(stream, object->items, object->count);
}
#endif

#ifdef ASSIGN_COUNTED
void AddReference(void* object);
void RemoveReference(void* object);

void** AssignCounted(void** self, void* object)
{
    if (object)
        AddReference(object);
    if (*self)
        RemoveReference(*self);
    *self = object;
    return self;
}
#endif

#ifdef GET_RETAINED_MEMBER
struct Object {
    char unknown[MEMBER_OFFSET];
    RetainedPointer member;
};

RetainedPointer GetMember(const Object* object)
{
    return object->member;
}
#endif

#ifdef DESTROY_MEMBER_BUFFER
struct Buffer {
    int unknown;
    void* storage;
};
struct Object {
    int unknown;
    Buffer buffer;
};
void FreeStorage(void* storage);

inline void DestroyBuffer(Buffer* buffer)
{
    if (buffer) {
        if (buffer->storage)
            FreeStorage(buffer->storage);
        buffer->storage = 0;
    }
}

void DestroyObject(Object* object)
{
    if (object)
        DestroyBuffer(&object->buffer);
}
#endif

#ifdef STREAM_TWO_MEMBERS
struct Object {
    char base[0x1C];
    int first[3];
    int second;
};
void StreamBase(Object* object, void* stream);
void StreamFirst(int* member, void* stream);
void StreamSecond(void* stream, int* member);

void StreamObject(Object* object, void* stream)
{
    StreamBase(object, stream);
    StreamFirst(object->first, stream);
    StreamSecond(stream, &object->second);
}
#endif

#ifdef STREAM_TWO_FLAGS
struct Object {
    char base[0x30];
    char first[0xE];
    char second;
};
void StreamBase(Object* object, void* stream);
void StreamValue(void* stream, char* member);

void StreamObject(Object* object, void* stream)
{
    StreamBase(object, stream);
    StreamValue(stream, object->first);
    StreamValue(stream, &object->second);
}
#endif

#ifdef STREAM_SIX_WORDS
struct Object {
    char base[0x48];
    int words[6];
};
void StreamBase(Object* object, void* stream);
void StreamWords(void* stream, int* words, unsigned count);

void StreamObject(Object* object, void* stream)
{
    StreamBase(object, stream);
    StreamWords(stream, object->words, 6);
}
#endif

#ifdef CONSTRUCT_THREE_TABLES
struct Object {
    char base[0xC];
    const void* firstDispatch;
    const void* secondDispatch;
    char unknown14[0x38];
    const void* thirdDispatch;
};
void ConstructBase(Object* object);

Object* ConstructObject(Object* object)
{
    ConstructBase(object);
    object->firstDispatch = derivedDispatch;
    object->secondDispatch = derivedDispatch + 0x14;
    object->thirdDispatch = derivedDispatch + 0xC4;
    return object;
}
#endif

#ifdef CONSTRUCT_SHORT_AT_38
struct Object {
    const void* dispatch;
    char unknown04[0x34];
    unsigned short value;
};
void ConstructBase(Object* object);

Object* ConstructObject(Object* object)
{
    ConstructBase(object);
    object->dispatch = derivedDispatch;
    object->value = 0;
    return object;
}
#endif

#ifdef CONSTRUCT_CLEARED
struct Object { int words[3]; };
void Initialize(Object* object);

Object* ConstructObject(Object* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    Initialize(object);
    return object;
}
#endif

#ifdef CONSTRUCT_WITH_MEMBER
struct Object {
    const void* dispatch;
    int unknown[3];
    int member;
};
struct Value { unsigned word; };
void ConstructMember(int* member, const Value& value);

void ConstructObject(Object* object, unsigned word)
{
    if (object) {
        object->dispatch = derivedDispatch;
        Value value = { word };
        ConstructMember(&object->member, value);
    }
}
#endif

#ifdef FREE_MEMBER
extern void* objectHeap;
struct Object {
    int unknown;
    void* member;
};
void FreeTo(void* heap, void* memory);

void FreeMember(Object* object)
{
    if (object->member) {
        FreeTo(objectHeap, object->member);
        object->member = 0;
    }
}
#endif

#ifdef RESET_TIMER
extern const float zero;
struct Object {
    int unknown00;
    float value04;
    int unknown08[6];
    float value20;
    int index24;
    int unknown28[2];
    int index30;
    int unknown34[7];
    int value50;
    int value54;
};

void ResetObject(Object* object)
{
    object->value54 = 0;
    object->value20 = zero;
    object->index24 = -1;
    object->value50 = 0;
    object->index30 = -1;
    object->value04 = zero;
}
#endif
}
