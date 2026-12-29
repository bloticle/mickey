// Extended Havok deleting destructor supporting IF_DEPTH 1..4, fixed-size / hkReferencedObject /
// operator-delete deallocation, secondary vtables, hkArray/hkObjectArray, hkSingleShapeContainer,
// hkRefPtr, and inlined hkShape base.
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
#ifdef OP_DELETE_FN
void OP_DELETE_FN(void* ptr);
#endif
#ifdef HAS_VTABLE
extern const void* gVtable;
#endif
#ifdef HAS_SUBVTBL
extern const void* gSubVtable;
#endif
#ifdef HAS_BASE
void BaseDtor(void* self, int mode);
#endif
#ifdef SHAPE_STR_DTOR
void SHAPE_STR_DTOR(void* self, int mode);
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

#define DestroyArrayAt(P, ESZ) \
    do { \
        HkArrayBase* _arr = reinterpret_cast<HkArrayBase*>(P); \
        if (_arr) { \
            _arr->ClearAndDeallocate(HkGetMemory()->ARR_ROUTER, (ESZ)); \
        } \
    } while (0)

#define DestroyObjArrayAt(P, ESZ, DTOR) \
    do { \
        HkArrayBase* _arr = reinterpret_cast<HkArrayBase*>(P); \
        if (_arr) { \
            HkMemRouter* _a = HkGetMemory()->ARR_ROUTER; \
            int _n = _arr->size; \
            char* _cur = reinterpret_cast<char*>(_arr->data); \
            for (int _i = 0; _i < _n; _i++, _cur += (ESZ)) { \
                DTOR(_cur, -1); \
            } \
            _arr->ClearAndDeallocate(_a, (ESZ)); \
        } \
    } while (0)

#define DestroySingleShape(P, FN1) \
    do { \
        char* _s = (P); \
        if (_s) { \
            void* _p = *reinterpret_cast<void**>(_s + 4); \
            *reinterpret_cast<const void**>(_s) = &gSubVtable; \
            if (_p) FN1(_p); \
        } \
    } while (0)

#define DestroyRefPtrField(P, FN1) \
    do { \
        char* _s = (P); \
        if (_s) { \
            void* _p = *reinterpret_cast<void**>(_s + 4); \
            if (_p) FN1(_p); \
            *reinterpret_cast<void**>(_s + 4) = 0; \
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
#ifdef V2_OBJ_OFF
        *reinterpret_cast<const void**>(self + V2_OBJ_OFF) = reinterpret_cast<const char*>(&gVtable) + V2_TBL_OFF;
#endif
#endif
#ifdef S0_ARRAY
        DestroyArrayAt(self + S0_ARRAY, A0_ESZ);
#elif defined(S0_OBJARRAY)
        DestroyObjArrayAt(self + S0_OBJARRAY, A0_ESZ, D0_FN2);
#elif defined(S0_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S0_FREE); if (_p) D0_FN1(_p); }
#elif defined(S0_FREEZ)
        { void* _p = *reinterpret_cast<void**>(self + S0_FREEZ); if (_p) D0_FN1(_p); *reinterpret_cast<void**>(self + S0_FREEZ) = 0; }
#elif defined(S0_UFREE1)
        D0_FN1(*reinterpret_cast<void**>(self + S0_UFREE1));
#elif defined(S0_UFREE2)
        D0_FN2(*reinterpret_cast<void**>(self + S0_UFREE2), D0_ARG2);
#elif defined(S0_SSHAPE)
        DestroySingleShape(self + S0_SSHAPE, D0_FN1);
#elif defined(S0_REFPTR)
        DestroyRefPtrField(self + S0_REFPTR, D0_FN1);
#elif defined(S0_CALL1)
        if (self + S0_CALL1) D0_FN1(self + S0_CALL1);
#elif defined(S0_UCALL1)
        D0_FN1(self + S0_UCALL1);
#elif defined(S0_CALL2)
        if (self + S0_CALL2) D0_FN2(self + S0_CALL2, D0_ARG2);
#elif defined(S0_UCALL2)
        D0_FN2(self + S0_UCALL2, D0_ARG2);
#elif defined(S0_ZERO)
        *reinterpret_cast<unsigned int*>(self + S0_ZERO) = 0;
#endif
#ifdef S1_ARRAY
        DestroyArrayAt(self + S1_ARRAY, A1_ESZ);
#elif defined(S1_OBJARRAY)
        DestroyObjArrayAt(self + S1_OBJARRAY, A1_ESZ, D1_FN2);
#elif defined(S1_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S1_FREE); if (_p) D1_FN1(_p); }
#elif defined(S1_FREEZ)
        { void* _p = *reinterpret_cast<void**>(self + S1_FREEZ); if (_p) D1_FN1(_p); *reinterpret_cast<void**>(self + S1_FREEZ) = 0; }
#elif defined(S1_UFREE1)
        D1_FN1(*reinterpret_cast<void**>(self + S1_UFREE1));
#elif defined(S1_UFREE2)
        D1_FN2(*reinterpret_cast<void**>(self + S1_UFREE2), D1_ARG2);
#elif defined(S1_SSHAPE)
        DestroySingleShape(self + S1_SSHAPE, D1_FN1);
#elif defined(S1_REFPTR)
        DestroyRefPtrField(self + S1_REFPTR, D1_FN1);
#elif defined(S1_CALL1)
        if (self + S1_CALL1) D1_FN1(self + S1_CALL1);
#elif defined(S1_UCALL1)
        D1_FN1(self + S1_UCALL1);
#elif defined(S1_CALL2)
        if (self + S1_CALL2) D1_FN2(self + S1_CALL2, D1_ARG2);
#elif defined(S1_UCALL2)
        D1_FN2(self + S1_UCALL2, D1_ARG2);
#elif defined(S1_ZERO)
        *reinterpret_cast<unsigned int*>(self + S1_ZERO) = 0;
#endif
#ifdef S2_ARRAY
        DestroyArrayAt(self + S2_ARRAY, A2_ESZ);
#elif defined(S2_OBJARRAY)
        DestroyObjArrayAt(self + S2_OBJARRAY, A2_ESZ, D2_FN2);
#elif defined(S2_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S2_FREE); if (_p) D2_FN1(_p); }
#elif defined(S2_FREEZ)
        { void* _p = *reinterpret_cast<void**>(self + S2_FREEZ); if (_p) D2_FN1(_p); *reinterpret_cast<void**>(self + S2_FREEZ) = 0; }
#elif defined(S2_UFREE1)
        D2_FN1(*reinterpret_cast<void**>(self + S2_UFREE1));
#elif defined(S2_UFREE2)
        D2_FN2(*reinterpret_cast<void**>(self + S2_UFREE2), D2_ARG2);
#elif defined(S2_SSHAPE)
        DestroySingleShape(self + S2_SSHAPE, D2_FN1);
#elif defined(S2_REFPTR)
        DestroyRefPtrField(self + S2_REFPTR, D2_FN1);
#elif defined(S2_CALL1)
        if (self + S2_CALL1) D2_FN1(self + S2_CALL1);
#elif defined(S2_UCALL1)
        D2_FN1(self + S2_UCALL1);
#elif defined(S2_CALL2)
        if (self + S2_CALL2) D2_FN2(self + S2_CALL2, D2_ARG2);
#elif defined(S2_UCALL2)
        D2_FN2(self + S2_UCALL2, D2_ARG2);
#elif defined(S2_ZERO)
        *reinterpret_cast<unsigned int*>(self + S2_ZERO) = 0;
#endif
#ifdef S3_ARRAY
        DestroyArrayAt(self + S3_ARRAY, A3_ESZ);
#elif defined(S3_OBJARRAY)
        DestroyObjArrayAt(self + S3_OBJARRAY, A3_ESZ, D3_FN2);
#elif defined(S3_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S3_FREE); if (_p) D3_FN1(_p); }
#elif defined(S3_FREEZ)
        { void* _p = *reinterpret_cast<void**>(self + S3_FREEZ); if (_p) D3_FN1(_p); *reinterpret_cast<void**>(self + S3_FREEZ) = 0; }
#elif defined(S3_UFREE1)
        D3_FN1(*reinterpret_cast<void**>(self + S3_UFREE1));
#elif defined(S3_UFREE2)
        D3_FN2(*reinterpret_cast<void**>(self + S3_UFREE2), D3_ARG2);
#elif defined(S3_SSHAPE)
        DestroySingleShape(self + S3_SSHAPE, D3_FN1);
#elif defined(S3_REFPTR)
        DestroyRefPtrField(self + S3_REFPTR, D3_FN1);
#elif defined(S3_CALL1)
        if (self + S3_CALL1) D3_FN1(self + S3_CALL1);
#elif defined(S3_UCALL1)
        D3_FN1(self + S3_UCALL1);
#elif defined(S3_CALL2)
        if (self + S3_CALL2) D3_FN2(self + S3_CALL2, D3_ARG2);
#elif defined(S3_UCALL2)
        D3_FN2(self + S3_UCALL2, D3_ARG2);
#elif defined(S3_ZERO)
        *reinterpret_cast<unsigned int*>(self + S3_ZERO) = 0;
#endif
#ifdef S4_ARRAY
        DestroyArrayAt(self + S4_ARRAY, A4_ESZ);
#elif defined(S4_OBJARRAY)
        DestroyObjArrayAt(self + S4_OBJARRAY, A4_ESZ, D4_FN2);
#elif defined(S4_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S4_FREE); if (_p) D4_FN1(_p); }
#elif defined(S4_FREEZ)
        { void* _p = *reinterpret_cast<void**>(self + S4_FREEZ); if (_p) D4_FN1(_p); *reinterpret_cast<void**>(self + S4_FREEZ) = 0; }
#elif defined(S4_UFREE1)
        D4_FN1(*reinterpret_cast<void**>(self + S4_UFREE1));
#elif defined(S4_UFREE2)
        D4_FN2(*reinterpret_cast<void**>(self + S4_UFREE2), D4_ARG2);
#elif defined(S4_SSHAPE)
        DestroySingleShape(self + S4_SSHAPE, D4_FN1);
#elif defined(S4_REFPTR)
        DestroyRefPtrField(self + S4_REFPTR, D4_FN1);
#elif defined(S4_CALL1)
        if (self + S4_CALL1) D4_FN1(self + S4_CALL1);
#elif defined(S4_UCALL1)
        D4_FN1(self + S4_UCALL1);
#elif defined(S4_CALL2)
        if (self + S4_CALL2) D4_FN2(self + S4_CALL2, D4_ARG2);
#elif defined(S4_UCALL2)
        D4_FN2(self + S4_UCALL2, D4_ARG2);
#elif defined(S4_ZERO)
        *reinterpret_cast<unsigned int*>(self + S4_ZERO) = 0;
#endif
#ifdef S5_ARRAY
        DestroyArrayAt(self + S5_ARRAY, A5_ESZ);
#elif defined(S5_OBJARRAY)
        DestroyObjArrayAt(self + S5_OBJARRAY, A5_ESZ, D5_FN2);
#elif defined(S5_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S5_FREE); if (_p) D5_FN1(_p); }
#elif defined(S5_FREEZ)
        { void* _p = *reinterpret_cast<void**>(self + S5_FREEZ); if (_p) D5_FN1(_p); *reinterpret_cast<void**>(self + S5_FREEZ) = 0; }
#elif defined(S5_UFREE1)
        D5_FN1(*reinterpret_cast<void**>(self + S5_UFREE1));
#elif defined(S5_UFREE2)
        D5_FN2(*reinterpret_cast<void**>(self + S5_UFREE2), D5_ARG2);
#elif defined(S5_SSHAPE)
        DestroySingleShape(self + S5_SSHAPE, D5_FN1);
#elif defined(S5_REFPTR)
        DestroyRefPtrField(self + S5_REFPTR, D5_FN1);
#elif defined(S5_CALL1)
        if (self + S5_CALL1) D5_FN1(self + S5_CALL1);
#elif defined(S5_UCALL1)
        D5_FN1(self + S5_UCALL1);
#elif defined(S5_CALL2)
        if (self + S5_CALL2) D5_FN2(self + S5_CALL2, D5_ARG2);
#elif defined(S5_UCALL2)
        D5_FN2(self + S5_UCALL2, D5_ARG2);
#elif defined(S5_ZERO)
        *reinterpret_cast<unsigned int*>(self + S5_ZERO) = 0;
#endif
#ifdef S6_ARRAY
        DestroyArrayAt(self + S6_ARRAY, A6_ESZ);
#elif defined(S6_OBJARRAY)
        DestroyObjArrayAt(self + S6_OBJARRAY, A6_ESZ, D6_FN2);
#elif defined(S6_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S6_FREE); if (_p) D6_FN1(_p); }
#elif defined(S6_FREEZ)
        { void* _p = *reinterpret_cast<void**>(self + S6_FREEZ); if (_p) D6_FN1(_p); *reinterpret_cast<void**>(self + S6_FREEZ) = 0; }
#elif defined(S6_UFREE1)
        D6_FN1(*reinterpret_cast<void**>(self + S6_UFREE1));
#elif defined(S6_UFREE2)
        D6_FN2(*reinterpret_cast<void**>(self + S6_UFREE2), D6_ARG2);
#elif defined(S6_SSHAPE)
        DestroySingleShape(self + S6_SSHAPE, D6_FN1);
#elif defined(S6_REFPTR)
        DestroyRefPtrField(self + S6_REFPTR, D6_FN1);
#elif defined(S6_CALL1)
        if (self + S6_CALL1) D6_FN1(self + S6_CALL1);
#elif defined(S6_UCALL1)
        D6_FN1(self + S6_UCALL1);
#elif defined(S6_CALL2)
        if (self + S6_CALL2) D6_FN2(self + S6_CALL2, D6_ARG2);
#elif defined(S6_UCALL2)
        D6_FN2(self + S6_UCALL2, D6_ARG2);
#elif defined(S6_ZERO)
        *reinterpret_cast<unsigned int*>(self + S6_ZERO) = 0;
#endif
#ifdef S7_ARRAY
        DestroyArrayAt(self + S7_ARRAY, A7_ESZ);
#elif defined(S7_OBJARRAY)
        DestroyObjArrayAt(self + S7_OBJARRAY, A7_ESZ, D7_FN2);
#elif defined(S7_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S7_FREE); if (_p) D7_FN1(_p); }
#elif defined(S7_FREEZ)
        { void* _p = *reinterpret_cast<void**>(self + S7_FREEZ); if (_p) D7_FN1(_p); *reinterpret_cast<void**>(self + S7_FREEZ) = 0; }
#elif defined(S7_UFREE1)
        D7_FN1(*reinterpret_cast<void**>(self + S7_UFREE1));
#elif defined(S7_UFREE2)
        D7_FN2(*reinterpret_cast<void**>(self + S7_UFREE2), D7_ARG2);
#elif defined(S7_SSHAPE)
        DestroySingleShape(self + S7_SSHAPE, D7_FN1);
#elif defined(S7_REFPTR)
        DestroyRefPtrField(self + S7_REFPTR, D7_FN1);
#elif defined(S7_CALL1)
        if (self + S7_CALL1) D7_FN1(self + S7_CALL1);
#elif defined(S7_UCALL1)
        D7_FN1(self + S7_UCALL1);
#elif defined(S7_CALL2)
        if (self + S7_CALL2) D7_FN2(self + S7_CALL2, D7_ARG2);
#elif defined(S7_UCALL2)
        D7_FN2(self + S7_UCALL2, D7_ARG2);
#elif defined(S7_ZERO)
        *reinterpret_cast<unsigned int*>(self + S7_ZERO) = 0;
#endif
#ifdef HK_SHAPE_BASE
        if (self) {
#if HK_SHAPE_BASE >= 2
            if (self) {
#endif
                SHAPE_STR_DTOR(self + 0x10, -1);
                BaseDtor(self, 0);
#if HK_SHAPE_BASE >= 2
            }
#endif
        }
#elif defined(HAS_BASE)
        BaseDtor(self, BASE_ARG);
#elif defined(EMPTY_BASE_CHECK)
        if (self) {
        }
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
#ifdef OP_DELETE_FN
            OP_DELETE_FN(self);
#elif defined(DEALLOC_FIXED_SIZE)
            if (self) {
                HkGetMemory()->router->Deallocate(self, DEALLOC_FIXED_SIZE);
            }
#else
            unsigned short memSize = *reinterpret_cast<unsigned short*>(self + 4);
            HkGetMemory()->router->Deallocate(self, memSize);
#endif
        }
    }
    return self;
}
