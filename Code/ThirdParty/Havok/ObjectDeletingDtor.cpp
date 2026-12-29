// Havok deleting destructor (hkReferencedObject / hkMemory) supporting up to 8 mixed members:
// hkArrayBase (with Capacity() const reload), hkRefPtr release, and member destructors.
struct HkMemRouter {
    virtual void Pad00() = 0; // +0x08
    virtual void Pad04() = 0; // +0x0C
    virtual void Deallocate(void* ptr, int size) = 0; // +0x10
    virtual void Pad14() = 0; // +0x14
    virtual void BufFree(void* ptr, int count, int elemSize) = 0; // +0x18
};

struct HkMemInstance {
    char pad[0xC];
    HkMemRouter* tempRouter; // +0x0C
    HkMemRouter* router;     // +0x10
};

#ifndef ARR_ROUTER
#define ARR_ROUTER router
#endif

struct HkArrayBase {
    void* data;
    int size;
    int capAndFlags;

    int Capacity() const { return capAndFlags & 0x3FFFFFFF; }

    inline void ClearAndDeallocate(HkMemRouter* a, int elemSize) {
        size = 0;
        if ((capAndFlags & 0x80000000) == 0) {
            a->BufFree(data, Capacity(), elemSize);
        }
        data = 0;
        capAndFlags = 0x80000000;
    }
};

extern "C" {
HkMemInstance* HkGetMemory();
#ifdef HAS_VTABLE
extern const void* gVtable;
#endif
#ifdef HAS_PRECALL
void PreCall(void* self);
#endif
#ifdef HAS_BASE
void BaseDtor(void* self, int mode);
#endif
#ifdef UNIQ_FN1_0
void UNIQ_FN1_0(void*);
#endif
#ifdef UNIQ_FN1_1
void UNIQ_FN1_1(void*);
#endif
#ifdef UNIQ_FN1_2
void UNIQ_FN1_2(void*);
#endif
#ifdef UNIQ_FN1_3
void UNIQ_FN1_3(void*);
#endif
#ifdef UNIQ_FN2_0
void UNIQ_FN2_0(void*, int);
#endif
#ifdef UNIQ_FN2_1
void UNIQ_FN2_1(void*, int);
#endif
#ifdef UNIQ_FN2_2
void UNIQ_FN2_2(void*, int);
#endif
#ifdef UNIQ_FN2_3
void UNIQ_FN2_3(void*, int);
#endif
}

#define DestroyArrayAt(P, ESZ) \
    do { \
        HkArrayBase* _arr = reinterpret_cast<HkArrayBase*>(P); \
        if (_arr) { \
            _arr->ClearAndDeallocate(HkGetMemory()->ARR_ROUTER, (ESZ)); \
        } \
    } while (0)

extern "C" void* Entry(char* self, int mode) {
    if (self) {
#ifdef HAS_DOUBLE_IF
        if (self) {
#endif
#ifdef HAS_VTABLE
        *reinterpret_cast<const void**>(self) = &gVtable;
#endif
#ifdef HAS_PRECALL
        PreCall(self);
#endif
#ifdef S0_ARRAY
        DestroyArrayAt(self + S0_ARRAY, A0_ESZ);
#elif defined(S0_UARRAY)
        reinterpret_cast<HkArrayBase*>(self + S0_UARRAY)->ClearAndDeallocate(HkGetMemory()->ARR_ROUTER, A0_ESZ);
#elif defined(S0_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S0_FREE); if (_p) D0_FN1(_p); }
#elif defined(S0_UFREE)
        D0_FN1(*reinterpret_cast<void**>(self + S0_UFREE));
#elif defined(S0_CALL1)
        if (self + S0_CALL1) D0_FN1(self + S0_CALL1);
#elif defined(S0_UCALL1)
        D0_FN1(self + S0_UCALL1);
#elif defined(S0_CALL2)
        if (self + S0_CALL2) D0_FN2(self + S0_CALL2, D0_ARG2);
#elif defined(S0_UCALL2)
        D0_FN2(self + S0_UCALL2, D0_ARG2);
#endif
#ifdef S1_ARRAY
        DestroyArrayAt(self + S1_ARRAY, A1_ESZ);
#elif defined(S1_UARRAY)
        reinterpret_cast<HkArrayBase*>(self + S1_UARRAY)->ClearAndDeallocate(HkGetMemory()->ARR_ROUTER, A1_ESZ);
#elif defined(S1_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S1_FREE); if (_p) D1_FN1(_p); }
#elif defined(S1_UFREE)
        D1_FN1(*reinterpret_cast<void**>(self + S1_UFREE));
#elif defined(S1_CALL1)
        if (self + S1_CALL1) D1_FN1(self + S1_CALL1);
#elif defined(S1_UCALL1)
        D1_FN1(self + S1_UCALL1);
#elif defined(S1_CALL2)
        if (self + S1_CALL2) D1_FN2(self + S1_CALL2, D1_ARG2);
#elif defined(S1_UCALL2)
        D1_FN2(self + S1_UCALL2, D1_ARG2);
#endif
#ifdef S2_ARRAY
        DestroyArrayAt(self + S2_ARRAY, A2_ESZ);
#elif defined(S2_UARRAY)
        reinterpret_cast<HkArrayBase*>(self + S2_UARRAY)->ClearAndDeallocate(HkGetMemory()->ARR_ROUTER, A2_ESZ);
#elif defined(S2_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S2_FREE); if (_p) D2_FN1(_p); }
#elif defined(S2_UFREE)
        D2_FN1(*reinterpret_cast<void**>(self + S2_UFREE));
#elif defined(S2_CALL1)
        if (self + S2_CALL1) D2_FN1(self + S2_CALL1);
#elif defined(S2_UCALL1)
        D2_FN1(self + S2_UCALL1);
#elif defined(S2_CALL2)
        if (self + S2_CALL2) D2_FN2(self + S2_CALL2, D2_ARG2);
#elif defined(S2_UCALL2)
        D2_FN2(self + S2_UCALL2, D2_ARG2);
#endif
#ifdef S3_ARRAY
        DestroyArrayAt(self + S3_ARRAY, A3_ESZ);
#elif defined(S3_UARRAY)
        reinterpret_cast<HkArrayBase*>(self + S3_UARRAY)->ClearAndDeallocate(HkGetMemory()->ARR_ROUTER, A3_ESZ);
#elif defined(S3_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S3_FREE); if (_p) D3_FN1(_p); }
#elif defined(S3_UFREE)
        D3_FN1(*reinterpret_cast<void**>(self + S3_UFREE));
#elif defined(S3_CALL1)
        if (self + S3_CALL1) D3_FN1(self + S3_CALL1);
#elif defined(S3_UCALL1)
        D3_FN1(self + S3_UCALL1);
#elif defined(S3_CALL2)
        if (self + S3_CALL2) D3_FN2(self + S3_CALL2, D3_ARG2);
#elif defined(S3_UCALL2)
        D3_FN2(self + S3_UCALL2, D3_ARG2);
#endif
#ifdef S4_ARRAY
        DestroyArrayAt(self + S4_ARRAY, A4_ESZ);
#elif defined(S4_UARRAY)
        reinterpret_cast<HkArrayBase*>(self + S4_UARRAY)->ClearAndDeallocate(HkGetMemory()->router, A4_ESZ);
#elif defined(S4_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S4_FREE); if (_p) D4_FN1(_p); }
#elif defined(S4_CALL1)
        if (self + S4_CALL1) D4_FN1(self + S4_CALL1);
#elif defined(S4_CALL2)
        if (self + S4_CALL2) D4_FN2(self + S4_CALL2, D4_ARG2);
#elif defined(S4_UCALL2)
        D4_FN2(self + S4_UCALL2, D4_ARG2);
#endif
#ifdef S5_ARRAY
        DestroyArrayAt(self + S5_ARRAY, A5_ESZ);
#elif defined(S5_UARRAY)
        reinterpret_cast<HkArrayBase*>(self + S5_UARRAY)->ClearAndDeallocate(HkGetMemory()->router, A5_ESZ);
#elif defined(S5_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S5_FREE); if (_p) D5_FN1(_p); }
#elif defined(S5_CALL1)
        if (self + S5_CALL1) D5_FN1(self + S5_CALL1);
#elif defined(S5_CALL2)
        if (self + S5_CALL2) D5_FN2(self + S5_CALL2, D5_ARG2);
#elif defined(S5_UCALL2)
        D5_FN2(self + S5_UCALL2, D5_ARG2);
#endif
#ifdef S6_ARRAY
        DestroyArrayAt(self + S6_ARRAY, A6_ESZ);
#elif defined(S6_UARRAY)
        reinterpret_cast<HkArrayBase*>(self + S6_UARRAY)->ClearAndDeallocate(HkGetMemory()->router, A6_ESZ);
#elif defined(S6_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S6_FREE); if (_p) D6_FN1(_p); }
#elif defined(S6_CALL1)
        if (self + S6_CALL1) D6_FN1(self + S6_CALL1);
#elif defined(S6_CALL2)
        if (self + S6_CALL2) D6_FN2(self + S6_CALL2, D6_ARG2);
#elif defined(S6_UCALL2)
        D6_FN2(self + S6_UCALL2, D6_ARG2);
#endif
#ifdef S7_ARRAY
        DestroyArrayAt(self + S7_ARRAY, A7_ESZ);
#elif defined(S7_UARRAY)
        reinterpret_cast<HkArrayBase*>(self + S7_UARRAY)->ClearAndDeallocate(HkGetMemory()->router, A7_ESZ);
#elif defined(S7_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S7_FREE); if (_p) D7_FN1(_p); }
#elif defined(S7_CALL1)
        if (self + S7_CALL1) D7_FN1(self + S7_CALL1);
#elif defined(S7_CALL2)
        if (self + S7_CALL2) D7_FN2(self + S7_CALL2, D7_ARG2);
#elif defined(S7_UCALL2)
        D7_FN2(self + S7_UCALL2, D7_ARG2);
#endif
#ifdef HAS_BASE
        BaseDtor(self, 0);
#endif
#ifdef HAS_DOUBLE_IF
        }
#endif
        if (mode > 0) {
#ifdef OBJ_SIZE
            if (self) {
                HkGetMemory()->router->Deallocate(self, OBJ_SIZE);
            }
#else
            HkGetMemory()->router->Deallocate(self, *reinterpret_cast<unsigned short*>(self + 4));
#endif
        }
    }
    return self;
}
