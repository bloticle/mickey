// Construct a chained hash map: allocate and clear the bucket array, then record whether
// the map copies its keys. The two dispatch tables belong to the base and derived classes.
struct AllocationHint {
    unsigned value;
    AllocationHint() : value(0) {}
};

struct BucketMap {
    const void* dispatch;
    unsigned bucketCount;
    void** buckets;
    unsigned entryCount;
    bool copiesKeys;
};

extern "C" {
extern const void* const BaseDispatch[];
extern const void* const MapDispatch[];
void* fn_80500264(unsigned bytes, const AllocationHint& hint);
void* memset(void* destination, int value, unsigned bytes);
}

inline void ConstructBase(BucketMap* map, unsigned bucketCount)
{
    map->dispatch = BaseDispatch;
    map->bucketCount = bucketCount;
    map->entryCount = 0;
    unsigned bytes = bucketCount * sizeof(void*);
    map->buckets = (void**)fn_80500264(bytes, AllocationHint());
    memset(map->buckets, 0, bytes);
}

extern "C" BucketMap* ConstructMap(BucketMap* map, unsigned bucketCount, bool copiesKeys)
{
    ConstructBase(map, bucketCount);
    map->dispatch = MapDispatch;
    map->copiesKeys = copiesKeys;
    return map;
}
