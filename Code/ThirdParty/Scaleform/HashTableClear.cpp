// Scaleform GHashSetBase::Clear non-deleting table clear (DOL, -O4,s -use_lmw_stmw on).
#ifndef ENTRY_SIZE
#define ENTRY_SIZE 12
#endif

struct HashEntry {
    int nextCached;
    char payload[ENTRY_SIZE - 4];
};

struct HashTable {
    unsigned int entryCount;
    unsigned int sizeMask;
    HashEntry entries[1];
};

struct HashSet {
    HashTable* table;
};

extern "C" {
void GFree(void* ptr);
#ifdef ELEM_DTOR2
void ElemDtor2(void* elem, int mode);
#elif defined(ELEM_DTOR1)
void ElemDtor1(void* elem);
#elif defined(ELEM_PAIR)
void* ElemFnA(void* elem);
void ElemFnB(void* obj);
#endif

void Entry(HashSet* self) {
    if (self->table) {
        for (unsigned int i = 0, mask = self->table->sizeMask; i <= mask; ++i) {
            HashEntry* entry = &self->table->entries[i];
            if (entry->nextCached != -2) {
#ifdef ELEM_DTOR2
                ElemDtor2(entry, -1);
#elif defined(ELEM_DTOR1)
                ElemDtor1(entry);
#elif defined(ELEM_PAIR)
                ElemFnB(ElemFnA(entry));
#endif
            }
        }
        GFree(self->table);
        self->table = 0;
    }
}
}
