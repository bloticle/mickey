#pragma once

#include "Name.h"

// Each property descriptor carries four interned names and a pair of
// storage accessors. Collection descriptors also support indexed writes.
struct Storage;
struct Accessors;
typedef const void* (*Reader)(Accessors*, Storage*);
typedef void (*Writer)(Accessors*, Storage*, const void*);
typedef void (*ItemWriter)(Accessors*, Storage*, const void*, unsigned);

struct Accessors {
    const void* dispatch;
    Name fields[4];
    bool externalAsset;
    Writer write;
    Reader read;
};
struct CollectionAccessors : Accessors {
    ItemWriter writeItem;
};
