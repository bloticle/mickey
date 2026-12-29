// Scaleform GArrayDataBase::Reserve (DOL, -O4,s -use_lmw_stmw on).
#ifndef ELEM_SIZE
#define ELEM_SIZE 16
#endif
#ifndef GRANULARITY
#define GRANULARITY 4
#endif
#ifndef STAT_ID
#define STAT_ID 2
#endif

struct GArrayBase {
    void* data;
    unsigned int size;
    unsigned int capacity;
};

extern "C" {
#ifndef USE_HEAP_ARG
extern void* gGlobalHeap;
#endif
void GFree(void* ptr);
void* GRealloc(void* ptr, unsigned int bytes);
void* GAlloc(const void* heap, unsigned int bytes, int* statId);

void Entry(GArrayBase* self, const void* pHeap, unsigned int newCapacity) {
    if (newCapacity == 0) {
        if (self->data) {
            GFree(self->data);
            self->data = 0;
        }
        self->capacity = 0;
    } else {
        unsigned int newCap = (newCapacity + (GRANULARITY - 1)) & ~(GRANULARITY - 1);
        if (self->data) {
            self->data = GRealloc(self->data, newCap * ELEM_SIZE);
        } else {
            int statId = STAT_ID;
#ifdef USE_HEAP_ARG
            self->data = GAlloc(pHeap, newCap * ELEM_SIZE, &statId);
#else
            self->data = GAlloc(gGlobalHeap, newCap * ELEM_SIZE, &statId);
#endif
        }
        self->capacity = newCap;
    }
}
}
