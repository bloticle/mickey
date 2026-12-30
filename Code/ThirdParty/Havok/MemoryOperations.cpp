#include "MemoryRouter.h"

#if defined(MODE_LIFO_ALLOC) || defined(MODE_LIFO_CTOR)
inline char* AllocateStack(int count) {
    HkMemoryRouter* m = HkGetMemory();
    int bytes = count * ELEM_SIZE;
    char* p = m->lifoCur;
    m->lifoCur = p + ((bytes + (ALIGN_BYTES - 1)) & ~(ALIGN_BYTES - 1));
    return p;
}
#endif

#ifdef MODE_DEL_DTOR
extern "C" void* Entry(void* self, int mode) {
    if (self) {
        if (mode > 0) {
            if (self) {
                HkGetMemory()->ARR_ROUTER->blockFree(self, OBJ_SIZE);
            }
        }
    }
    return self;
}
#elif defined(MODE_BLOCK_FREE)
extern "C" void Entry(void* p) {
    if (p) {
        HkGetMemory()->ARR_ROUTER->blockFree(p, OBJ_SIZE);
    }
}
#elif defined(MODE_BLOCK_ALLOC)
extern "C" void* Entry(int size) {
    return HkGetMemory()->ARR_ROUTER->blockAlloc(size);
}
#elif defined(MODE_LIFO_ALLOC)
extern "C" char* Entry(int count) {
    return AllocateStack(count);
}
#elif defined(MODE_LIFO_CTOR)
struct LocalBuf {
    char* ptr;
};
extern "C" LocalBuf* Entry(LocalBuf* self, int count) {
    self->ptr = AllocateStack(count);
    return self;
}
#endif
