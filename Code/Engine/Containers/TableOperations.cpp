// Lookup, insert, resize and copy steps of small engine containers. Element types are
// known only by size and by the helper each instance calls.
#include "ReferenceCount.h"

extern "C" {
#ifdef FIND_VALUE
struct Entry {
    char unknown[VALUE_OFFSET];
    char value[ENTRY_SIZE - VALUE_OFFSET];
};
struct Table {
    char* storage;
};
int FindIndex(Table* table, const void* key);

// Entries follow a header that is as long as the part of an entry before its value.
void* FindValue(Table* table, const void* key)
{
    int index = FindIndex(table, key);
    if (index >= 0)
        return ((Entry*)table->storage)[index].value;
    return 0;
}
#endif

#ifdef FIND_BY_HASH
struct Storage {
    int unknown0;
    unsigned mask;
};
struct Table {
    Storage* storage;
};
struct KeyData {
    int unknown0[3];
    unsigned hash;
};
int FindInBucket(Table* table, KeyData* const& key, unsigned bucket);

int FindByHash(Table* table, KeyData* const& key)
{
    Storage* storage = table->storage;
    if (storage == 0)
        return -1;
    return FindInBucket(table, key, storage->mask & key->hash);
}
#endif

#ifdef CHUNKED_ELEMENT
struct Element {
    char bytes[ELEMENT_SIZE];
};
struct ChunkedArray {
    unsigned size;
    unsigned chunkCount;
    int unknown8;
    Element** chunks;
};
void AddChunk(ChunkedArray* array, unsigned chunk);

Element* NextElement(ChunkedArray* array)
{
    unsigned chunk = array->size >> CHUNK_SHIFT;
    if (chunk >= array->chunkCount)
        AddChunk(array, chunk);
    return array->chunks[chunk] + (array->size & ((1 << CHUNK_SHIFT) - 1));
}
#endif

#ifdef SORT_ALL
struct Less {
    char state;
    Less() : state(0) {}
};
void SortRange(void* elements, int first, int last, const Less& less);

void SortAll(void* elements, int count)
{
    if (count > 1) {
        Less less;
        SortRange(elements, 0, count - 1, less);
    }
}
#endif

#ifdef DESTROY_LIST
struct Node {
    void* value;
    Node* next;
};
struct List {
    Node* head;
    int count;
};
struct Allocator {
    char unknown;
};
void FreeNode(Allocator* allocator, Node* node);
void FreeObject(void* object);

List* DestroyList(List* list, int release)
{
    if (list) {
        Node* node = list->head;
        while (node) {
            Node* next = node->next;
            Allocator allocator;
            FreeNode(&allocator, node);
            node = next;
        }
        list->head = 0;
        list->count = 0;
        if (release > 0)
            FreeObject(list);
    }
    return list;
}
#endif

#ifdef RESIZE_SHORTS
struct ShortArray {
    unsigned short* data;
    unsigned size;
    unsigned capacityBytes;
};
void DestroyElements(unsigned short* first, unsigned count);
void SetCapacity(ShortArray* array, void* owner, unsigned count);

void ResizeShorts(ShortArray* array, void* owner, unsigned size)
{
    unsigned oldSize = array->size;
    if (size < oldSize) {
        DestroyElements(array->data + size, oldSize - size);
        if (size < array->capacityBytes >> 1)
            SetCapacity(array, owner, size);
    } else if (size >= array->capacityBytes) {
        SetCapacity(array, owner, size + (size >> 2));
    }
    array->size = size;
}
#endif

#ifdef RESIZE_AND_CONSTRUCT_SHORTS
struct ShortArray {
    unsigned short* data;
    unsigned size;
};
void Resize(ShortArray* array, void* owner, unsigned size);
void ConstructElements(unsigned short* first, unsigned count);

void ResizeAndConstructShorts(ShortArray* array, unsigned size)
{
    unsigned oldSize = array->size;
    Resize(array, array, size);
    if (size > oldSize)
        ConstructElements(array->data + oldSize, size - oldSize);
}
#endif

#ifdef APPEND_RANGE
struct Element {
    char bytes[16];
};
struct Array {
    Element* data;
    unsigned size;
};
void Resize(Array* array, void* owner, unsigned size);
void ConstructCopies(Element* destination, unsigned count, const Element* source);

void AppendRange(Array* array, const Element* source, unsigned count)
{
    if (count) {
        unsigned oldSize = array->size;
        Resize(array, array, oldSize + count);
        ConstructCopies(array->data + oldSize, count, source);
    }
}
#endif

#ifdef CONSTRUCT_COPIES
struct Element {
    char bytes[16];
};
void ConstructElement(Element* destination, const Element* source);

void ConstructCopies(Element* destination, unsigned count, const Element* source)
{
    Element* current = destination;
    unsigned i = 0;
    for (; i < count; i++, current++) {
        const Element* from = source++;
        if (current)
            ConstructElement(current, from);
    }
}
#endif

#ifdef DESTROY_ELEMENTS
struct Element {
    char bytes[32];
};
void DestroyElement(Element* element, int release);

void DestroyElements(void*, Element* elements, int count)
{
    Element* current = elements;
    int i = 0;
    for (; i < count; i++) {
        DestroyElement(current, -1);
        current++;
    }
}
#endif

#ifdef REALLOCATE_ELEMENTS
struct Element {
    char bytes[16];
};
struct AllocationHint {
    unsigned value;
};
void* ReallocateBytes(void* old, unsigned bytes, const AllocationHint& hint);

void* ReallocateElements(void*, void* old, unsigned, unsigned count, const AllocationHint& hint)
{
    AllocationHint copy = hint;
    return ReallocateBytes(old, count * sizeof(Element), copy);
}
#endif

#ifdef REPEAT_ACTION
void Action(void* object);

void RepeatAction(void* object, int count)
{
    for (; count != 0; count--)
        Action(object);
}
#endif

#ifdef FIND_SHORT
struct ShortArray {
    unsigned short* data;
    int unknown4;
    unsigned size;
};

int FindShort(const ShortArray* array, const unsigned short& value)
{
    for (unsigned i = 0; i < array->size; i++) {
        if (value == array->data[i])
            return i;
    }
    return -1;
}
#endif

#ifdef ADD_UNIQUE_SHORT
struct Owner {
    char unknown0[8];
    char values[1];
};
int FindShort(void* array, const unsigned short& value);
void AppendShort(void* array, const unsigned short& value);

void AddUniqueShort(Owner* owner, unsigned short value)
{
    if (FindShort(owner->values, value) == -1)
        AppendShort(owner->values, value);
}
#endif

#ifdef INITIALIZE_ARRAY
struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};
struct Array {
    void** data;
    unsigned capacity;
    unsigned size;
};
void* AllocateBytes(unsigned bytes, const AllocationHint& hint);

Array* InitializeArray(Array* array, unsigned capacity)
{
    if (capacity)
        array->data = (void**)AllocateBytes(capacity * sizeof(void*), AllocationHint());
    else
        array->data = 0;
    array->capacity = capacity;
    array->size = 0;
    return array;
}
#endif

#ifdef BEGIN_ITERATION
struct Node;
struct Table {
    int unknown0[4];
    Node** buckets;
    unsigned short bucketCount;

    Node* GetBucket(unsigned short index) const { return buckets[index]; }
};
struct Iterator {
    const Table* table;
    unsigned bucket;
    Node* node;

    Iterator(const Table* owner, unsigned index, Node* current) : table(owner), bucket(index), node(current) {}
    Iterator(const Iterator&);
};

Iterator BeginIteration(const Table* table)
{
    if (table->bucketCount == 0)
        return Iterator(table, table->bucketCount, 0);
    unsigned bucket = 0;
    Node* node = table->buckets[0];
    while (node == 0) {
        bucket++;
        if (bucket >= table->bucketCount)
            break;
        node = table->GetBucket(bucket);
    }
    return Iterator(table, bucket, node);
}
#endif

#ifdef SWAP_RECORDS
struct Record {
    int unknown0;
    int unknown4;
    int unknown8;
};
void CopyRecord(Record* destination, const Record* source);

void SwapRecords(Record* first, Record* second)
{
    Record saved = *first;
    CopyRecord(first, second);
    CopyRecord(second, &saved);
}
#endif

#ifdef INSERT_LINK
struct Link;
struct LinkedList {
    void* first;
    void* last;
    unsigned short count;
    unsigned short linkOffset;
};
struct Link {
    void* previous;
    void* next;
};
inline Link* GetLink(const LinkedList* list, void* object)
{
    return (Link*)((char*)object + list->linkOffset);
}

void InsertLink(LinkedList* list, void* object)
{
    if (list->first == 0) {
        Link* link = GetLink(list, object);
        link->next = 0;
        link->previous = 0;
        list->first = object;
        list->last = object;
        list->count++;
    } else {
        Link* link = GetLink(list, object);
        link->previous = list->last;
        link->next = 0;
        GetLink(list, list->last)->next = object;
        list->last = object;
        list->count++;
    }
}
#endif

}
