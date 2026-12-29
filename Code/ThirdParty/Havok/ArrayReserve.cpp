// Havok hkArray::reserve / reserveAtLeast / setSizeUnchecked (DOL & REL).
struct HkMemRouter;

struct HkMemInstance {
    char pad[0xC];
    HkMemRouter* tempRouter; // +0x0C
    HkMemRouter* router;     // +0x10
};

struct HkArrayBase {
    void* data;
    int size;
    int capAndFlags;

    int Capacity() const { return capAndFlags & 0x3FFFFFFF; }
};

#ifndef ARR_ROUTER
#define ARR_ROUTER router
#endif
#ifndef ARR_OFF
#define ARR_OFF 0
#endif

extern "C" {
HkMemInstance* HkGetMemory();
void HkArrayReserve(HkMemRouter* alloc, HkArrayBase* arr, int n, int elemSize);
}

static inline void ReserveImpl(HkArrayBase* arr, HkMemRouter* alloc, int n) {
    int cap = arr->Capacity();
    if (cap < n) {
#ifdef MODE_EXACT
        HkArrayReserve(alloc, arr, n, ELEM_SIZE);
#elif defined(MODE_SETSIZE)
        int cap2 = cap * 2;
        int req = (n < cap2) ? cap2 : n;
        HkArrayReserve(alloc, arr, req, ELEM_SIZE);
#else
        int cap2 = cap * 2;
        int req = (n < cap2) ? cap2 : n;
        HkArrayReserve(alloc, arr, req, ELEM_SIZE);
#endif
    }
#ifdef MODE_SETSIZE
    arr->size = n;
#endif
}

extern "C" void Entry(char* self, int n) {
    ReserveImpl(reinterpret_cast<HkArrayBase*>(self + ARR_OFF), HkGetMemory()->ARR_ROUTER, n);
}
