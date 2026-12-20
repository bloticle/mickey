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

extern "C" {
#ifdef CONSTRUCT_ACCESSORS
extern const char descriptorTable[];
const void* Read(Accessors*, Storage*);
void Write(Accessors*, Storage*, const void*);
#ifdef COLLECTION
void WriteItem(Accessors*, Storage*, const void*, unsigned);
typedef CollectionAccessors Descriptor;
#else
typedef Accessors Descriptor;
#endif

Descriptor* ConstructDescriptor(Descriptor* self) {
    self->fields[0].text = emptyName;
    self->fields[1].text = emptyName;
    self->fields[2].text = emptyName;
    self->fields[3].text = emptyName;
    self->externalAsset = false;
#ifdef BASE_COLLECTION
    self->dispatch = descriptorTable;
#endif
#ifdef COLLECTION
    self->writeItem = WriteItem;
#endif
    self->write = Write;
    self->read = Read;
#ifndef BASE_COLLECTION
    self->dispatch = descriptorTable;
#endif
    return self;
}
#endif

#ifdef STORAGE_ACCESSORS
const void* ReadStorage(Storage*);
void WriteStorage(Storage*, const void*);

const void* Read(Accessors*, Storage* storage) {
    return ReadStorage(storage);
}

void Write(Accessors*, Storage* storage, const void* value) {
    WriteStorage(storage, value);
}

#ifdef COLLECTION
struct Position { float x, y, z; };
typedef ELEMENT_TYPE Element;
struct Items { Element* data; };
Items* GetItems(Storage*);
#ifdef NAME_ITEMS
Name* NameAt(Items*, unsigned);
void StoreName(Name*, const Name&);
#endif

void WriteItem(Accessors*, Storage* storage, const void* value, unsigned index) {
    Items* items = GetItems(storage);
    const Element* source = static_cast<const Element*>(value);
#ifdef NAME_ITEMS
    StoreName(NameAt(items, index), *source);
#else
    items->data[static_cast<unsigned short>(index)] = *source;
#endif
}
#endif
#endif
}
