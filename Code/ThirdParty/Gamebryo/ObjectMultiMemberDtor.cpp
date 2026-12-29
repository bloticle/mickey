// Gamebryo/MouseTrap deleting destructor with up to 20 NiPointer<T> and/or member-dtor fields,
// supporting both out-of-line BaseDtor(self, 0) and inlined NiRefObject::~NiRefObject().
extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
void NiDeleteObject(void* ptr, unsigned int size);
#ifdef INLINED_NIREF_BASE
extern const void* gNiRefVtable;
extern unsigned int gNiRefCount;
#elif !defined(NO_BASE)
void BaseDtor(void* self, int mode);
#endif
#ifdef HAS_VTABLE
extern const void* gVtable;
#endif
#ifdef HAS_PRECALL
void PreCall(void* self);
#endif
}

struct NiRefObject {
    virtual void Pad00() = 0; // +0x08
    virtual void DeleteThis() = 0; // +0x0C
    unsigned int refCount;
};

struct VDeletable {
    virtual void Destroy(int mode) = 0; // +0x08
};

static inline void DeleteVirtualPtr(void* p) {
    if (p) {
        static_cast<VDeletable*>(p)->Destroy(1);
    }
}

struct NiSmartPtr {
    NiRefObject* ptr;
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

#ifdef UNIQ_FN1_0
extern "C" void UNIQ_FN1_0(void*);
#endif
#ifdef UNIQ_FN1_1
extern "C" void UNIQ_FN1_1(void*);
#endif
#ifdef UNIQ_FN1_2
extern "C" void UNIQ_FN1_2(void*);
#endif
#ifdef UNIQ_FN1_3
extern "C" void UNIQ_FN1_3(void*);
#endif
#ifdef UNIQ_FN1_4
extern "C" void UNIQ_FN1_4(void*);
#endif
#ifdef UNIQ_FN1_5
extern "C" void UNIQ_FN1_5(void*);
#endif
#ifdef UNIQ_FN2_0
extern "C" void UNIQ_FN2_0(void*, int);
#endif
#ifdef UNIQ_FN2_1
extern "C" void UNIQ_FN2_1(void*, int);
#endif
#ifdef UNIQ_FN2_2
extern "C" void UNIQ_FN2_2(void*, int);
#endif
#ifdef UNIQ_FN2_3
extern "C" void UNIQ_FN2_3(void*, int);
#endif

extern "C" void* Entry(char* self, int mode) {
    if (self) {
#ifdef HAS_VTABLE
        *reinterpret_cast<const void**>(self) = &gVtable;
#endif
#ifdef HAS_PRECALL
        PreCall(self);
#endif
#ifdef S0_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S0_SMART));
#elif defined(S0_CALL1)
        if (self + S0_CALL1) D0_FN1(self + S0_CALL1);
#elif defined(S0_CALL2)
        if (self + S0_CALL2) D0_FN2(self + S0_CALL2, D0_ARG2);
#elif defined(S0_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S0_FREE); if (_p) D0_FN1(_p); }
#elif defined(S0_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S0_VDEL));
#endif
#ifdef S1_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S1_SMART));
#elif defined(S1_CALL1)
        if (self + S1_CALL1) D1_FN1(self + S1_CALL1);
#elif defined(S1_CALL2)
        if (self + S1_CALL2) D1_FN2(self + S1_CALL2, D1_ARG2);
#elif defined(S1_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S1_FREE); if (_p) D1_FN1(_p); }
#elif defined(S1_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S1_VDEL));
#endif
#ifdef S2_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S2_SMART));
#elif defined(S2_CALL1)
        if (self + S2_CALL1) D2_FN1(self + S2_CALL1);
#elif defined(S2_CALL2)
        if (self + S2_CALL2) D2_FN2(self + S2_CALL2, D2_ARG2);
#elif defined(S2_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S2_FREE); if (_p) D2_FN1(_p); }
#elif defined(S2_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S2_VDEL));
#endif
#ifdef S3_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S3_SMART));
#elif defined(S3_CALL1)
        if (self + S3_CALL1) D3_FN1(self + S3_CALL1);
#elif defined(S3_CALL2)
        if (self + S3_CALL2) D3_FN2(self + S3_CALL2, D3_ARG2);
#elif defined(S3_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S3_FREE); if (_p) D3_FN1(_p); }
#elif defined(S3_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S3_VDEL));
#endif
#ifdef S4_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S4_SMART));
#elif defined(S4_CALL1)
        if (self + S4_CALL1) D4_FN1(self + S4_CALL1);
#elif defined(S4_CALL2)
        if (self + S4_CALL2) D4_FN2(self + S4_CALL2, D4_ARG2);
#elif defined(S4_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S4_FREE); if (_p) D4_FN1(_p); }
#elif defined(S4_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S4_VDEL));
#endif
#ifdef S5_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S5_SMART));
#elif defined(S5_CALL1)
        if (self + S5_CALL1) D5_FN1(self + S5_CALL1);
#elif defined(S5_CALL2)
        if (self + S5_CALL2) D5_FN2(self + S5_CALL2, D5_ARG2);
#elif defined(S5_FREE)
        { void* _p = *reinterpret_cast<void**>(self + S5_FREE); if (_p) D5_FN1(_p); }
#elif defined(S5_VDEL)
        DeleteVirtualPtr(*reinterpret_cast<void**>(self + S5_VDEL));
#endif
#ifdef S6_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S6_SMART));
#elif defined(S6_CALL1)
        if (self + S6_CALL1) D6_FN1(self + S6_CALL1);
#elif defined(S6_CALL2)
        if (self + S6_CALL2) D6_FN2(self + S6_CALL2, D6_ARG2);
#endif
#ifdef S7_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S7_SMART));
#elif defined(S7_CALL1)
        if (self + S7_CALL1) D7_FN1(self + S7_CALL1);
#elif defined(S7_CALL2)
        if (self + S7_CALL2) D7_FN2(self + S7_CALL2, D7_ARG2);
#endif
#ifdef S8_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S8_SMART));
#elif defined(S8_CALL1)
        if (self + S8_CALL1) D8_FN1(self + S8_CALL1);
#elif defined(S8_CALL2)
        if (self + S8_CALL2) D8_FN2(self + S8_CALL2, D8_ARG2);
#endif
#ifdef S9_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S9_SMART));
#elif defined(S9_CALL1)
        if (self + S9_CALL1) D9_FN1(self + S9_CALL1);
#elif defined(S9_CALL2)
        if (self + S9_CALL2) D9_FN2(self + S9_CALL2, D9_ARG2);
#endif
#ifdef S10_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S10_SMART));
#elif defined(S10_CALL1)
        if (self + S10_CALL1) D10_FN1(self + S10_CALL1);
#elif defined(S10_CALL2)
        if (self + S10_CALL2) D10_FN2(self + S10_CALL2, D10_ARG2);
#endif
#ifdef S11_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S11_SMART));
#elif defined(S11_CALL1)
        if (self + S11_CALL1) D11_FN1(self + S11_CALL1);
#elif defined(S11_CALL2)
        if (self + S11_CALL2) D11_FN2(self + S11_CALL2, D11_ARG2);
#endif
#ifdef S12_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S12_SMART));
#elif defined(S12_CALL1)
        if (self + S12_CALL1) D12_FN1(self + S12_CALL1);
#elif defined(S12_CALL2)
        if (self + S12_CALL2) D12_FN2(self + S12_CALL2, D12_ARG2);
#endif
#ifdef S13_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S13_SMART));
#elif defined(S13_CALL1)
        if (self + S13_CALL1) D13_FN1(self + S13_CALL1);
#elif defined(S13_CALL2)
        if (self + S13_CALL2) D13_FN2(self + S13_CALL2, D13_ARG2);
#endif
#ifdef S14_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S14_SMART));
#elif defined(S14_CALL1)
        if (self + S14_CALL1) D14_FN1(self + S14_CALL1);
#elif defined(S14_CALL2)
        if (self + S14_CALL2) D14_FN2(self + S14_CALL2, D14_ARG2);
#endif
#ifdef S15_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S15_SMART));
#elif defined(S15_CALL1)
        if (self + S15_CALL1) D15_FN1(self + S15_CALL1);
#elif defined(S15_CALL2)
        if (self + S15_CALL2) D15_FN2(self + S15_CALL2, D15_ARG2);
#endif
#ifdef S16_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S16_SMART));
#elif defined(S16_CALL1)
        if (self + S16_CALL1) D16_FN1(self + S16_CALL1);
#elif defined(S16_CALL2)
        if (self + S16_CALL2) D16_FN2(self + S16_CALL2, D16_ARG2);
#endif
#ifdef S17_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S17_SMART));
#elif defined(S17_CALL1)
        if (self + S17_CALL1) D17_FN1(self + S17_CALL1);
#elif defined(S17_CALL2)
        if (self + S17_CALL2) D17_FN2(self + S17_CALL2, D17_ARG2);
#endif
#ifdef S18_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S18_SMART));
#elif defined(S18_CALL1)
        if (self + S18_CALL1) D18_FN1(self + S18_CALL1);
#elif defined(S18_CALL2)
        if (self + S18_CALL2) D18_FN2(self + S18_CALL2, D18_ARG2);
#endif
#ifdef S19_SMART
        DestroySmartPtr(reinterpret_cast<NiSmartPtr*>(self + S19_SMART));
#elif defined(S19_CALL1)
        if (self + S19_CALL1) D19_FN1(self + S19_CALL1);
#elif defined(S19_CALL2)
        if (self + S19_CALL2) D19_FN2(self + S19_CALL2, D19_ARG2);
#endif
#ifdef INLINED_NIREF_BASE
        if (self) {
            *reinterpret_cast<const void**>(self) = &gNiRefVtable;
            int enabled = OSDisableInterrupts();
            --gNiRefCount;
            OSRestoreInterrupts(enabled != 0);
        }
#elif !defined(NO_BASE)
        BaseDtor(self, 0);
#endif
        if (mode > 0) {
            NiDeleteObject(self, OBJ_SIZE);
        }
    }
    return self;
}
