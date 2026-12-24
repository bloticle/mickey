// Short container and callback helpers that repeat per element type.
extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);

#ifdef COMPARE_KEYS
struct Key {
    unsigned short type;
    unsigned part[2];

    bool operator==(const Key& other) const
    {
        return type == other.type && part[0] == other.part[0] && part[1] == other.part[1];
    }
};
struct Position {
    Key owner;
    int unknown0c;
    int index;
};

bool IsSamePosition(const Position* a, const Position* b)
{
    if (a->owner == b->owner)
        return a->index == b->index;
    return false;
}
#endif

#ifdef CONSTRUCT_LIST
struct Allocator {
    Allocator() {}
};
struct AllocationFlags {
    unsigned value;
    AllocationFlags(unsigned flags) : value(flags) {}
};
struct ListNode {
    int value;
    ListNode* next;
    ListNode* previous;
    ListNode(const int& item) : value(item), next(0), previous(0) {}
};
struct List {
    ListNode* first;
    ListNode* last;
};
void* AllocateNode(const Allocator& allocator, unsigned size, const AllocationFlags& flags);
inline void* operator new(unsigned long size, const Allocator& allocator)
{
    return AllocateNode(allocator, size, 0);
}

void ConstructList(List* self, const int& value)
{
    ListNode* node = new (Allocator()) ListNode(value);
    self->first = node;
    self->last = node;
}
#endif

#ifdef SWAP_CALLBACK
typedef void (*Callback)();
extern Callback currentCallback;

Callback SwapCallback(Callback callback)
{
    Callback previous = currentCallback;
    int enabled = OSDisableInterrupts();
    currentCallback = callback;
    OSRestoreInterrupts(enabled);
    return previous;
}
#endif

#ifdef STOP_IF_ACTIVE
struct Behaviour {
    char unknown0[0x20];
    unsigned char unknownBits : 4;
    unsigned char locked : 1;
};
bool IsActive(Behaviour* self);
void SetActive(Behaviour* self, int active);

void StopIfActive(Behaviour* self)
{
    if (IsActive(self) && !self->locked)
        SetActive(self, 0);
}
#endif

#ifdef APPEND_TEXT
unsigned strlen(const char* text);
void AppendBytes(void* buffer, const char* text, unsigned length);

void AppendText(void* buffer, const char* text)
{
    AppendBytes(buffer, text, text != 0 ? strlen(text) : 0);
}
#endif

#ifdef NEXT_IN_MAP
struct MapNode {
    MapNode* next;
    unsigned key;
    void* value;
};
struct Map {
    const void* dispatch;
    unsigned bucketCount;
    MapNode** buckets;
};

void NextInMap(const Map* map, MapNode*& position, unsigned& key, void*& value)
{
    MapNode* node = position;
    key = node->key;
    value = node->value;
    if (node->next != 0) {
        position = node->next;
        return;
    }
    unsigned i = node->key % map->bucketCount;
    for (i++; i < map->bucketCount; i++) {
        MapNode* first = map->buckets[i];
        if (first != 0) {
            position = first;
            return;
        }
    }
    position = 0;
}
#endif

#ifdef REALLOCATE_ITEMS
// The copy constructor makes the compiler pass these flags through a hidden pointer.
struct AllocationFlags {
    unsigned value;
    AllocationFlags(const AllocationFlags& other) : value(other.value) {}
};
void* Reallocate(void* items, unsigned bytes, AllocationFlags flags);

void* ReallocateItems(void* allocator, void* items, unsigned oldSize, unsigned count, AllocationFlags flags)
{
    return Reallocate(items, count * 12, flags);
}
#endif

#ifdef PROCESS_RANGE
struct Item {
    char unknown[0x40];
};
void ProcessItem(void* self, Item* item);

void ProcessRange(void* self, Item* items, unsigned count)
{
    for (unsigned i = 0; i < count; i++)
        ProcessItem(self, &items[i]);
}
#endif
}
