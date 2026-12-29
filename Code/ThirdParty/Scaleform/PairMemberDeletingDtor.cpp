// Scaleform and operator-delete deleting destructor supporting up to 8 mixed member slots
// (GString/GPtr 2-call release pair, 1-arg/2-arg member dtors, pointer frees, virtual Destroy(1),
// __destroy_arr, zeroing fields, secondary vtable, and IF_DEPTH 1..4).
extern "C" {
void FreeMem(void* ptr);
#ifdef HAS_DESTROY_ARR
void DestroyArr(void* ptr, void (*dtor)(void*, int), unsigned int elemSize, unsigned int count);
#endif
#ifdef HAS_VTABLE
extern const void* gVtable;
#endif
#ifdef HAS_BASE
void BaseDtor(void* self, int mode);
#endif
#ifdef UNIQ_FN1R_0
void* UNIQ_FN1R_0(void*);
#endif
#ifdef UNIQ_FN1R_1
void* UNIQ_FN1R_1(void*);
#endif
#ifdef UNIQ_FN1R_2
void* UNIQ_FN1R_2(void*);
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

struct VDeletable {
    virtual void Destroy(int mode) = 0; // +0x08
};

#define SLOT_PAIR2(P, FNA, FNB) do { char* _p = (P); if (_p) { if (_p) { FNB(FNA(_p)); } } } while (0)
#define SLOT_PAIR3(P, FNA, FNB) do { char* _p = (P); if (_p) { if (_p) { if (_p) { FNB(FNA(_p)); } } } } while (0)
#define SLOT_CALL1(P, FN1) do { char* _p = (P); if (_p) { FN1(_p); } } while (0)
#define SLOT_UCALL1(P, FN1) FN1(P)
#define SLOT_CALL2(P, FN2, ARG) do { char* _p = (P); if (_p) { FN2(_p, (ARG)); } } while (0)
#define SLOT_UCALL2(P, FN2, ARG) FN2((P), (ARG))
#define SLOT_FREE1(P, FN1) do { void* _p = *reinterpret_cast<void**>(P); if (_p) { FN1(_p); } } while (0)
#define SLOT_UFREE1(P, FN1) FN1(*reinterpret_cast<void**>(P))
#define SLOT_FREE2(P, FN2, ARG) do { void* _p = *reinterpret_cast<void**>(P); if (_p) { FN2(_p, (ARG)); } } while (0)
#define SLOT_UFREE2(P, FN2, ARG) FN2(*reinterpret_cast<void**>(P), (ARG))
#define SLOT_VDEL(P) do { void* _p = *reinterpret_cast<void**>(P); if (_p) { static_cast<VDeletable*>(_p)->Destroy(1); } } while (0)
#define SLOT_ZERO(P) (*reinterpret_cast<unsigned int*>(P) = 0)
#define SLOT_DARR(P, FN2, ESZ, CNT) DestroyArr((P), (FN2), (ESZ), (CNT))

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
#ifdef S0_PAIR2
        SLOT_PAIR2(self + S0_PAIR2, D0_FNA, D0_FNB);
#elif defined(S0_PAIR3)
        SLOT_PAIR3(self + S0_PAIR3, D0_FNA, D0_FNB);
#elif defined(S0_CALL1)
        SLOT_CALL1(self + S0_CALL1, D0_FN1);
#elif defined(S0_UCALL1)
        SLOT_UCALL1(self + S0_UCALL1, D0_FN1);
#elif defined(S0_CALL2)
        SLOT_CALL2(self + S0_CALL2, D0_FN2, D0_ARG2);
#elif defined(S0_UCALL2)
        SLOT_UCALL2(self + S0_UCALL2, D0_FN2, D0_ARG2);
#elif defined(S0_FREE1)
        SLOT_FREE1(self + S0_FREE1, D0_FN1);
#elif defined(S0_UFREE1)
        SLOT_UFREE1(self + S0_UFREE1, D0_FN1);
#elif defined(S0_FREE2)
        SLOT_FREE2(self + S0_FREE2, D0_FN2, D0_ARG2);
#elif defined(S0_UFREE2)
        SLOT_UFREE2(self + S0_UFREE2, D0_FN2, D0_ARG2);
#elif defined(S0_VDEL)
        SLOT_VDEL(self + S0_VDEL);
#elif defined(S0_ZERO)
        SLOT_ZERO(self + S0_ZERO);
#elif defined(S0_DARR)
        SLOT_DARR(self + S0_DARR, D0_FN2, D0_ESZ, D0_CNT);
#endif
#ifdef S1_PAIR2
        SLOT_PAIR2(self + S1_PAIR2, D1_FNA, D1_FNB);
#elif defined(S1_PAIR3)
        SLOT_PAIR3(self + S1_PAIR3, D1_FNA, D1_FNB);
#elif defined(S1_CALL1)
        SLOT_CALL1(self + S1_CALL1, D1_FN1);
#elif defined(S1_UCALL1)
        SLOT_UCALL1(self + S1_UCALL1, D1_FN1);
#elif defined(S1_CALL2)
        SLOT_CALL2(self + S1_CALL2, D1_FN2, D1_ARG2);
#elif defined(S1_UCALL2)
        SLOT_UCALL2(self + S1_UCALL2, D1_FN2, D1_ARG2);
#elif defined(S1_FREE1)
        SLOT_FREE1(self + S1_FREE1, D1_FN1);
#elif defined(S1_UFREE1)
        SLOT_UFREE1(self + S1_UFREE1, D1_FN1);
#elif defined(S1_FREE2)
        SLOT_FREE2(self + S1_FREE2, D1_FN2, D1_ARG2);
#elif defined(S1_UFREE2)
        SLOT_UFREE2(self + S1_UFREE2, D1_FN2, D1_ARG2);
#elif defined(S1_VDEL)
        SLOT_VDEL(self + S1_VDEL);
#elif defined(S1_ZERO)
        SLOT_ZERO(self + S1_ZERO);
#elif defined(S1_DARR)
        SLOT_DARR(self + S1_DARR, D1_FN2, D1_ESZ, D1_CNT);
#endif
#ifdef S2_PAIR2
        SLOT_PAIR2(self + S2_PAIR2, D2_FNA, D2_FNB);
#elif defined(S2_PAIR3)
        SLOT_PAIR3(self + S2_PAIR3, D2_FNA, D2_FNB);
#elif defined(S2_CALL1)
        SLOT_CALL1(self + S2_CALL1, D2_FN1);
#elif defined(S2_UCALL1)
        SLOT_UCALL1(self + S2_UCALL1, D2_FN1);
#elif defined(S2_CALL2)
        SLOT_CALL2(self + S2_CALL2, D2_FN2, D2_ARG2);
#elif defined(S2_UCALL2)
        SLOT_UCALL2(self + S2_UCALL2, D2_FN2, D2_ARG2);
#elif defined(S2_FREE1)
        SLOT_FREE1(self + S2_FREE1, D2_FN1);
#elif defined(S2_UFREE1)
        SLOT_UFREE1(self + S2_UFREE1, D2_FN1);
#elif defined(S2_FREE2)
        SLOT_FREE2(self + S2_FREE2, D2_FN2, D2_ARG2);
#elif defined(S2_UFREE2)
        SLOT_UFREE2(self + S2_UFREE2, D2_FN2, D2_ARG2);
#elif defined(S2_VDEL)
        SLOT_VDEL(self + S2_VDEL);
#elif defined(S2_ZERO)
        SLOT_ZERO(self + S2_ZERO);
#elif defined(S2_DARR)
        SLOT_DARR(self + S2_DARR, D2_FN2, D2_ESZ, D2_CNT);
#endif
#ifdef S3_PAIR2
        SLOT_PAIR2(self + S3_PAIR2, D3_FNA, D3_FNB);
#elif defined(S3_PAIR3)
        SLOT_PAIR3(self + S3_PAIR3, D3_FNA, D3_FNB);
#elif defined(S3_CALL1)
        SLOT_CALL1(self + S3_CALL1, D3_FN1);
#elif defined(S3_UCALL1)
        SLOT_UCALL1(self + S3_UCALL1, D3_FN1);
#elif defined(S3_CALL2)
        SLOT_CALL2(self + S3_CALL2, D3_FN2, D3_ARG2);
#elif defined(S3_UCALL2)
        SLOT_UCALL2(self + S3_UCALL2, D3_FN2, D3_ARG2);
#elif defined(S3_FREE1)
        SLOT_FREE1(self + S3_FREE1, D3_FN1);
#elif defined(S3_UFREE1)
        SLOT_UFREE1(self + S3_UFREE1, D3_FN1);
#elif defined(S3_FREE2)
        SLOT_FREE2(self + S3_FREE2, D3_FN2, D3_ARG2);
#elif defined(S3_UFREE2)
        SLOT_UFREE2(self + S3_UFREE2, D3_FN2, D3_ARG2);
#elif defined(S3_VDEL)
        SLOT_VDEL(self + S3_VDEL);
#elif defined(S3_ZERO)
        SLOT_ZERO(self + S3_ZERO);
#elif defined(S3_DARR)
        SLOT_DARR(self + S3_DARR, D3_FN2, D3_ESZ, D3_CNT);
#endif
#ifdef S4_PAIR2
        SLOT_PAIR2(self + S4_PAIR2, D4_FNA, D4_FNB);
#elif defined(S4_PAIR3)
        SLOT_PAIR3(self + S4_PAIR3, D4_FNA, D4_FNB);
#elif defined(S4_CALL1)
        SLOT_CALL1(self + S4_CALL1, D4_FN1);
#elif defined(S4_UCALL1)
        SLOT_UCALL1(self + S4_UCALL1, D4_FN1);
#elif defined(S4_CALL2)
        SLOT_CALL2(self + S4_CALL2, D4_FN2, D4_ARG2);
#elif defined(S4_UCALL2)
        SLOT_UCALL2(self + S4_UCALL2, D4_FN2, D4_ARG2);
#elif defined(S4_FREE1)
        SLOT_FREE1(self + S4_FREE1, D4_FN1);
#elif defined(S4_UFREE1)
        SLOT_UFREE1(self + S4_UFREE1, D4_FN1);
#elif defined(S4_FREE2)
        SLOT_FREE2(self + S4_FREE2, D4_FN2, D4_ARG2);
#elif defined(S4_UFREE2)
        SLOT_UFREE2(self + S4_UFREE2, D4_FN2, D4_ARG2);
#elif defined(S4_VDEL)
        SLOT_VDEL(self + S4_VDEL);
#elif defined(S4_ZERO)
        SLOT_ZERO(self + S4_ZERO);
#elif defined(S4_DARR)
        SLOT_DARR(self + S4_DARR, D4_FN2, D4_ESZ, D4_CNT);
#endif
#ifdef S5_PAIR2
        SLOT_PAIR2(self + S5_PAIR2, D5_FNA, D5_FNB);
#elif defined(S5_PAIR3)
        SLOT_PAIR3(self + S5_PAIR3, D5_FNA, D5_FNB);
#elif defined(S5_CALL1)
        SLOT_CALL1(self + S5_CALL1, D5_FN1);
#elif defined(S5_UCALL1)
        SLOT_UCALL1(self + S5_UCALL1, D5_FN1);
#elif defined(S5_CALL2)
        SLOT_CALL2(self + S5_CALL2, D5_FN2, D5_ARG2);
#elif defined(S5_UCALL2)
        SLOT_UCALL2(self + S5_UCALL2, D5_FN2, D5_ARG2);
#elif defined(S5_FREE1)
        SLOT_FREE1(self + S5_FREE1, D5_FN1);
#elif defined(S5_UFREE1)
        SLOT_UFREE1(self + S5_UFREE1, D5_FN1);
#elif defined(S5_FREE2)
        SLOT_FREE2(self + S5_FREE2, D5_FN2, D5_ARG2);
#elif defined(S5_UFREE2)
        SLOT_UFREE2(self + S5_UFREE2, D5_FN2, D5_ARG2);
#elif defined(S5_VDEL)
        SLOT_VDEL(self + S5_VDEL);
#elif defined(S5_ZERO)
        SLOT_ZERO(self + S5_ZERO);
#elif defined(S5_DARR)
        SLOT_DARR(self + S5_DARR, D5_FN2, D5_ESZ, D5_CNT);
#endif
#ifdef S6_PAIR2
        SLOT_PAIR2(self + S6_PAIR2, D6_FNA, D6_FNB);
#elif defined(S6_PAIR3)
        SLOT_PAIR3(self + S6_PAIR3, D6_FNA, D6_FNB);
#elif defined(S6_CALL1)
        SLOT_CALL1(self + S6_CALL1, D6_FN1);
#elif defined(S6_UCALL1)
        SLOT_UCALL1(self + S6_UCALL1, D6_FN1);
#elif defined(S6_CALL2)
        SLOT_CALL2(self + S6_CALL2, D6_FN2, D6_ARG2);
#elif defined(S6_UCALL2)
        SLOT_UCALL2(self + S6_UCALL2, D6_FN2, D6_ARG2);
#elif defined(S6_FREE1)
        SLOT_FREE1(self + S6_FREE1, D6_FN1);
#elif defined(S6_UFREE1)
        SLOT_UFREE1(self + S6_UFREE1, D6_FN1);
#elif defined(S6_FREE2)
        SLOT_FREE2(self + S6_FREE2, D6_FN2, D6_ARG2);
#elif defined(S6_UFREE2)
        SLOT_UFREE2(self + S6_UFREE2, D6_FN2, D6_ARG2);
#elif defined(S6_VDEL)
        SLOT_VDEL(self + S6_VDEL);
#elif defined(S6_ZERO)
        SLOT_ZERO(self + S6_ZERO);
#elif defined(S6_DARR)
        SLOT_DARR(self + S6_DARR, D6_FN2, D6_ESZ, D6_CNT);
#endif
#ifdef S7_PAIR2
        SLOT_PAIR2(self + S7_PAIR2, D7_FNA, D7_FNB);
#elif defined(S7_PAIR3)
        SLOT_PAIR3(self + S7_PAIR3, D7_FNA, D7_FNB);
#elif defined(S7_CALL1)
        SLOT_CALL1(self + S7_CALL1, D7_FN1);
#elif defined(S7_UCALL1)
        SLOT_UCALL1(self + S7_UCALL1, D7_FN1);
#elif defined(S7_CALL2)
        SLOT_CALL2(self + S7_CALL2, D7_FN2, D7_ARG2);
#elif defined(S7_UCALL2)
        SLOT_UCALL2(self + S7_UCALL2, D7_FN2, D7_ARG2);
#elif defined(S7_FREE1)
        SLOT_FREE1(self + S7_FREE1, D7_FN1);
#elif defined(S7_UFREE1)
        SLOT_UFREE1(self + S7_UFREE1, D7_FN1);
#elif defined(S7_FREE2)
        SLOT_FREE2(self + S7_FREE2, D7_FN2, D7_ARG2);
#elif defined(S7_UFREE2)
        SLOT_UFREE2(self + S7_UFREE2, D7_FN2, D7_ARG2);
#elif defined(S7_VDEL)
        SLOT_VDEL(self + S7_VDEL);
#elif defined(S7_ZERO)
        SLOT_ZERO(self + S7_ZERO);
#elif defined(S7_DARR)
        SLOT_DARR(self + S7_DARR, D7_FN2, D7_ESZ, D7_CNT);
#endif
#ifdef HAS_BASE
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
            FreeMem(self);
        }
    }
    return self;
}
