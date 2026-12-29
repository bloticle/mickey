// Generic 1-arg-free deleting destructor (operator delete / GMemory::Free) with up to 10 member dtors.
extern "C" {
void FreeFn(void* ptr);
#ifndef NO_BASE
void BaseDtor(void* self, int mode);
#endif
#ifdef HAS_VTABLE
extern const void* gVtable;
#endif
#ifdef HAS_PRECALL
void PreCall(void* self);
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
}

struct VDeletable {
    virtual void Destroy(int mode) = 0; // +0x08
};

static inline void DeleteVirtualPtr(void* p) {
    if (p) {
        static_cast<VDeletable*>(p)->Destroy(1);
    }
}

extern "C" void* Entry(char* self, int mode) {
    if (self) {
#ifdef HAS_VTABLE
        *reinterpret_cast<const void**>(self) = &gVtable;
#endif
#ifdef HAS_PRECALL
        PreCall(self);
#endif
#ifdef S0_CALL1
        if (self + S0_CALL1) D0_FN1(self + S0_CALL1);
#elif defined(S0_CALL2)
        if (self + S0_CALL2) D0_FN2(self + S0_CALL2, D0_ARG2);
#elif defined(S0_UCALL2)
        D0_FN2(self + S0_UCALL2, D0_ARG2);
#elif defined(S0_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S0_FREE); if (_p) D0_FN1(_p); }
#elif defined(S0_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S0_FREE2); if (_p) D0_FN2(_p, D0_ARG2); }
#elif defined(S0_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S0_VDEL));
#endif
#ifdef S1_CALL1
        if (self + S1_CALL1) D1_FN1(self + S1_CALL1);
#elif defined(S1_CALL2)
        if (self + S1_CALL2) D1_FN2(self + S1_CALL2, D1_ARG2);
#elif defined(S1_UCALL2)
        D1_FN2(self + S1_UCALL2, D1_ARG2);
#elif defined(S1_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S1_FREE); if (_p) D1_FN1(_p); }
#elif defined(S1_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S1_FREE2); if (_p) D1_FN2(_p, D1_ARG2); }
#elif defined(S1_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S1_VDEL));
#endif
#ifdef S2_CALL1
        if (self + S2_CALL1) D2_FN1(self + S2_CALL1);
#elif defined(S2_CALL2)
        if (self + S2_CALL2) D2_FN2(self + S2_CALL2, D2_ARG2);
#elif defined(S2_UCALL2)
        D2_FN2(self + S2_UCALL2, D2_ARG2);
#elif defined(S2_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S2_FREE); if (_p) D2_FN1(_p); }
#elif defined(S2_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S2_FREE2); if (_p) D2_FN2(_p, D2_ARG2); }
#elif defined(S2_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S2_VDEL));
#endif
#ifdef S3_CALL1
        if (self + S3_CALL1) D3_FN1(self + S3_CALL1);
#elif defined(S3_CALL2)
        if (self + S3_CALL2) D3_FN2(self + S3_CALL2, D3_ARG2);
#elif defined(S3_UCALL2)
        D3_FN2(self + S3_UCALL2, D3_ARG2);
#elif defined(S3_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S3_FREE); if (_p) D3_FN1(_p); }
#elif defined(S3_FREE2)
        { void* _p = *reinterpret_cast<void**>(self + S3_FREE2); if (_p) D3_FN2(_p, D3_ARG2); }
#elif defined(S3_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S3_VDEL));
#endif
#ifdef S4_CALL1
        if (self + S4_CALL1) D4_FN1(self + S4_CALL1);
#elif defined(S4_CALL2)
        if (self + S4_CALL2) D4_FN2(self + S4_CALL2, D4_ARG2);
#elif defined(S4_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S4_FREE); if (_p) D4_FN1(_p); }
#elif defined(S4_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S4_VDEL));
#endif
#ifdef S5_CALL1
        if (self + S5_CALL1) D5_FN1(self + S5_CALL1);
#elif defined(S5_CALL2)
        if (self + S5_CALL2) D5_FN2(self + S5_CALL2, D5_ARG2);
#elif defined(S5_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S5_FREE); if (_p) D5_FN1(_p); }
#elif defined(S5_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S5_VDEL));
#endif
#ifdef S6_CALL1
        if (self + S6_CALL1) D6_FN1(self + S6_CALL1);
#elif defined(S6_CALL2)
        if (self + S6_CALL2) D6_FN2(self + S6_CALL2, D6_ARG2);
#elif defined(S6_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S6_FREE); if (_p) D6_FN1(_p); }
#elif defined(S6_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S6_VDEL));
#endif
#ifdef S7_CALL1
        if (self + S7_CALL1) D7_FN1(self + S7_CALL1);
#elif defined(S7_CALL2)
        if (self + S7_CALL2) D7_FN2(self + S7_CALL2, D7_ARG2);
#elif defined(S7_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S7_FREE); if (_p) D7_FN1(_p); }
#elif defined(S7_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S7_VDEL));
#endif
#ifdef S8_CALL1
        if (self + S8_CALL1) D8_FN1(self + S8_CALL1);
#elif defined(S8_CALL2)
        if (self + S8_CALL2) D8_FN2(self + S8_CALL2, D8_ARG2);
#elif defined(S8_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S8_FREE); if (_p) D8_FN1(_p); }
#elif defined(S8_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S8_VDEL));
#endif
#ifdef S9_CALL1
        if (self + S9_CALL1) D9_FN1(self + S9_CALL1);
#elif defined(S9_CALL2)
        if (self + S9_CALL2) D9_FN2(self + S9_CALL2, D9_ARG2);
#elif defined(S9_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S9_FREE); if (_p) D9_FN1(_p); }
#elif defined(S9_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S9_VDEL));
#endif
#ifdef GUARDED_BASE
        if (self) BaseDtor(self, 0);
#elif !defined(NO_BASE)
        BaseDtor(self, 0);
#endif
        if (mode > 0) {
            FreeFn(self);
        }
    }
    return self;
}
