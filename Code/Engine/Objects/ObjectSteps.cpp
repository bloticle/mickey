// Construction, destruction, copy and creation steps that retail compiled for more than one class.
// One body per define. The classes are unknown; sizes and offsets come from retail.
#include "Name.h"

struct AllocationHint { unsigned value; };

extern "C" {
void* NiNewObject(unsigned bytes, const AllocationHint& hint);
void NiDeleteObject(void* object, unsigned bytes);
void DestroyBase(void* object, int release);
extern const void* const derivedDispatch[];
#define SLOT(n) virtual void Slot##n();

#ifdef CREATE_FROM_HEAP
extern void* objectHeap;
void* AllocateFrom(void* heap, int bytes);
struct HeapObject {
    const void* dispatch;
    char unknown04[0x18];
    int extra[2];
};
void ConstructBase(HeapObject* object, void* first, void* second);
void FinishCreation(HeapObject* object);

HeapObject* CreateFromHeap(void* first, void* second)
{
    HeapObject* object = (HeapObject*)AllocateFrom(objectHeap, OBJECT_SIZE);
    if (object) {
        ConstructBase(object, first, second);
        object->dispatch = derivedDispatch;
#ifdef CLEAR_EXTRA
        object->extra[0] = 0;
        object->extra[1] = 0;
#endif
    }
    if (object)
        FinishCreation(object);
    return object;
}
#endif

#ifdef DELETE_BUFFER_OWNER
struct BufferOwner {
    const void* dispatch;
    char unknown04[0xC];
    void* buffer;
};
void FreeBuffer(void* buffer);

BufferOwner* DeleteBufferOwner(BufferOwner* object, int release)
{
    if (object) {
        object->dispatch = derivedDispatch;
        FreeBuffer(object->buffer);
        object->buffer = 0;
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, sizeof(BufferOwner));
    }
    return object;
}
#endif

#ifdef CONSTRUCT_WITH_LIMIT
struct LimitedObject {
    const void* dispatch;
    char unknown04[0x30];
    int limit;
};
void ConstructBase(LimitedObject* object, void* first, void* second);

LimitedObject* ConstructLimited(LimitedObject* object)
{
    ConstructBase(object, 0, 0);
    object->dispatch = derivedDispatch;
    object->limit = 0xFFFF;
    return object;
}
#endif

#ifdef DELETE_TWO_BASES
struct TwoBases {
    int first[3];
    int second[11];
};
void DestroySecondBase(void* object, int release);

TwoBases* DeleteTwoBases(TwoBases* object, int release)
{
    if (object) {
        DestroySecondBase(object->second, 0);
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, sizeof(TwoBases));
    }
    return object;
}
#endif

#ifdef DELETE_NESTED
inline void DestroyInner(void* object)
{
    if (object)
        DestroyBase(object, 0);
}
inline void DestroyOuter(void* object)
{
    if (object)
        DestroyInner(object);
}

void* DeleteNested(void* object, int release)
{
    if (object) {
        DestroyOuter(object);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef CONSTRUCT_THREE_WORDS
struct Object {
    int words[3];
    int member;
};
void ConstructMember(int* member);

Object* ConstructObject(Object* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    ConstructMember(&object->member);
    return object;
}
#endif

#ifdef COPY_MEMBER_34
struct Object {
    char base[0x34];
    int member;
};
void CopyBase(const Object* source, Object* copy);

void CopyMembers(const Object* source, Object* copy)
{
    CopyBase(source, copy);
    copy->member = source->member;
}
#endif

#ifdef CLONE_INTERFACE
struct FirstPart { int words[3]; };
struct Interface { int word; };
struct Object : FirstPart, Interface { };
Object* ConstructCopy(void* memory, const Object* source);

Interface* CloneInterface(void*, const Interface* source)
{
    AllocationHint hint = { 0 };
    void* memory = NiNewObject(OBJECT_SIZE, hint);
    if (memory)
        memory = ConstructCopy(memory, static_cast<const Object*>(source));
    return static_cast<Object*>(memory);
}
#endif

#ifdef CREATE_SELECTED
struct FlagSource {
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45)
    virtual void GetFlag(bool* flag);
};
extern const float valueWhenSet;
extern const float valueWhenClear;
void* ConstructValue(void* memory, float value);

void* CreateSelected(FlagSource* source)
{
    bool flag;
    source->GetFlag(&flag);
    float value = flag ? valueWhenSet : valueWhenClear;
    AllocationHint hint = { 0 };
    void* memory = NiNewObject(0x28, hint);
    if (memory)
        memory = ConstructValue(memory, value);
    return memory;
}
#endif

#ifdef LOAD_WORD_ARRAY
struct WordArrayObject {
    char base[0xC];
    unsigned count;
    int* items;
};
void LoadBase(WordArrayObject* object, void* stream);
void LoadCount(void* stream, unsigned* count);
void* NewArrayMemory(unsigned bytes, const AllocationHint& hint);
void LoadWords(void* stream, int* items, unsigned count);

void LoadWordArray(WordArrayObject* object, void* stream)
{
    LoadBase(object, stream);
    LoadCount(stream, &object->count);
    if (object->count) {
        AllocationHint hint = { 0 };
        object->items = (int*)NewArrayMemory(object->count * sizeof(int), hint);
        LoadWords(stream, object->items, object->count);
    } else {
        object->items = 0;
    }
}
#endif

#ifdef BASE_THEN_VIRTUAL
struct Object {
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40)
    virtual void Finish(void* argument);
};
void FirstStep(Object* object, void* argument);
void SecondStep(Object* object, void* argument);

void RunSteps(Object* object, void* argument)
{
    FirstStep(object, argument);
    SecondStep(object, argument);
    object->Finish(argument);
}
#endif
}
