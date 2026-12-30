#include "MemoryRouter.h"

struct Elem {
    char data[ELEM_SIZE];
};

struct HkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;
};

#if ARR_OFF > 0
struct HostObj {
    char pad[ARR_OFF];
    HkArrayBase arr;
};
#define GET_ARR(self) (&(self)->arr)
#define HOST_T HostObj
#else
#define GET_ARR(self) (self)
#define HOST_T HkArrayBase
#endif

extern "C" {
void HkReserveMore(HkAllocator* alloc, void* arr, int elemSize);
}

static inline void EnsureSpace(HkArrayBase* arr, HkAllocator* alloc) {
    if (arr->m_size == (arr->m_capacityAndFlags & 0x3FFFFFFF)) {
        HkReserveMore(alloc, arr, ELEM_SIZE);
    }
}

#ifdef MODE_EXPAND_ONE
extern "C" Elem* Entry(HOST_T* self) {
    EnsureSpace(GET_ARR(self), HkGetMemory()->ARR_ROUTER);
    return &GET_ARR(self)->m_data[GET_ARR(self)->m_size++];
}
#elif defined(MODE_PUSH_U16)
extern "C" void Entry(HOST_T* self, unsigned short val) {
    EnsureSpace(GET_ARR(self), HkGetMemory()->ARR_ROUTER);
    reinterpret_cast<unsigned short*>(GET_ARR(self)->m_data)[GET_ARR(self)->m_size] = val;
    GET_ARR(self)->m_size++;
}
#elif defined(MODE_PUSH_PAIR)
struct Pair32 {
    unsigned int a;
    unsigned int b;
};
extern "C" void Entry(HOST_T* self, unsigned int a, unsigned int b) {
    EnsureSpace(GET_ARR(self), HkGetMemory()->ARR_ROUTER);
    Pair32* dst = reinterpret_cast<Pair32*>(&GET_ARR(self)->m_data[GET_ARR(self)->m_size++]);
    dst->a = a;
    dst->b = b;
}
#endif
