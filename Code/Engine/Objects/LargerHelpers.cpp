// Longer repeated helpers: tree updates, counted object creation, keyed searches and bounded formatting.
// One body per shape and one unit per copy. The classes are unknown, so names describe behaviour only.
#include "Containers/RetainedPointer.h"
#define SLOTS8(n) \
    virtual void Slot##n##0(); virtual void Slot##n##1(); virtual void Slot##n##2(); virtual void Slot##n##3(); \
    virtual void Slot##n##4(); virtual void Slot##n##5(); virtual void Slot##n##6(); virtual void Slot##n##7();

extern "C" {
void* NiNewObject(unsigned size, unsigned* flags);
void NiDeleteObject(void* storage, unsigned size);

#ifdef UPDATE_TREE
struct UpdateArguments {
    int unknown0[3];
    float time;
};
struct Component {
    SLOTS8(0) SLOTS8(1)
    virtual void Slot20();
    virtual void Update(float time);
    virtual void UpdateChild(float time);
    int unknown4[2];
    int active;
    int unknown10[8];
    Component* next;
};
struct ListNode {
    ListNode* next;
    int unknown4;
    Component* item;
};
struct Object {
    SLOTS8(0) SLOTS8(1) SLOTS8(2)
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33();
    virtual void FinishFirst();
    virtual void FinishSecond();
    int unknown4[2];
    Component* children;
    int unknown10[2];
    unsigned short flags;
    char unknown1A[0x82];
    ListNode* components;
};
void UpdateSelf(Object* object, UpdateArguments* arguments);

void UpdateTree(Object* object, UpdateArguments* arguments)
{
    float time = arguments->time;
    if (object->flags & 8) {
        ListNode* node = object->components;
        while (node != 0) {
            Component** slot = &node->item;
            node = node->next;
            Component* item = *slot;
            if (item != 0 && item->active != 0)
                item->Update(time);
        }
    }
    for (Component* child = object->children; child != 0; child = child->next)
        child->UpdateChild(time);
    UpdateSelf(object, arguments);
    if (object->flags & 4) {
        object->FinishFirst();
        object->FinishSecond();
    }
}
#endif

#ifdef DETACH_AND_DELETE
struct Main {
    virtual void Destroy(int release);
    int unknown4;
};
struct FirstPart { int unknown0; };
struct SecondPart { int unknown0; };
struct Object : Main, FirstPart, SecondPart {
    void* owner;
};
void DetachFirst(void* owner, FirstPart* part);
void DetachSecond(void* owner, SecondPart* part);

void DetachAndDelete(Object* object)
{
    DetachFirst(object->owner, object);
    DetachSecond(object->owner, object);
    if (object != 0)
        object->Destroy(1);
}
#endif

#ifdef CREATE_OR_REUSE
struct CountedObject {
    virtual void Destroy(int mode);
    unsigned references;
};
struct ReuseArguments {
    const int* marker;
    CountedObject* object;
};
void* Construct(void* storage);

inline CountedObject* NewObject()
{
    unsigned flags = 0;
    void* object = NiNewObject(OBJECT_SIZE, &flags);
    if (object != 0)
        object = Construct(object);
    return static_cast<CountedObject*>(object);
}

CountedObject* CreateOrReuse(ReuseArguments* arguments, unsigned count)
{
    CountedObject* object = 0;
    if (count == 2 && arguments != 0 && *arguments->marker == -1) {
        object = arguments->object;
        unsigned references = object->references;
        object->Destroy(-1);
        if (object != 0)
            Construct(object);
        for (unsigned i = 0; i < references; ++i)
            IncrementReference(object->references);
    }
    if (object == 0)
        object = NewObject();
    return object;
}
#endif

#ifdef LOAD_COUNTED
struct Stream {
    SLOTS8(0)
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15();
    virtual RetainedObject* ReadLink();
};
struct Object {
    int unknown0[3];
    char member[0x10];
    RetainedPointer target;
};
void LoadBase(Object* object, Stream* stream);
void LoadMember(void* member, Stream* stream);

inline void AssignTarget(RetainedPointer& pointer, RetainedObject* target)
{
    if (pointer.object != target) {
        pointer.Release();
        pointer.object = target;
        pointer.Retain();
    }
}

void LoadMembers(Object* object, Stream* stream)
{
    LoadBase(object, stream);
    LoadMember(object->member, stream);
    AssignTarget(object->target, stream->ReadLink());
}
#endif

#ifdef DESTROY_ARRAY_OWNER
struct Object {
    RetainedPointer owner;
    void* buffer;
    void* elements;
    int unknownC;
};
void NiDeleteArray(void* storage);
void DestroyElement(void* element, int release);
void DestroyArray(void* elements, void (*destroy)(void*, int), void (*release)(void*), int hasCookie);
void FreeBuffer(void* buffer);

inline void DestroyPointer(RetainedPointer* pointer)
{
    if (pointer != 0)
        pointer->Release();
}

Object* Destroy(Object* object, int release)
{
    if (object != 0) {
        DestroyArray(object->elements, DestroyElement, NiDeleteArray, 1);
        FreeBuffer(object->buffer);
        DestroyPointer(&object->owner);
        if (release > 0)
            NiDeleteObject(object, 0x10);
    }
    return object;
}
#endif

#ifdef FIND_MAPPED
struct Entry {
    int unknown0;
    void* value;
};
struct Palette {
    int unknown0[4];
    Entry* entries;
};
struct Match {
    Palette* palette;
    unsigned short* indices;
};
struct SearchKey {
    int words[4];
};
void InitializeKey(SearchKey* key);
bool Search(void* object, void* name, int mode, int, Match** match, SearchKey* key);

inline Match* FindMatch(void* object, void* name, int mode)
{
    Match* match = 0;
    SearchKey key;
    InitializeKey(&key);
    return Search(object, name, mode, 0, &match, &key) ? match : 0;
}

void* FindMapped(void* object, int index, void* name, int mode)
{
    Match* match = FindMatch(object, name, mode);
    if (match == 0)
        return 0;
    return match->palette->entries[match->indices[index]].value;
}
#endif

#ifdef FIND_WITH_FALLBACK
struct Object {
    char unknown0[0x13c];
    unsigned selected;
};
void* GetFirstName();
void* GetSecondName();
void* Search(Object* object, int index, void* name, int mode);
int Convert(Object* object, void* item);

int FindChild(Object* object, int index)
{
    if (index == 0 && object->selected != -1)
        return object->selected;
    void* item = Search(object, index, GetFirstName(), 0);
    if (item == 0)
        item = Search(object, index, GetSecondName(), 0);
    if (item != 0)
        return Convert(object, item);
    return 0;
}
#endif

#ifdef SAME_KEYS
struct Value {
    float x, y, z, w;
};
struct Key {
    float time;
    Value value;
};

inline bool SameValue(const Value& first, const Value& second)
{
    return first.x == second.x && first.y == second.y && first.z == second.z && first.w == second.w;
}

bool KeysAreEqual(const Key* keys, unsigned count)
{
    if (count > 1) {
        Value first;
        first.x = keys[0].value.x;
        first.y = keys[0].value.y;
        first.z = keys[0].value.z;
        first.w = keys[0].value.w;
        for (unsigned i = 1; i < count; ++i) {
            if (!SameValue(keys[i].value, first))
                return false;
        }
    }
    return true;
}
#endif

#ifdef FIND_IN_TABLE
struct Entry {
    int next;
    unsigned hash;
    int value;
};
struct Table {
    int count;
    unsigned mask;
    Entry entries[1];
};
struct HashSet {
    Table* table;
};
bool KeysEqual(int value, int key);

// Free entries hold -2 in their link, and the last entry of a chain holds -1.
unsigned FindIndex(const HashSet* set, const int* key, unsigned hash)
{
    unsigned index = hash;
    const Entry* entry = &set->table->entries[hash];
    if (entry->next == -2 || hash != entry->hash)
        return -1;
    for (;;) {
        if (hash == entry->hash && KeysEqual(entry->value, *key))
            return index;
        index = entry->next;
        if (index == -1)
            break;
        entry = &set->table->entries[index];
    }
    return -1;
}
#endif

#ifdef SORT_ALL
struct Less {
    char unused;
};
struct Owner {
    int unknown0[4];
    void* items;
    int count;
};
void SortRange(void* items, int first, int last, Less* less);

void SortAll(Owner* owner)
{
    int count = owner->count;
    void* items = owner->items;
    if (count > 1) {
        Less less;
        less.unused = 0;
        SortRange(items, 0, count - 1, &less);
    }
}
#endif
}
