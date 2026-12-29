// Scaleform GArrayDataBase::Reserve (heap-argument variant, 156 B).
struct AllocHint {
    int type;
};

struct GArrayData {
    void* data;
    unsigned int size;
    unsigned int cap;
};

extern "C" {
void FreeMem(void* p);
void* ReallocMem(void* p, unsigned int bytes);
void* AllocMem(void* heap, unsigned int bytes, const AllocHint* hint);

void Entry(GArrayData* self, void* pHeap, unsigned int newCap) {
    if (newCap == 0) {
        if (self->data) {
            FreeMem(self->data);
            self->data = 0;
        }
        self->cap = 0;
    } else {
        unsigned int aligned = (newCap + 3) & ~3u;
        if (self->data) {
            self->data = ReallocMem(self->data, aligned * ELEM_SIZE);
        } else {
            AllocHint hint;
            hint.type = STAT_ID;
            self->data = AllocMem(pHeap, aligned * ELEM_SIZE, &hint);
        }
        self->cap = aligned;
    }
}
}
