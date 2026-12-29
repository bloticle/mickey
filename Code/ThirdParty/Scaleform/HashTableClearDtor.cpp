// Scaleform GHashSetBase::Clear() and deleting destructor with non-trivial entry dtor (DOL).
struct HashEntry {
    int nextCached;
    char payload[ENTRY_STRIDE - 4];
};

struct HashTable {
    unsigned int entryCount;
    unsigned int sizeMask;
    HashEntry entries[1];
};

struct HashSet {
    HashTable* table;
};

#ifndef VAL_OFF
#define VAL_OFF 0xC
#endif

extern "C" {
void FreeMem(void* p);
#ifdef ELEM_CALL2
void ElemDtor2(void* p, int mode);
#elif defined(ELEM_PAIR1)
void* ElemFnA(void* p);
void ElemFnB(void* p);
#elif defined(ELEM_CALL1)
void ElemDtor1(void* p);
#endif
}

#define CLEAR_TABLE(self) \
    if ((self)->table) { \
        for (unsigned int i = 0, mask = (self)->table->sizeMask; i <= mask; ++i) { \
            HashEntry* entry = &(self)->table->entries[i]; \
            if (entry->nextCached != -2) { \
                DESTROY_ENTRY(reinterpret_cast<char*>(entry) - 8); \
                entry->nextCached = -2; \
            } \
        } \
        FreeMem((self)->table); \
        (self)->table = 0; \
    }

#ifdef ELEM_CALL2
#ifdef NULL_DEPTH
#if NULL_DEPTH == 3
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { if (_p) { if (_p) { ElemDtor2(_p, -1); } } } } while (0)
#elif NULL_DEPTH == 2
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { if (_p) { ElemDtor2(_p, -1); } } } while (0)
#else
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { ElemDtor2(_p, -1); } } while (0)
#endif
#else
#define DESTROY_ENTRY(entry) ElemDtor2((entry) + VAL_OFF, -1)
#endif
#elif defined(ELEM_PAIR1)
#if NULL_DEPTH == 3
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { if (_p) { if (_p) { ElemFnB(ElemFnA(_p)); } } } } while (0)
#elif NULL_DEPTH == 2
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { if (_p) { ElemFnB(ElemFnA(_p)); } } } while (0)
#else
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { ElemFnB(ElemFnA(_p)); } } while (0)
#endif
#elif defined(ELEM_CALL1)
#ifdef NULL_DEPTH
#if NULL_DEPTH == 3
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { if (_p) { if (_p) { ElemDtor1(_p); } } } } while (0)
#elif NULL_DEPTH == 2
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { if (_p) { ElemDtor1(_p); } } } while (0)
#else
#define DESTROY_ENTRY(entry) do { char* _p = (entry) + VAL_OFF; if (_p) { ElemDtor1(_p); } } while (0)
#endif
#else
#define DESTROY_ENTRY(entry) ElemDtor1((entry) + VAL_OFF)
#endif
#endif

extern "C" {
#ifdef IS_DTOR
HashSet* Entry(HashSet* self, int mode) {
    if (self) {
        CLEAR_TABLE(self);
        if (mode > 0) {
            FreeMem(self);
        }
    }
    return self;
}
#else
void Entry(HashSet* self) {
    CLEAR_TABLE(self);
}
#endif
}
