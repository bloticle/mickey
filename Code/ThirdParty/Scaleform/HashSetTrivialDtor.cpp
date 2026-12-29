// Scaleform GHashSetBase trivial-entry deleting destructor (160 B).
struct HashTable {
    unsigned int entryCount;
    unsigned int sizeMask;
};

struct HashSet {
    HashTable* table;
};

extern "C" {
void FreeMem(void* p);

HashSet* Entry(HashSet* self, int mode) {
    if (self) {
        if (self->table) {
            unsigned int mask = self->table->sizeMask;
            for (unsigned int i = 0; i <= mask; ++i) {
                int* cached = reinterpret_cast<int*>(reinterpret_cast<char*>(self->table) + i * ENTRY_STRIDE + 8);
                if (*cached != -2) {
                    *cached = -2;
                }
            }
            FreeMem(self->table);
            self->table = 0;
        }
        if (mode > 0) {
            FreeMem(self);
        }
    }
    return self;
}
}
