// Open-addressing map from non-null words to words. An empty slot has the key 0xFFFFFFFF and
// the table size is a power of two. The top bit of the count marks storage the map does not own.
#ifdef WIDE_KEYS
typedef unsigned long long Key;
#else
typedef unsigned Key;
#endif

struct Slot {
    Key key;
    Key value;
};

class SlotAllocator {
public:
    virtual ~SlotAllocator();
    virtual void* Allocate(int bytes);
    virtual void Free(void* block, int bytes);
};

struct PointerMap {
    Slot* slots;
    int count;
    int mask;
};

const int ExternalStorage = 0x80000000;
const Key EmptyKey = Key(-1);

inline unsigned HashOf(Key key, int mask)
{
    return ((unsigned)key >> 4) * 0x9E3779B1 & mask;
}

#ifdef CONSTRUCT_IN_BUFFER
extern "C" void ConstructInBuffer(PointerMap* map, void* buffer, unsigned bytes)
{
    int capacity = bytes / sizeof(Slot);
    map->slots = (Slot*)buffer;
    map->count = ExternalStorage;
    map->mask = capacity - 1;
    for (int i = 0; i < capacity; i++)
        map->slots[i].key = EmptyKey;
}
#endif

#ifdef CLEAR
extern "C" void Clear(PointerMap* map)
{
    int capacity = map->mask + 1;
    for (int i = 0; i < capacity; i++)
        map->slots[i].key = EmptyKey;
    map->count &= ExternalStorage;
}
#endif

#ifdef CLEAR_AND_FREE
inline void ClearSlots(PointerMap* map)
{
    int capacity = map->mask + 1;
    for (int i = 0; i < capacity; i++)
        map->slots[i].key = EmptyKey;
    map->count &= ExternalStorage;
}

extern "C" void ClearAndFree(PointerMap* map, SlotAllocator* allocator)
{
    ClearSlots(map);
    if (map->count == 0)
        allocator->Free(map->slots, (map->mask + 1) * sizeof(Slot));
}
#endif

#ifdef REMOVE_AT
// Empty one slot, then move later entries of the same probe run back so lookups still find them.
extern "C" void RemoveAt(PointerMap* map, unsigned index)
{
    map->count--;
    map->slots[index].key = EmptyKey;

    unsigned first = (index + map->mask) & map->mask;
    while (map->slots[first].key != EmptyKey)
        first = (first + map->mask) & map->mask;

    unsigned next, low;
    low = (first + 1) & map->mask;
    for (next = (index + 1) & map->mask; map->slots[next].key != EmptyKey; next = (next + 1) & map->mask) {
        unsigned hash = HashOf(map->slots[next].key, map->mask);
        if (next >= low && hash > index)
            continue;
        if (next < index && (hash > index || hash <= next))
            continue;
        if (hash > index && hash < low)
            continue;
        map->slots[index].key = map->slots[next].key;
        map->slots[index].value = map->slots[next].value;
        map->slots[next].key = EmptyKey;
        index = next;
    }
}
#endif

#ifdef RESIZE
extern "C" void Resize(PointerMap* map, SlotAllocator* allocator, int capacity);

inline void Insert(PointerMap* map, SlotAllocator* allocator, Key key, Key value)
{
    if (map->count * 2 > map->mask)
        Resize(map, allocator, map->mask * 2 + 2);
    unsigned index = HashOf(key, map->mask);
    int added = 1;
    while (map->slots[index].key != EmptyKey) {
        Key current = map->slots[index].key;
        if (current == key) {
            added = 0;
            break;
        }
        index = (index + 1) & map->mask;
    }
    map->count += added;
    map->slots[index].key = key;
    map->slots[index].value = value;
}

// Rebuild the table with a new power-of-two capacity and free the old slots if they were owned.
extern "C" void Resize(PointerMap* map, SlotAllocator* allocator, int capacity)
{
    int newCapacity = capacity > 8 ? capacity : 8;
    int external = map->count & ExternalStorage;
    int oldCapacity = map->mask + 1;
    Slot* oldSlots = map->slots;

    map->slots = (Slot*)allocator->Allocate(newCapacity * sizeof(Slot));
    for (int i = 0; i < newCapacity; i++)
        map->slots[i].key = EmptyKey;
    map->count = 0;
    map->mask = newCapacity - 1;

    for (int i = 0; i < oldCapacity; i++) {
        if (oldSlots[i].key != EmptyKey)
            Insert(map, allocator, oldSlots[i].key, oldSlots[i].value);
    }
    if (external == 0)
        allocator->Free(oldSlots, oldCapacity * sizeof(Slot));
}
#endif
