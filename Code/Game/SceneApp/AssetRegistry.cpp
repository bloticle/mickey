#include "Name.h"

struct Asset {
    virtual ~Asset();
};
typedef Asset* (*AssetFactory)(void*);
typedef void (*AssetDestructor)(Asset*);

template<class T>
struct RegistryMap {
    struct Entry {
        Entry* next;
        Name key;
        T value;
    };
    virtual ~RegistryMap();
    virtual Entry* Allocate() = 0;
    unsigned bucketCount;
    Entry** buckets;
    unsigned count;
};

typedef RegistryMap<Asset*> Assets;
typedef RegistryMap<AssetFactory> Factories;
typedef RegistryMap<AssetDestructor> Destructors;
struct AssetRegistry {
    char unknown00[8];
    Factories* factories;
    Assets* instances;
    Destructors* destructors;
};

extern "C" {
void SetFactory(Factories*, const Name&, AssetFactory);
void SetDestructor(Destructors*, const Name&, AssetDestructor);
unsigned Hash(Assets*, const Name&);
bool Equal(Assets*, const Name&, const Name&);
void ClearEntry(Assets*, Assets::Entry*);
void SetEntry(Assets*, Assets::Entry*, const Name&, Asset*);

#ifdef DestroyAsset
void DestroyAsset(Asset* asset) {
    delete asset;
}
#endif


inline void SetInstance(Assets* map, const Name& key, Asset* value) {
    unsigned bucket = Hash(map, key);
    Assets::Entry* entry = map->buckets[bucket];
    while (entry) {
        if (Equal(map, key, entry->key)) {
            ClearEntry(map, entry);
            SetEntry(map, entry, key, value);
            return;
        }
        entry = entry->next;
    }
    entry = map->Allocate();
    SetEntry(map, entry, key, value);
    entry->next = map->buckets[bucket];
    map->buckets[bucket] = entry;
    ++map->count;
}

#ifdef RANGE_RegisterAsset
void RegisterAsset(AssetRegistry* self, const Name& key, AssetFactory create,
                   AssetDestructor destroy, void* context) {
    if (create) {
        SetFactory(self->factories, key, create);
        SetDestructor(self->destructors, key, destroy);
        Assets* map = self->instances;
        Asset* old = 0;
        unsigned bucket = reinterpret_cast<const unsigned&>(key) % map->bucketCount;
        for (Assets::Entry* entry = map->buckets[bucket]; entry; entry = entry->next) {
            if (key.text == entry->key.text) {
                old = entry->value;
                break;
            }
        }
        if (old) {
            SetInstance(map, key, 0);
            delete old;
        }
        SetInstance(self->instances, key, create(context));
    }
}
#endif
}
