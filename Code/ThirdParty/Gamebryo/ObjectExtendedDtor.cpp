// Gamebryo/MouseTrap deleting destructor supporting up to 8 mixed member slots:
// NiPointer<T> release, unconditional/conditional 1-arg and 2-arg member dtors,
// pointer frees, virtual Destroy(1), __destroy_arr, zeroing fields, and singly-linked NiDeleteObject lists.
extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
void NiDeleteObject(void* ptr, unsigned int size);
#ifdef HAS_DESTROY_ARR
void DestroyArr(void* ptr, void (*dtor)(void*, int), unsigned int elemSize, unsigned int count);
#endif
#ifdef INLINED_NIREF_BASE
extern const void* gNiRefVtable;
extern unsigned int gNiRefCount;
#elif !defined(NO_BASE)
void BaseDtor(void* self, int mode);
#endif
#ifdef HAS_VTABLE
extern const void* gVtable;
#endif
#ifdef UNIQ_FN0_0
void UNIQ_FN0_0();
#endif
#ifdef UNIQ_FN0_1
void UNIQ_FN0_1();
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
#ifdef UNIQ_FN1_4
void UNIQ_FN1_4(void*);
#endif
#ifdef UNIQ_FN1_5
void UNIQ_FN1_5(void*);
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
#ifdef UNIQ_FN2_4
void UNIQ_FN2_4(void*, int);
#endif
#ifdef UNIQ_FN2_5
void UNIQ_FN2_5(void*, int);
#endif
}

#ifndef IF_DEPTH
#define IF_DEPTH 1
#endif

#ifndef BASE_ARG
#define BASE_ARG 0
#endif

struct NiRefObject {
    virtual void Pad00() = 0; // +0x08
    virtual void DeleteThis() = 0; // +0x0C
    unsigned int refCount;
};

struct VDeletable {
    virtual void Destroy(int mode) = 0; // +0x08
};

struct NiSmartPtr {
    NiRefObject* ptr;
};

struct PoolNode {
    PoolNode* next;
};

static inline void DestroySmartPtr(NiSmartPtr* p) {
    if (p) {
        NiRefObject* obj = p->ptr;
        if (obj) {
            int enabled = OSDisableInterrupts();
            unsigned int count = --obj->refCount;
            OSRestoreInterrupts(enabled != 0);
            if (count == 0) {
                obj->DeleteThis();
            }
        }
    }
}

static inline void DeleteVirtualPtr(void* p) {
    if (p) {
        static_cast<VDeletable*>(p)->Destroy(1);
    }
}

#define DESTROY_LIST(HEAD_PTR, NODE_SZ) \
    do { \
        PoolNode** _hp = reinterpret_cast<PoolNode**>(HEAD_PTR); \
        while (*_hp) { \
            PoolNode* _cur = *_hp; \
            *_hp = _cur->next; \
            NiDeleteObject(_cur, (NODE_SZ)); \
        } \
    } while (0)

extern "C" void* Entry(char* self, int mode) {
    if (self) {
#if IF_DEPTH >= 2
        if (self) {
#endif
#if IF_DEPTH >= 3
            if (self) {
#endif
#if IF_DEPTH >= 4
                if (self) {
#endif
#ifdef HAS_VTABLE
        *reinterpret_cast<const void**>(self) = &gVtable;
#endif
#ifdef S0_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S0_SMART));
#elif defined(S0_CALL0)
        D0_FN0();
#elif defined(S0_CALL1)
        if (self + S0_CALL1) D0_FN1(self + S0_CALL1);
#elif defined(S0_UCALL1)
        D0_FN1(self + S0_UCALL1);
#elif defined(S0_CALL2)
        if (self + S0_CALL2) D0_FN2(self + S0_CALL2, D0_ARG2);
#elif defined(S0_UCALL2)
        D0_FN2(self + S0_UCALL2, D0_ARG2);
#elif defined(S0_FREE1)
        { void* _p = *reinterpret_cast<void**>(self + S0_FREE1); if (_p) D0_FN1(_p); }
#elif defined(S0_UFREE1)
        D0_FN1(*reinterpret_cast<void**>(self + S0_UFREE1));
#elif defined(S0_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S0_FREE2); if (_p) D0_FN2(_p, D0_ARG2); }
#elif defined(S0_UFREE2)
        D0_FN2(*reinterpret_cast<void**>(self + S0_UFREE2), D0_ARG2);
#elif defined(S0_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S0_VDEL));
#elif defined(S0_LIST)
        DESTROY_LIST(self + S0_LIST, D0_NSZ);
#elif defined(S0_ZERO)
        *reinterpret_cast<unsigned int*>(self + S0_ZERO) = 0;
#elif defined(S0_DARR)
        DestroyArr(self + S0_DARR, D0_FN2, D0_ESZ, D0_CNT);
#endif
#ifdef S1_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S1_SMART));
#elif defined(S1_CALL0)
        D1_FN0();
#elif defined(S1_CALL1)
        if (self + S1_CALL1) D1_FN1(self + S1_CALL1);
#elif defined(S1_UCALL1)
        D1_FN1(self + S1_UCALL1);
#elif defined(S1_CALL2)
        if (self + S1_CALL2) D1_FN2(self + S1_CALL2, D1_ARG2);
#elif defined(S1_UCALL2)
        D1_FN2(self + S1_UCALL2, D1_ARG2);
#elif defined(S1_FREE1)
        { void* _p = *reinterpret_cast<void**>(self + S1_FREE1); if (_p) D1_FN1(_p); }
#elif defined(S1_UFREE1)
        D1_FN1(*reinterpret_cast<void**>(self + S1_UFREE1));
#elif defined(S1_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S1_FREE2); if (_p) D1_FN2(_p, D1_ARG2); }
#elif defined(S1_UFREE2)
        D1_FN2(*reinterpret_cast<void**>(self + S1_UFREE2), D1_ARG2);
#elif defined(S1_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S1_VDEL));
#elif defined(S1_LIST)
        DESTROY_LIST(self + S1_LIST, D1_NSZ);
#elif defined(S1_ZERO)
        *reinterpret_cast<unsigned int*>(self + S1_ZERO) = 0;
#elif defined(S1_DARR)
        DestroyArr(self + S1_DARR, D1_FN2, D1_ESZ, D1_CNT);
#endif
#ifdef S2_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S2_SMART));
#elif defined(S2_CALL0)
        D2_FN0();
#elif defined(S2_CALL1)
        if (self + S2_CALL1) D2_FN1(self + S2_CALL1);
#elif defined(S2_UCALL1)
        D2_FN1(self + S2_UCALL1);
#elif defined(S2_CALL2)
        if (self + S2_CALL2) D2_FN2(self + S2_CALL2, D2_ARG2);
#elif defined(S2_UCALL2)
        D2_FN2(self + S2_UCALL2, D2_ARG2);
#elif defined(S2_FREE1)
        { void* _p = *reinterpret_cast<void**>(self + S2_FREE1); if (_p) D2_FN1(_p); }
#elif defined(S2_UFREE1)
        D2_FN1(*reinterpret_cast<void**>(self + S2_UFREE1));
#elif defined(S2_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S2_FREE2); if (_p) D2_FN2(_p, D2_ARG2); }
#elif defined(S2_UFREE2)
        D2_FN2(*reinterpret_cast<void**>(self + S2_UFREE2), D2_ARG2);
#elif defined(S2_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S2_VDEL));
#elif defined(S2_LIST)
        DESTROY_LIST(self + S2_LIST, D2_NSZ);
#elif defined(S2_ZERO)
        *reinterpret_cast<unsigned int*>(self + S2_ZERO) = 0;
#elif defined(S2_DARR)
        DestroyArr(self + S2_DARR, D2_FN2, D2_ESZ, D2_CNT);
#endif
#ifdef S3_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S3_SMART));
#elif defined(S3_CALL0)
        D3_FN0();
#elif defined(S3_CALL1)
        if (self + S3_CALL1) D3_FN1(self + S3_CALL1);
#elif defined(S3_UCALL1)
        D3_FN1(self + S3_UCALL1);
#elif defined(S3_CALL2)
        if (self + S3_CALL2) D3_FN2(self + S3_CALL2, D3_ARG2);
#elif defined(S3_UCALL2)
        D3_FN2(self + S3_UCALL2, D3_ARG2);
#elif defined(S3_FREE1)
        { void* _p = *reinterpret_cast<void**>(self + S3_FREE1); if (_p) D3_FN1(_p); }
#elif defined(S3_UFREE1)
        D3_FN1(*reinterpret_cast<void**>(self + S3_UFREE1));
#elif defined(S3_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S3_FREE2); if (_p) D3_FN2(_p, D3_ARG2); }
#elif defined(S3_UFREE2)
        D3_FN2(*reinterpret_cast<void**>(self + S3_UFREE2), D3_ARG2);
#elif defined(S3_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S3_VDEL));
#elif defined(S3_LIST)
        DESTROY_LIST(self + S3_LIST, D3_NSZ);
#elif defined(S3_ZERO)
        *reinterpret_cast<unsigned int*>(self + S3_ZERO) = 0;
#elif defined(S3_DARR)
        DestroyArr(self + S3_DARR, D3_FN2, D3_ESZ, D3_CNT);
#endif
#ifdef S4_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S4_SMART));
#elif defined(S4_CALL0)
        D4_FN0();
#elif defined(S4_CALL1)
        if (self + S4_CALL1) D4_FN1(self + S4_CALL1);
#elif defined(S4_UCALL1)
        D4_FN1(self + S4_UCALL1);
#elif defined(S4_CALL2)
        if (self + S4_CALL2) D4_FN2(self + S4_CALL2, D4_ARG2);
#elif defined(S4_UCALL2)
        D4_FN2(self + S4_UCALL2, D4_ARG2);
#elif defined(S4_FREE1)
        { void* _p = *reinterpret_cast<void**>(self + S4_FREE1); if (_p) D4_FN1(_p); }
#elif defined(S4_UFREE1)
        D4_FN1(*reinterpret_cast<void**>(self + S4_UFREE1));
#elif defined(S4_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S4_FREE2); if (_p) D4_FN2(_p, D4_ARG2); }
#elif defined(S4_UFREE2)
        D4_FN2(*reinterpret_cast<void**>(self + S4_UFREE2), D4_ARG2);
#elif defined(S4_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S4_VDEL));
#elif defined(S4_LIST)
        DESTROY_LIST(self + S4_LIST, D4_NSZ);
#elif defined(S4_ZERO)
        *reinterpret_cast<unsigned int*>(self + S4_ZERO) = 0;
#elif defined(S4_DARR)
        DestroyArr(self + S4_DARR, D4_FN2, D4_ESZ, D4_CNT);
#endif
#ifdef S5_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S5_SMART));
#elif defined(S5_CALL0)
        D5_FN0();
#elif defined(S5_CALL1)
        if (self + S5_CALL1) D5_FN1(self + S5_CALL1);
#elif defined(S5_UCALL1)
        D5_FN1(self + S5_UCALL1);
#elif defined(S5_CALL2)
        if (self + S5_CALL2) D5_FN2(self + S5_CALL2, D5_ARG2);
#elif defined(S5_UCALL2)
        D5_FN2(self + S5_UCALL2, D5_ARG2);
#elif defined(S5_FREE1)
        { void* _p = *reinterpret_cast<void**>(self + S5_FREE1); if (_p) D5_FN1(_p); }
#elif defined(S5_UFREE1)
        D5_FN1(*reinterpret_cast<void**>(self + S5_UFREE1));
#elif defined(S5_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S5_FREE2); if (_p) D5_FN2(_p, D5_ARG2); }
#elif defined(S5_UFREE2)
        D5_FN2(*reinterpret_cast<void**>(self + S5_UFREE2), D5_ARG2);
#elif defined(S5_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S5_VDEL));
#elif defined(S5_LIST)
        DESTROY_LIST(self + S5_LIST, D5_NSZ);
#elif defined(S5_ZERO)
        *reinterpret_cast<unsigned int*>(self + S5_ZERO) = 0;
#elif defined(S5_DARR)
        DestroyArr(self + S5_DARR, D5_FN2, D5_ESZ, D5_CNT);
#endif
#ifdef S6_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S6_SMART));
#elif defined(S6_CALL0)
        D6_FN0();
#elif defined(S6_CALL1)
        if (self + S6_CALL1) D6_FN1(self + S6_CALL1);
#elif defined(S6_UCALL1)
        D6_FN1(self + S6_UCALL1);
#elif defined(S6_CALL2)
        if (self + S6_CALL2) D6_FN2(self + S6_CALL2, D6_ARG2);
#elif defined(S6_UCALL2)
        D6_FN2(self + S6_UCALL2, D6_ARG2);
#elif defined(S6_FREE1)
        { void* _p = *reinterpret_cast<void**>(self + S6_FREE1); if (_p) D6_FN1(_p); }
#elif defined(S6_UFREE1)
        D6_FN1(*reinterpret_cast<void**>(self + S6_UFREE1));
#elif defined(S6_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S6_FREE2); if (_p) D6_FN2(_p, D6_ARG2); }
#elif defined(S6_UFREE2)
        D6_FN2(*reinterpret_cast<void**>(self + S6_UFREE2), D6_ARG2);
#elif defined(S6_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S6_VDEL));
#elif defined(S6_LIST)
        DESTROY_LIST(self + S6_LIST, D6_NSZ);
#elif defined(S6_ZERO)
        *reinterpret_cast<unsigned int*>(self + S6_ZERO) = 0;
#elif defined(S6_DARR)
        DestroyArr(self + S6_DARR, D6_FN2, D6_ESZ, D6_CNT);
#endif
#ifdef S7_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S7_SMART));
#elif defined(S7_CALL0)
        D7_FN0();
#elif defined(S7_CALL1)
        if (self + S7_CALL1) D7_FN1(self + S7_CALL1);
#elif defined(S7_UCALL1)
        D7_FN1(self + S7_UCALL1);
#elif defined(S7_CALL2)
        if (self + S7_CALL2) D7_FN2(self + S7_CALL2, D7_ARG2);
#elif defined(S7_UCALL2)
        D7_FN2(self + S7_UCALL2, D7_ARG2);
#elif defined(S7_FREE1)
        { void* _p = *reinterpret_cast<void**>(self + S7_FREE1); if (_p) D7_FN1(_p); }
#elif defined(S7_UFREE1)
        D7_FN1(*reinterpret_cast<void**>(self + S7_UFREE1));
#elif defined(S7_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S7_FREE2); if (_p) D7_FN2(_p, D7_ARG2); }
#elif defined(S7_UFREE2)
        D7_FN2(*reinterpret_cast<void**>(self + S7_UFREE2), D7_ARG2);
#elif defined(S7_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S7_VDEL));
#elif defined(S7_LIST)
        DESTROY_LIST(self + S7_LIST, D7_NSZ);
#elif defined(S7_ZERO)
        *reinterpret_cast<unsigned int*>(self + S7_ZERO) = 0;
#elif defined(S7_DARR)
        DestroyArr(self + S7_DARR, D7_FN2, D7_ESZ, D7_CNT);
#endif
#ifdef INLINED_NIREF_BASE
        if (self) {
            *reinterpret_cast<const void**>(self) = &gNiRefVtable;
            int enabled = OSDisableInterrupts();
            gNiRefCount--;
            OSRestoreInterrupts(enabled != 0);
        }
#elif !defined(NO_BASE)
        BaseDtor(self, BASE_ARG);
#endif
#if IF_DEPTH >= 4
                }
#endif
#if IF_DEPTH >= 3
            }
#endif
#if IF_DEPTH >= 2
        }
#endif
        if (mode > 0) {
            NiDeleteObject(self, OBJ_SIZE);
        }
    }
    return self;
}
