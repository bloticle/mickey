// Chained hash map whose items come from a free list; keys and values are interned names or records that own names.
// Item: value (0x0), key (0x4), next (0xC). Map: hash and equality callbacks, free list, buckets, item block, count.
extern "C" {
struct MapItem {
    void* value;
    int key[2];
    MapItem* next;
};

struct ChainedMap {
    int unknown;
    unsigned int (*hash)(const void* key);
    int (*equal)(const void* item, const void* key);
    MapItem* freeItems;
    MapItem** buckets;
    unsigned short bucketCount;
    MapItem* block;
    int count;
};

#ifdef ALLOCATE_ITEMS
void* AllocateMemory(unsigned int size, const unsigned int* hint);

static inline void* Allocate(unsigned int size)
{
    unsigned int hint = 0;
    return AllocateMemory(size, &hint);
}

// Mode 1 takes all items from one block, any other mode allocates them one by one.
void AllocateItems(ChainedMap* self, int count, unsigned int mode)
{
    if (mode == 1) {
        if (self->freeItems || self->block)
            *(int*)0 = 0;
        self->block = (MapItem*)Allocate(count * sizeof(MapItem));
        for (int i = 0; i < count; i++) {
            MapItem* item = &self->block[i];
            item->next = self->freeItems;
            self->freeItems = item;
        }
    } else {
        int i = 0;
        if (count > 0) {
            for (; i < count; i++) {
                MapItem* item = (MapItem*)Allocate(sizeof(MapItem));
                item->next = self->freeItems;
                self->freeItems = item;
            }
        }
    }
}
#endif

#ifdef REMOVE_ITEM
void DestroyKey(void* key, int deleteFlag);
void DestroyValue(void* value, int deleteFlag);

static inline void DestroyItem(MapItem* item)
{
    if (item) {
        DestroyKey(item->key, -1);
        DestroyValue(&item->value, -1);
    }
}

bool RemoveItem(ChainedMap* self, const void* key)
{
    if (self->bucketCount == 0)
        return false;
    unsigned short index = self->hash(key) % self->bucketCount;
    MapItem* item = self->buckets[index];
    MapItem* previous = 0;
    while (item) {
        if (self->equal(item, key)) {
            if (previous)
                previous->next = item->next;
            else
                self->buckets[index] = item->next;
            item->next = self->freeItems;
            self->freeItems = item;
            DestroyItem(item);
            self->count--;
            return true;
        }
        previous = item;
        item = item->next;
    }
    return false;
}
#endif
}
