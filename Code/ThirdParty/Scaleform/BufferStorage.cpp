// Scaleform buffer reserve-and-clear helper (DOL, -O4,s -use_lmw_stmw on).
struct GBuffer {
    void* data;
    unsigned int size;
    unsigned int cap;
};

#ifndef ELEM_SIZE
#define ELEM_SIZE 1
#endif

extern "C" {
void GFree(void* ptr);
void* GAlloc(const void* heap, unsigned int bytes, int* statId);

static inline void* AllocStat(const void* heap, unsigned int bytes) {
    int statId = STAT_ID;
    return GAlloc(heap, bytes, &statId);
}

void Entry(GBuffer* self, unsigned int req, unsigned int extra) {
    if (req > self->cap) {
        GFree(self->data);
        unsigned int newCap = req + extra;
        self->cap = newCap;
        self->data = newCap ? AllocStat(self, newCap * ELEM_SIZE) : 0;
    }
    self->size = 0;
}
}
