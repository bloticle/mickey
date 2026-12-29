// Scaleform GArrayPaged::AllocatePage pattern.
struct AllocHint {
    int type;
};

struct PagedArray {
    unsigned int size;
    unsigned int numPages;
    unsigned int maxPages;
    void** pages;
};

extern "C" {
void* ReallocMem(void* ptr, unsigned int bytes);
void* AllocMem(void* heap, unsigned int bytes, const AllocHint* hint);

void Entry(PagedArray* self, unsigned int nb) {
    if (nb >= self->maxPages) {
        if (self->pages) {
            self->pages = static_cast<void**>(ReallocMem(self->pages, (self->maxPages + GROW_INC) * 4));
        } else {
            AllocHint hint;
            hint.type = STAT_ID;
            self->pages = static_cast<void**>(AllocMem(self, GROW_INC * 4, &hint));
        }
        self->maxPages += GROW_INC;
    }
    AllocHint hint;
    hint.type = STAT_ID;
    self->pages[nb] = AllocMem(self, PAGE_BYTES, &hint);
    self->numPages++;
}
}
