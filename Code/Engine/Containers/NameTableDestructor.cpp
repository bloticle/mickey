// Deleting destructor of a chained hash table that may own its string keys.
// Three class levels are inlined, each installing its table and emptying the
// buckets again. The class and method names are provisional.
extern "C" {
void FreeMemory(void*);
void DeleteSized(void*, unsigned size);
extern const void* const ownedKeyTable[];
extern const void* const middleTable[];
extern const void* const baseTable[];
}

struct TableNode {
    TableNode* next;
    char* key;
    void* value;
};

class NameTable {
public:
    virtual void Destroy();

    virtual void SetItem(TableNode* node, char* key, void* value);
    virtual void ClearItem(TableNode* node);
    virtual TableNode* NewItem();
    virtual void DeleteItem(TableNode* node);

    unsigned bucketCount;
    TableNode** buckets;
    unsigned count;
    bool ownsKeys;

    void SetTable(const void* const* table) { *(const void* const**)this = table; }

    void RemoveAll()
    {
        for (unsigned i = 0; i < bucketCount; ++i) {
            while (buckets[i]) {
                TableNode* node = buckets[i];
                buckets[i] = buckets[i]->next;
                ClearItem(node);
                DeleteItem(node);
            }
        }
        count = 0;
    }


};

inline void DestroyBase(NameTable* self)
{
    if (self) {
        self->SetTable(baseTable);
        self->RemoveAll();
        FreeMemory(self->buckets);
    }
}

inline void DestroyMiddle(NameTable* self)
{
    if (self) {
        self->SetTable(middleTable);
        self->RemoveAll();
        DestroyBase(self);
    }
}

extern "C" NameTable* DestroyNameTable(NameTable* self, short deleting)
{
    if (self) {
        self->SetTable(ownedKeyTable);
        if (self->ownsKeys) {
            for (unsigned i = 0; i < self->bucketCount; ++i) {
                TableNode* node = self->buckets[i];
                while (node) {
                    TableNode* current = node;
                    node = node->next;
                    FreeMemory(current->key);
                }
            }
        }
        DestroyMiddle(self);
        if (deleting > 0)
            DeleteSized(self, sizeof(NameTable));
    }
    return self;
}
