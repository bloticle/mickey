// Small methods of arrays, linked lists and hash tables that many element types share.
// One body per shape and one unit per template instance. Element types and class names are unknown.
extern "C" {

#ifdef REMOVE_ORDERED
void* memcpy(void* target, const void* source, unsigned bytes);

struct PointerArray {
    void** items;
    unsigned count;
};
void SetSize(PointerArray* array, unsigned count);

void RemoveAt(PointerArray* array, unsigned index)
{
    unsigned count = array->count;
    if (count == 1) {
        SetSize(array, 0);
    } else {
        void** hole = array->items + index;
        memcpy(hole, hole + 1, (count - 1 - index) * sizeof(void*));
        --array->count;
    }
}
#endif

#ifdef REMOVE_IN_PLACE
struct WordArray {
    int* items;
    unsigned capacity;
    unsigned count;
};

void RemoveAt(WordArray* array, unsigned index)
{
    for (; index < array->count - 1; ++index)
        array->items[index] = array->items[index + 1];
    --array->count;
}
#endif

#ifdef DESTROY_ARRAY
struct Element {
    char data[ELEMENT_SIZE];
};
void DestroyElement(Element* element, int release);

void DestroyArray(void*, Element* elements, int count)
{
    Element* element = elements;
    for (int i = 0; i < count; ++i) {
        DestroyElement(element, -1);
        ++element;
    }
}
#endif

#ifdef FIND_POINTER
struct PointerArray {
    void** items;
    unsigned capacity;
    unsigned count;
};

int FindIndex(const PointerArray* array, void* const* value)
{
    for (unsigned i = 0; i < array->count; ++i) {
        if (array->items[i] == *value)
            return i;
    }
    return -1;
}
#endif

#if defined(REMOVE_ID) || defined(REMOVE_SECOND_ID)
struct IdArray {
    unsigned short* items;
    unsigned capacity;
    unsigned count;

    int FindIndex(unsigned id) const
    {
        for (unsigned i = 0; i < count; ++i) {
            if (id == items[i])
                return i;
        }
        return -1;
    }
    void RemoveUnordered(int index)
    {
        --count;
        items[index] = items[count];
    }
};
struct Owner {
    int unknown0[2];
    IdArray first;
    IdArray second;
};

void RemoveId(Owner* owner, unsigned id)
{
    int index = owner->first.FindIndex(id);
    if (index != -1) {
#ifdef REMOVE_ID
        owner->first.RemoveUnordered(index);
#else
        owner->second.RemoveUnordered(index);
#endif
    }
}
#endif

#ifdef APPEND_BLANK
struct Element {
    char data[0x30];
};
// The two highest bits of the capacity are flags.
struct FlaggedArray {
    Element* items;
    int count;
    int capacityAndFlags;
};
void GrowArray(void* heap, FlaggedArray* array, int elementSize);

Element* AppendBlank(FlaggedArray* array, void* heap)
{
    if (array->count == (array->capacityAndFlags & 0x3FFFFFFF))
        GrowArray(heap, array, sizeof(Element));
    return &array->items[array->count++];
}
#endif

#ifdef ALLOCATE_HANDLES
void* NiNewArray(unsigned size, unsigned* flags);
void ConstructHandle(void* handle);
void DestroyHandle(void* handle, int release);
void* ConstructArray(void* storage, void (*construct)(void*), void (*destroy)(void*, int),
                     unsigned size, unsigned count);

void* AllocateHandles(unsigned count)
{
    unsigned flags = 0;
    void* storage = NiNewArray(count * 4 + 16, &flags);
    return ConstructArray(storage, ConstructHandle, DestroyHandle, 4, count);
}
#endif

#ifdef APPEND_VALUE
struct Element {
    int words[3];
};
struct Vector {
    Element* items;
    unsigned count;
};
void SetSize(Vector* vector, void* allocator, unsigned count);
void ConstructElement(Element* element, const void* value);

void AppendValue(Vector* vector, const void* value)
{
    SetSize(vector, vector, vector->count + 1);
    Element* element = vector->items + vector->count - 1;
    if (element != 0)
        ConstructElement(element, value);
}
#endif

#ifdef VISIT_PAIRS
struct Pair {
    int key;
    void* value;
};
struct Owner {
    char base[0x88];
    Pair* begin;
    Pair* end;
};
void VisitValue(void* value);

void VisitPairs(Owner* owner)
{
    for (Pair* pair = owner->begin; pair != owner->end; ++pair)
        VisitValue(pair->value);
}
#endif

#ifdef APPEND_NODE
struct Node {
    Node* next;
    Node* previous;
};
struct List {
    const void* dispatch;
    Node* head;
    Node* tail;
    int count;
};

void AppendNode(List* list, Node* node)
{
    node->next = 0;
    node->previous = list->tail;
    if (list->tail != 0)
        list->tail->next = node;
    else
        list->head = node;
    list->tail = node;
    ++list->count;
}
#endif

#if defined(CLEAR_TABLE) || defined(FIND_ENTRY_VALUE)
// Free entries hold -2 in their link.
struct Entry {
    int next;
    int hash;
#ifdef CLEAR_TABLE
    char value[8];
#else
    int value[4];
#endif
};
struct Table {
    int count;
    unsigned mask;
    Entry entries[1];
};
struct HashSet {
    Table* table;
};
#endif

#ifdef CLEAR_TABLE
void DestroyValue(void* value, int release);
void FreeTable(Table* table);

void ClearTable(HashSet* set)
{
    if (set->table != 0) {
        unsigned i = 0;
        for (unsigned mask = set->table->mask; i <= mask; ++i) {
            Entry* entry = &set->table->entries[i];
            if (entry->next != -2) {
                DestroyValue(entry->value, -1);
                entry->next = -2;
            }
        }
        FreeTable(set->table);
        set->table = 0;
    }
}
#endif

#ifdef FIND_OUTPUT
struct Pair {
    int key;
    int value;
};
Pair* FindPair(const void* table, const void* key);

bool FindValue(const void* table, const void* key, int* value)
{
    Pair* pair = FindPair(table, key);
    if (pair != 0) {
        if (value != 0)
            *value = pair->value;
        return true;
    }
    return false;
}
#endif

#ifdef FIND_ENTRY_VALUE
int FindIndex(const HashSet* set);

int* FindValue(const HashSet* set)
{
    int index = FindIndex(set);
    if (index >= 0)
        return set->table->entries[index].value;
    return 0;
}
#endif

#if defined(CONSTRUCT_RETAINED_PAIR) || defined(COPY_RETAINED_PAIR)
struct CountedNode {
    int unknown0[2];
    int references;
};
struct CountedKey {
    CountedNode* node;

    void Copy(const CountedKey& other)
    {
        node = other.node;
        ++node->references;
    }
};
struct Node {
    CountedKey key;
    int unknown4;
    int value;
};
void CopyValue(int* target, const int* source);
#endif

#ifdef CONSTRUCT_RETAINED_PAIR
struct NodeReference {
    CountedNode* const* key;
    const int* value;
};

Node* ConstructNode(Node* node, const NodeReference* source)
{
    CountedNode* key = *source->key;
    node->key.node = key;
    ++key->references;
    CopyValue(&node->value, source->value);
    return node;
}
#endif

#ifdef SWAP_VECTORS
struct Vector {
    void* items;
    int count;
    int capacity;
};

void Swap(Vector* first, Vector* second)
{
    void* items = first->items;
    first->items = second->items;
    int count = first->count;
    first->count = second->count;
    int capacity = first->capacity;
    first->capacity = second->capacity;
    second->items = items;
    second->count = count;
    second->capacity = capacity;
}
#endif
}
