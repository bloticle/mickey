// Small template instances that forward to another function: deleting destructors, node copies and hash set helpers.
// One body per define, one unit per instance. The element types are unknown, so names describe behaviour only.
#include "Name.h"

extern "C" {
void DestroyMembers(void* object, int deleteFlag);
void FreeObject(void* object);
void NiDeleteObject(void* object, unsigned int size);

#ifdef DELETING_DESTRUCTOR
#ifndef MEMBER_OFFSET
#define MEMBER_OFFSET 0
#endif
// Destroys the only member (or base) and frees the object when it was called through delete.
void* Destroy(void* self, int deleteFlag)
{
    if (self) {
        DestroyMembers((char*)self + MEMBER_OFFSET, DESTROY_FLAG);
        if (deleteFlag > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef SIZED_DELETING_DESTRUCTOR
void* Destroy(void* self, int deleteFlag)
{
    if (self) {
        DestroyMembers(self, 0);
        if (deleteFlag > 0)
            NiDeleteObject(self, OBJECT_SIZE);
    }
    return self;
}
#endif

#ifdef PLAIN_DELETING_DESTRUCTOR
void CloseObject(void* object);

void* Destroy(void* self, int deleteFlag)
{
    if (self) {
        CloseObject(self);
        if (deleteFlag > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef TWO_PART_DELETING_DESTRUCTOR
void DestroyBase(void* object, int deleteFlag);

void* Destroy(void* self, int deleteFlag)
{
    if (self) {
        DestroyMembers((char*)self + 0x34, 0);
        DestroyBase(self, 0);
        if (deleteFlag > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef ARRAY_DELETING_DESTRUCTOR
typedef void (*ElementDestructor)(void* element, int deleteFlag);
typedef void (*ArrayDeallocator)(void* memory);
void DestroyArray(void* elements, ElementDestructor destroy, ArrayDeallocator free, int hasCookie);
void DestroyElement(void* element, int deleteFlag);
void NiDeleteArray(void* memory);
extern const char arrayVtable[];

struct ObjectArray {
    const void* vtable;
    void* elements;
};

static inline void DestroyMembersInline(ObjectArray* self)
{
#ifdef CHECK_BASE
    if (self)
#endif
    {
        self->vtable = arrayVtable;
        DestroyArray(self->elements, DestroyElement, NiDeleteArray, 1);
    }
}

ObjectArray* Destroy(ObjectArray* self, int deleteFlag)
{
    if (self) {
        DestroyMembersInline(self);
        if (deleteFlag > 0)
            NiDeleteObject(self, 0x18);
    }
    return self;
}
#endif

#ifdef FORWARD_COPY
void CopyBase(void* source, void* target);
void CopyValue(void* target, const void* source);

struct ValueObject {
    char base[0x18];
    unsigned short value;
};

void CopyMembers(ValueObject* source, ValueObject* target)
{
    CopyBase(source, target);
#ifdef COPY_THROUGH_CALL
    CopyValue(target, &source->value);
#else
    target->value = source->value;
#endif
}
#endif

#ifdef ASSIGN_NAME
#ifndef NAME_WORD
#define NAME_WORD 2
#endif
struct NamedObject {
    int unknown[NAME_WORD];
    Name name;
};

void AssignMemberName(NamedObject* self, const Name* name)
{
    CopyInternedName(&self->name, *name);
}
#endif

#ifdef ASSIGN_POINTER
void ReleaseTarget(void* target);

struct Pointer {
    void* target;
};

Pointer* AssignPointer(Pointer* self, void* target)
{
    if (self->target)
        ReleaseTarget(self->target);
    self->target = target;
    return self;
}
#endif

#ifdef FIND_VALUE
struct ValueEntry {
    int links[2];
    int key;
    int padding;
};

struct ValueTable {
    char* entries;
};

int FindIndex(const ValueTable* table);

// Entries are sixteen bytes and start after an eight byte header; the value follows the entry's link and key.
void* FindValue(const ValueTable* table)
{
    int index = FindIndex(table);
    if (index >= 0)
        return (ValueEntry*)table->entries + index + 1;
    return 0;
}
#endif

#ifdef EXPAND_TABLE
struct HashTable {
    unsigned int entryCount;
    unsigned int sizeMask;
};

struct HashSet {
    HashTable* table;
};

void SetCapacity(HashSet* set, void* heap, unsigned int capacity);

// Keeps the load factor at or below 80 percent; a new table starts with eight slots.
void ExpandIfNeeded(HashSet* set, void* heap)
{
    if (!set->table)
        SetCapacity(set, heap, 8);
    else if (set->table->entryCount * 5 > (set->table->sizeMask + 1) * 4)
        SetCapacity(set, heap, (set->table->sizeMask + 1) * 2);
}
#endif

#ifdef ADD_PAIR
struct PairReference {
    const void* key;
    const void* value;
};

void AddReference(void* set, const PairReference* pair);

void AddPair(void* set, const void* key, const void* value)
{
    PairReference pair;
    pair.key = key;
    pair.value = value;
    AddReference(set, &pair);
}
#endif

#ifdef COPY_NODE
struct First {
    void* value;
    First& operator=(const First& other)
    {
        value = other.value;
        return *this;
    }
};

struct Node {
    First first;
    int rest;
};

void CopyRest(int* target, const int* source);

Node* CopyNode(Node* self, const Node* source)
{
    self->first = source->first;
    CopyRest(&self->rest, &source->rest);
    return self;
}
#endif

#ifdef CONSTRUCT_ENTRY
struct Entry {
    int next;
    int value;
};

void ConstructValue(int* value, const void* source);

Entry* ConstructEntry(Entry* self, const void* source, int next)
{
    self->next = next;
    ConstructValue(&self->value, source);
    return self;
}
#endif

#ifdef CONSTRUCT_NODE_FROM_REFERENCE
struct NodeReference {
    const int* first;
    const void* rest;
};

struct Node {
    int first;
    int rest;
};

void ConstructRest(int* target, const void* source);

Node* ConstructNode(Node* self, const NodeReference* source)
{
    self->first = *source->first;
    ConstructRest(&self->rest, source->rest);
    return self;
}
#endif

#ifdef DELETING_REFERENCE_DESTRUCTOR
void ReleaseTarget(void* target);

void* Destroy(void** self, int deleteFlag)
{
    if (self) {
        ReleaseTarget(*self);
        if (deleteFlag > 0)
            FreeObject(self);
    }
    return self;
}
#endif

#ifdef ITERATE
struct Position {
    void* current;
    void* container;
};

struct WordArray {
    int* items;
    unsigned short count;
};

Position* ConstructPosition(Position* position, const WordArray* array, int* item);

#ifdef ITERATE_FROM_END
Position GetEnd(const WordArray* array)
{
    Position position;
    return *ConstructPosition(&position, array, array->items + array->count);
}
#else
Position GetBegin(const WordArray* array)
{
    Position position;
    return *ConstructPosition(&position, array, array->items);
}
#endif
#endif

#ifdef INSERT_HASHED

unsigned int HashText(const void* data, unsigned int size, unsigned int seed);
struct HashKey {
    const void* data;
    HashKey(const HashKey& o) : data(o.data) {}
};

void InsertHashed(void* set, void* heap, const HashKey* key, unsigned int hash);

void Insert(void* set, void* heap, const HashKey* key)
{
    unsigned int hash = HashText(HashKey(*key).data, 4, 5381);
    InsertHashed(set, heap, key, hash);
}
#endif

#ifdef FINISH_TWO_PARTS
void FinishMember(void* member);
void FinishBase(void* object);

void Finish(char* self)
{
    FinishMember(self + 0xC);
    FinishBase(self);
}
#endif

#ifdef INIT_LINKS
struct LinkedObject {
    int unknown;
    LinkedObject* next;
    LinkedObject* previous;
};

extern LinkedObject* listHead;

// The first object of a list is linked to itself.
void InitLinks(LinkedObject* self, int isHead)
{
    if (isHead) {
        listHead = self;
        self->next = self->previous = self;
    } else {
        self->next = self->previous = 0;
    }
}
#endif

#ifdef FORWARD_VIRTUAL
struct ValueSource {
#define UNKNOWN_METHOD(n) virtual void method##n();
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1) UNKNOWN_METHOD(2) UNKNOWN_METHOD(3)
    virtual void* GetValue(void* argument);
};

struct ValueTarget {
    int unknown[8];
    void* key;
};

void StoreValue(void* self, void* key, void* value);

void ForwardValue(void* self, const ValueTarget* target, int, ValueSource* source, void* argument)
{
    void* value = source->GetValue(argument);
    StoreValue(self, target->key, value);
}
#endif

#ifdef CONSTRUCT_BASE_AND_VTABLE
void ConstructBase(void* self);
extern const char objectVtable[];

struct DerivedObject {
    int words[3];
};

DerivedObject* Construct(DerivedObject* self)
{
    ConstructBase(self);
    self->words[VTABLE_WORD] = (int)objectVtable;
#ifdef CLEAR_WORD
    self->words[CLEAR_WORD] = 0;
#endif
    return self;
}
#endif

#ifdef CONSTRUCT_COLOR
extern const float initialValue;
void SetFour(void* values, float a, float b, float c, float d);

int* ConstructFour(int* self)
{
    SetFour(self + 1, initialValue, initialValue, initialValue, initialValue);
    return self;
}
#endif
}
