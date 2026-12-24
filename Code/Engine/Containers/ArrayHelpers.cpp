// Small array, map and table operations that retail compiled for several element types.
// One body per define. Element types are unknown, so only sizes and offsets are given.
extern "C" {
struct Tag {
    unsigned value;
};

#ifdef SetSizeAndClear
struct ByteArray {
    char* data;
    unsigned size;
};
void ResizeArray(ByteArray* self, ByteArray* owner, unsigned size);
void ClearMemory(char* data, unsigned size);

void SetSizeAndClear(ByteArray* self, unsigned size)
{
    unsigned previous = self->size;
    ResizeArray(self, self, size);
    if (size > previous)
        ClearMemory(self->data + previous, size - previous);
}
#endif

#ifdef ProcessRecords
struct Record {
    int values[4];
};
void ProcessRecord(void* self, Record* record);

void ProcessRecords(void* self, Record* records, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
        ProcessRecord(self, &records[i]);
}
#endif

#ifdef ClearEntryTable
struct TableEntry {
    int next; // -2 marks an unused entry
    int hash;
    int value[3];
};
struct TableHeader {
    int count;
    unsigned mask;
    TableEntry entries[1];
};
struct EntryTable {
    TableHeader* header;
};
void DestroyValue(void* value, int release);
void FreeTable(void* header);

void ClearEntryTable(EntryTable* self)
{
    if (self->header != 0) {
        unsigned i;
        unsigned mask = self->header->mask;
        for (i = 0; i <= mask; ++i) {
            TableEntry* entry = &self->header->entries[i];
            if (entry->next != -2) {
                DestroyValue(entry->value, -1);
                entry->next = -2;
            }
        }
        FreeTable(self->header);
        self->header = 0;
    }
}
#endif

#ifdef PushRecord
struct Record {
    int values[10];
};
struct RecordArray {
    Record* data;
    unsigned size;
};
void ResizeRecords(RecordArray* self, RecordArray* owner, unsigned size);
void ConstructRecord(void* storage, const Record* source);

void PushRecord(RecordArray* self, const Record* value)
{
    ResizeRecords(self, self, self->size + 1);
    Record* slot = &self->data[self->size] - 1;
    if (slot != 0)
        ConstructRecord(slot, value);
}
#endif

#ifdef RemoveItemAt
struct ItemArray {
    int* data;
    unsigned size;
};
void ResizeItems(ItemArray* self, unsigned size);
void DestroyItem(int* item, int release);
void* memcpy(void* target, const void* source, unsigned long size);

void RemoveItemAt(ItemArray* self, unsigned index)
{
    if (self->size == 1) {
        ResizeItems(self, 0);
    } else {
        DestroyItem(&self->data[index], -1);
        memcpy(&self->data[index], &self->data[index] + 1, (self->size - 1 - index) * 4);
        --self->size;
    }
}
#endif

#ifdef CurrentPageItem
struct PageItem {
    int values[3];
};
struct PagedArray {
    unsigned count;
    unsigned pageCount;
    int unknown08;
    PageItem** pages;
};
void AddPage(PagedArray* self, unsigned page);

PageItem* CurrentPageItem(PagedArray* self)
{
    unsigned page = self->count >> 6;
    if (page >= self->pageCount)
        AddPage(self, page);
    return &self->pages[page][self->count & 63];
}
#endif

#ifdef ReallocateElements
void* ReallocateBytes(void* storage, unsigned bytes, const Tag& tag);

void* ReallocateElements(void*, void* storage, unsigned, unsigned count, const Tag* tag)
{
    Tag copy = *tag;
    return ReallocateBytes(storage, count * ELEMENT_SIZE, copy);
}
#endif

#ifdef SetArrayItem
struct CountedArray {
    const void* dispatch;
    int* items;
    unsigned short capacity;
    unsigned short size;
    unsigned short used; // number of nonzero items
};

void SetArrayItem(CountedArray* self, unsigned index, const int* value)
{
    unsigned short slot = index;
    if (slot >= self->size) {
        self->size = slot + 1;
        if (*value != 0)
            ++self->used;
    } else if (*value != 0) {
        if (self->items[slot] == 0)
            ++self->used;
    } else if (self->items[slot] != 0) {
        --self->used;
    }
    self->items[slot] = *value;
}
#endif

#ifdef PushHeapItem
struct Heap;
struct HeapArray {
    int* data;
    int size;
    int capacityAndFlags;
};
struct MemoryRouter {
    int unknown0[4];
    Heap* heap;
};
MemoryRouter* GetMemoryRouter();
void ReserveMore(Heap* heap, HeapArray* self, int elementSize);

void PushHeapItem(HeapArray* self, const int* value)
{
    Heap* heap = GetMemoryRouter()->heap;
    if (self->size == (self->capacityAndFlags & 0x3fffffff))
        ReserveMore(heap, self, 4);
    self->data[self->size] = *value;
    self->size++;
}
#endif

#ifdef DestroyElementRange
struct Element {
    int values[3];
};
void DestroyElement(Element* element, int release);

void DestroyElementRange(void*, Element* element, int count)
{
    for (int i = 0; i < count; ++i)
        DestroyElement(&element[i], -1);
}
#endif

#ifdef UpdateParts
struct Part {
    char unknown00[0x98];
};
struct PartOwner {
    char unknown00[0xdc];
    Part* parts;
    unsigned count;
};
void UpdatePart(Part* part);

void UpdateParts(PartOwner* self)
{
    for (unsigned i = 0; i < self->count; ++i)
        UpdatePart(&self->parts[i]);
}
#endif

#ifdef GrowLargeArray
struct ArrayAllocator {
    char unused;
    ArrayAllocator() : unused(0) {}
};
struct LargeElement {
    int values[8];
};
struct LargeArray {
    LargeElement* data;
    unsigned short size;
    unsigned short capacity;
};
LargeElement* MoveLarge(const ArrayAllocator& allocator, LargeElement* old, unsigned used, unsigned capacity, const Tag& tag);
LargeElement* AllocateLarge(const ArrayAllocator& allocator, unsigned bytes, const Tag& tag);

void GrowLargeArray(LargeArray* self, int extra)
{
    if (extra > 0) {
        unsigned short capacity = self->capacity + (unsigned short)extra;
        if (self->data != 0) {
            Tag tag = {0};
            self->data = MoveLarge(ArrayAllocator(), self->data, self->size, capacity, tag);
        } else {
            Tag tag = {0};
            self->data = AllocateLarge(ArrayAllocator(), capacity * sizeof(LargeElement), tag);
        }
        self->capacity = capacity;
    }
}
#endif

#ifdef FindMapValue
struct MapNode {
    MapNode* next;
    unsigned key;
    int value;
};
struct ChainedMap {
    const void* dispatch;
    unsigned bucketCount;
    MapNode** buckets;
};

inline unsigned HashKey(const ChainedMap* self, unsigned key)
{
    return key % self->bucketCount;
}

bool FindMapValue(const ChainedMap* self, const unsigned& key, int* value)
{
    MapNode* node = self->buckets[HashKey(self, key)];
    while (node != 0) {
        if (key == node->key) {
            *value = node->value;
            return true;
        }
        node = node->next;
    }
    return false;
}
#endif

#ifdef FindEntryValue
char* FindEntry(void* self);

char* FindEntryValue(void* self)
{
    char* entry = FindEntry(self);
    return entry != 0 ? entry + 8 : 0;
}
#endif

#ifdef FindTableEntry
// The table header is followed by fixed-size entries.
struct TableOwner {
    char* table;
};
int FindEntryIndex(TableOwner* self);

char* FindTableEntry(TableOwner* self)
{
    int index = FindEntryIndex(self);
    if (index >= 0)
        return self->table + index * ENTRY_SIZE + ENTRY_OFFSET;
    return 0;
}
#endif
}
