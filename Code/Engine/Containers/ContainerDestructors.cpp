// Deleting destructors of the Gamebryo pointer list and hash map templates.
// One unit per element type; only the vtables, the allocator and the parent destructor differ.
// LIST, MAP, DERIVED_MAP and KEYED_MAP choose the container. The vtable is stored by hand so it can name the retail table.
extern "C" {
void NiDeleteObject(void* object, unsigned int size);
void FreeMemory(void* memory);
extern const char containerVtable[];
extern const char parentVtable[];

struct ListItem {
    ListItem* next;
    ListItem* previous;
    void* element;
};

struct PointerList {
    virtual void NewItem();
    virtual void ReleaseItem();
    virtual void DeleteItem(ListItem* item);

    ListItem* head;
    ListItem* tail;
    unsigned int count;

    void SetVtable(const void* table) { *(const void**)this = table; }
    void RemoveAll()
    {
        ListItem* item = head;
        while (item) {
            ListItem* removed = item;
            item = item->next;
            DeleteItem(removed);
        }
        count = 0;
        head = 0;
        tail = 0;
    }
};

struct MapItem {
    MapItem* next;
    void* key;
    void* value;
};

struct PointerMap {
    virtual void KeyToHashIndex();
    virtual void IsKeysEqual();
    virtual void DeleteItem(MapItem* item);

    unsigned int bucketCount;
    MapItem** buckets;
    unsigned int count;

    void SetVtable(const void* table) { *(const void**)this = table; }
    void RemoveAll()
    {
        for (unsigned int i = 0; i < bucketCount; i++) {
            // Retail loads the bucket again after the test, so the test reads it as a different type.
            while (((int*)buckets)[i]) {
                MapItem* removed = buckets[i];
                buckets[i] = removed->next;
                DeleteItem(removed);
            }
        }
        count = 0;
    }
};

struct StringMap : PointerMap {
    bool ownsKeys;
};

#ifdef LIST
PointerList* DestroyContainer(PointerList* self, int deleteFlag)
{
    if (self) {
        self->SetVtable(containerVtable);
        self->RemoveAll();
        if (deleteFlag > 0)
            NiDeleteObject(self, sizeof(PointerList));
    }
    return self;
}
#endif

#ifdef MAP
PointerMap* DestroyContainer(PointerMap* self, int deleteFlag)
{
    if (self) {
        self->SetVtable(containerVtable);
        self->RemoveAll();
        FreeMemory(self->buckets);
        if (deleteFlag > 0)
            NiDeleteObject(self, sizeof(PointerMap));
    }
    return self;
}
#endif

#ifdef DERIVED_MAP
static inline void DestroyParent(PointerMap* self)
{
    if (self) {
        self->SetVtable(parentVtable);
        self->RemoveAll();
        FreeMemory(self->buckets);
    }
}

PointerMap* DestroyContainer(PointerMap* self, int deleteFlag)
{
    if (self) {
        self->SetVtable(containerVtable);
        self->RemoveAll();
        DestroyParent(self);
        if (deleteFlag > 0)
            NiDeleteObject(self, sizeof(PointerMap));
    }
    return self;
}
#endif

#ifdef KEYED_MAP
PointerMap* DestroyParent(PointerMap* self, int deleteFlag);

static inline void DestroyStringMap(StringMap* self)
{
    if (self) {
        self->SetVtable(containerVtable);
        if (self->ownsKeys) {
            for (unsigned int i = 0; i < self->bucketCount; i++) {
                MapItem* item = self->buckets[i];
                while (item) {
                    MapItem* current = item;
                    item = item->next;
                    FreeMemory(current->key);
                }
            }
        }
        DestroyParent(self, 0);
    }
}

StringMap* DestroyContainer(StringMap* self, int deleteFlag)
{
    if (self) {
        DestroyStringMap(self);
        if (deleteFlag > 0)
            NiDeleteObject(self, sizeof(StringMap));
    }
    return self;
}
#endif
}
