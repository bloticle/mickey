// Clone, save and copy steps of scene objects that differ only in class and member
// offsets. Class names are not known, so bodies are named after what they do.
#include "Objects/UnknownSlots.h"

extern "C" {
void* NiNewObject(unsigned bytes, const int* tag);

#ifdef CLONE_OBJECT
struct Object;
Object* ConstructObject(Object* storage);
void CopyMembers(const Object* source, Object* copy, void* context);

Object* CloneObject(const Object* source, void* context)
{
    int tag = 0;
    Object* copy = (Object*)NiNewObject(OBJECT_SIZE, &tag);
    if (copy)
        copy = ConstructObject(copy);
    CopyMembers(source, copy, context);
    return copy;
}
#endif

#ifdef CREATE_FROM_CURRENT_VALUE
struct ValueSource : UnknownSlots<46> {
    virtual void GetValue(float* value);
};
void* ConstructObject(void* storage, float value);

void* CreateFromCurrentValue(ValueSource* source)
{
    float value;
    source->GetValue(&value);
    int tag = 0;
    void* storage = NiNewObject(OBJECT_SIZE, &tag);
    if (storage)
        storage = ConstructObject(storage, value);
    return storage;
}
#endif

#ifdef CREATE_WITH_VALUE
void* ConstructObject(void* storage, float value, void* first, void* second);

void* CreateWithValue(void*, float value, void*, void* first, void* second)
{
    int tag = 0;
    void* storage = NiNewObject(OBJECT_SIZE, &tag);
    if (storage)
        storage = ConstructObject(storage, value, first, second);
    return storage;
}
#endif

#ifdef COPY_CURRENT_VALUE
struct RuntimeType {
    const char* name;
    const RuntimeType* base;
};
struct Object : UnknownSlots<2> {
    virtual const RuntimeType* GetRuntimeType() const;
};
struct ValueSource : UnknownSlots<46> {
    virtual void GetValue(float* value);
};
extern const RuntimeType TargetType;
void SetValue(Object* target, float value);

inline bool IsKindOf(const RuntimeType* wanted, const Object* object)
{
    for (const RuntimeType* type = object->GetRuntimeType(); type; type = type->base) {
        if (type == wanted)
            return true;
    }
    return false;
}
inline Object* CastTo(const RuntimeType* wanted, Object* object)
{
    if (!object)
        return 0;
    if (IsKindOf(wanted, object))
        return object;
    return 0;
}

void CopyCurrentValue(ValueSource* source, Object* object)
{
    Object* target = CastTo(&TargetType, object);
    float value;
    source->GetValue(&value);
    SetValue(target, value);
}
#endif

#ifdef SAVE_MEMBER
struct Record {
    char base[MEMBER_OFFSET];
    int member;
};
void SaveBase(Record* record, void* stream);
void SaveValue(void* stream, int* member);

void SaveMember(Record* record, void* stream)
{
    SaveBase(record, stream);
    SaveValue(stream, &record->member);
}
#endif

#ifdef SAVE_THREE_MEMBERS
struct Record {
    char base[MEMBER_OFFSET];
    int members[3];
};
void SaveBase(Record* record, void* stream);
void SaveValue(void* stream, int* member);

void SaveThreeMembers(Record* record, void* stream)
{
    SaveBase(record, stream);
    SaveValue(stream, &record->members[0]);
    SaveValue(stream, &record->members[1]);
    SaveValue(stream, &record->members[2]);
}
#endif

#ifdef SAVE_SHORT_PAIR
struct Record {
    char base[0x18];
    short first;
    short second;
};
void SaveBase(Record* record, void* stream);
void SaveFirst(void* stream, short* member);
void SaveSecond(void* stream, short* member);

void SaveShortPair(Record* record, void* stream)
{
    SaveBase(record, stream);
    SaveFirst(stream, &record->first);
    SaveSecond(stream, &record->second);
}
#endif

#ifdef SAVE_VALUE_ARRAY
struct Record {
    char base[0x60];
    int members[6];
};
void SaveBase(Record* record, void* stream);
void SaveValues(void* stream, int* members, unsigned count);

void SaveValueArray(Record* record, void* stream)
{
    SaveBase(record, stream);
    SaveValues(stream, record->members, 6);
}
#endif

#ifdef SAVE_TWO_TRIPLES
struct Record {
    int first[3];
    int second[3];
};
void SaveFirst(void* stream, int* member);
void SaveSecond(void* stream, int* member);

void SaveTwoTriples(Record* record, void* stream)
{
    SaveFirst(stream, &record->first[0]);
    SaveFirst(stream, &record->first[1]);
    SaveFirst(stream, &record->first[2]);
    SaveSecond(stream, &record->second[0]);
    SaveSecond(stream, &record->second[1]);
    SaveSecond(stream, &record->second[2]);
}
#endif

#ifdef SAVE_MATRIX
struct Matrix {
    float entry[3][3];
};
void SaveValue(void* stream, float* member);

void SaveMatrix(Matrix* matrix, void* stream)
{
    for (int row = 0; row < 3; row++) {
        for (int column = 0; column < 3; column++)
            SaveValue(stream, &matrix->entry[row][column]);
    }
}
#endif

#ifdef COPY_BASE_AND_WORD
struct Record {
    char base[0x40];
    int member;
};
void CopyBase(const Record* source, Record* copy, void* context);

void CopyBaseAndWord(const Record* source, Record* copy, void* context)
{
    CopyBase(source, copy, context);
    copy->member = source->member;
}
#endif

#ifdef READ_ELEMENTS
struct BinaryStream {
    const void* dispatch;
    unsigned position;
    unsigned (*read)(BinaryStream* stream, void* buffer, unsigned bytes, unsigned* elementSizes, unsigned kinds);
};

void ReadElements(BinaryStream* stream, void* buffer, unsigned count)
{
    unsigned elementSize = ELEMENT_SIZE;
    stream->position += stream->read(stream, buffer, count * ELEMENT_SIZE, &elementSize, 1);
}
#endif

#ifdef COPY_WORLD_VALUE
struct Transform {
    int unknown0;
    float values[4];
};
struct Provider {
    char unknown0[0xC];
    Transform* transform;
};
struct Owner {
    char unknown0[0x20];
    unsigned char flags[4];
    Provider* provider;
};
struct Quad {
    float x, y, z, w;
};

int CopyWorldValue(Owner* owner, int index, Quad* out)
{
    if (owner->flags[index] & 0x40) {
        *out = *(Quad*)owner->provider->transform->values;
        return 1;
    }
    return 0;
}
#endif
}
