// Chained hash maps with virtual node hooks. Each instantiation has a base map
// and a derived map, and both destructors empty the table. The hooks clear and
// then release each node; their exact names are provisional.
#include "NiSystem/NiMemObject.h"

struct MapNode {
    MapNode* next;
    unsigned key;
    void* value;
};

extern "C" {
extern const char derivedMethods[];
extern const char baseMethods[];
void FreeBuckets(MapNode** buckets);
MapNode** AllocateBuckets(unsigned size, unsigned* flags);
void* memset(void*, int, unsigned);
}

struct PointerMap {
    virtual void* Destroy(int mode);
    virtual unsigned BucketFor(unsigned key);
    virtual void ClearNode(MapNode* node);
    virtual MapNode* NewNode();
    virtual void DeleteNode(MapNode* node);

    unsigned bucketCount;
    MapNode** buckets;
    unsigned size;

    void SetMethods(const void* methods) { *reinterpret_cast<const void**>(this) = methods; }

    void RemoveAll() {
        for (unsigned i = 0; i < bucketCount; ++i) {
            while (buckets[i]) {
                MapNode* node = buckets[i];
                buckets[i] = buckets[i]->next;
                ClearNode(node);
                DeleteNode(node);
            }
        }
        size = 0;
    }

    void DestroyBase() {
        if (this) {
            SetMethods(baseMethods);
            RemoveAll();
            FreeBuckets(buckets);
        }
    }
};

extern "C" {
#ifdef CONSTRUCTOR
PointerMap* ConstructMap(PointerMap* map, unsigned bucketCount)
{
    map->SetMethods(baseMethods);
    map->bucketCount = bucketCount;
    map->size = 0;
    unsigned bytes = bucketCount * sizeof(MapNode*);
    unsigned flags = 0;
    map->buckets = AllocateBuckets(bytes, &flags);
    memset(map->buckets, 0, bytes);
    map->SetMethods(derivedMethods);
    return map;
}
#endif

#ifdef DERIVED_DESTRUCTOR
void* DestroyDerivedMap(PointerMap* map, int mode)
{
    if (map) {
        map->SetMethods(derivedMethods);
        map->RemoveAll();
        map->DestroyBase();
        if (mode > 0)
            NiDeleteObject(map, sizeof(PointerMap));
    }
    return map;
}
#endif

#ifdef BASE_DESTRUCTOR
void* DestroyMap(PointerMap* map, int mode)
{
    if (map) {
        map->SetMethods(baseMethods);
        map->RemoveAll();
        FreeBuckets(map->buckets);
        if (mode > 0)
            NiDeleteObject(map, sizeof(PointerMap));
    }
    return map;
}
#endif
}
