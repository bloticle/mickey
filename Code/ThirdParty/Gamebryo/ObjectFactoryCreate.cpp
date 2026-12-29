#ifndef FUNC_NAME
#define FUNC_NAME ObjectFactoryCreate_Default
#endif
#ifndef ALLOC_SIZE
#define ALLOC_SIZE 0x8
#endif
#ifndef FLAGS_VAL
#define FLAGS_VAL 0
#endif

extern "C" void* NiNewObject(unsigned int size, unsigned int* flags);

#if defined(VARIANT_VGET_BYTE) || defined(VARIANT_VGET_STRUCT)
#ifndef CTOR_FN
#define CTOR_FN Ctor_Default
#endif

struct VGetTarget {
    virtual void Pad00() = 0; virtual void Pad04() = 0; virtual void Pad08() = 0; virtual void Pad0C() = 0;
    virtual void Pad10() = 0; virtual void Pad14() = 0; virtual void Pad18() = 0; virtual void Pad1C() = 0;
    virtual void Pad20() = 0; virtual void Pad24() = 0; virtual void Pad28() = 0; virtual void Pad2C() = 0;
    virtual void Pad30() = 0; virtual void Pad34() = 0; virtual void Pad38() = 0; virtual void Pad3C() = 0;
    virtual void Pad40() = 0; virtual void Pad44() = 0; virtual void Pad48() = 0; virtual void Pad4C() = 0;
    virtual void Pad50() = 0; virtual void Pad54() = 0; virtual void Pad58() = 0; virtual void Pad5C() = 0;
    virtual void Pad60() = 0; virtual void Pad64() = 0; virtual void Pad68() = 0; virtual void Pad6C() = 0;
    virtual void Pad70() = 0; virtual void Pad74() = 0; virtual void Pad78() = 0; virtual void Pad7C() = 0;
    virtual void Pad80() = 0; virtual void Pad84() = 0; virtual void Pad88() = 0; virtual void Pad8C() = 0;
    virtual void Pad90() = 0; virtual void Pad94() = 0; virtual void Pad98() = 0; virtual void Pad9C() = 0;
    virtual void PadA0() = 0; virtual void PadA4() = 0; virtual void PadA8() = 0; virtual void PadAC() = 0;
    virtual void PadB0() = 0; virtual void PadB4() = 0; virtual void GetValC0(void* out) = 0; // +0xC0
};

#if defined(VARIANT_VGET_BYTE)
extern "C" void* CTOR_FN(void* obj, unsigned char val);

extern "C" void* FUNC_NAME(VGetTarget* self) {
    unsigned char val;
    self->GetValC0(&val);
    unsigned int flags = FLAGS_VAL;
    void* obj = NiNewObject(ALLOC_SIZE, &flags);
    if (obj != 0) {
        obj = CTOR_FN(obj, val);
    }
    return obj;
}
#else
#ifndef VAL_SIZE
#define VAL_SIZE 16
#endif
struct ValBuf { unsigned char data[VAL_SIZE]; };
extern "C" void* CTOR_FN(void* obj, const ValBuf* val);

extern "C" void* FUNC_NAME(VGetTarget* self) {
    unsigned int flags;
    ValBuf val;
    self->GetValC0(&val);
    flags = FLAGS_VAL;
    void* obj = NiNewObject(ALLOC_SIZE, &flags);
    if (obj != 0) {
        obj = CTOR_FN(obj, &val);
    }
    return obj;
}
#endif

#elif defined(VARIANT_GLOBAL_INIT)
#ifndef CTOR_FN
#define CTOR_FN Ctor_Default
#endif
#ifndef GLOBAL_PTR
#define GLOBAL_PTR GlobalPtr_Default
#endif
extern "C" void* CTOR_FN(void* obj);
extern "C" void* GLOBAL_PTR;

extern "C" void FUNC_NAME() {
    unsigned int flags = FLAGS_VAL;
    void* obj = NiNewObject(ALLOC_SIZE, &flags);
    if (obj != 0) {
        obj = CTOR_FN(obj);
    }
    GLOBAL_PTR = obj;
}

#elif defined(VARIANT_SKIP2_2PTR_FLOAT)
#ifndef CTOR_FN
#define CTOR_FN Ctor_Default
#endif
extern "C" void* CTOR_FN(void* obj, void* a, void* b, float f);

extern "C" void* FUNC_NAME(void*, void*, void* a, void* b, float f) {
    unsigned int flags = FLAGS_VAL;
    void* obj = NiNewObject(ALLOC_SIZE, &flags);
    if (obj != 0) {
        obj = CTOR_FN(obj, a, b, f);
    }
    return obj;
}

#elif defined(VARIANT_CTOR_IMM)
#ifndef CTOR_FN
#define CTOR_FN Ctor_Default
#endif
#ifndef CTOR_ARG0
#define CTOR_ARG0 0
#endif
extern "C" void* CTOR_FN(void* obj, int arg0);

extern "C" void* FUNC_NAME() {
    unsigned int flags = FLAGS_VAL;
    void* obj = NiNewObject(ALLOC_SIZE, &flags);
    if (obj != 0) {
        obj = CTOR_FN(obj, CTOR_ARG0);
    }
    return obj;
}

#elif defined(VARIANT_INLINE_REFOBJ)
#ifndef REF_COUNT_GLOBAL
#define REF_COUNT_GLOBAL lbl_807671A8
#endif
#ifndef BASE_VTBL
#define BASE_VTBL BaseVtbl_Default
#endif
#ifndef DERIVED_VTBL
#define DERIVED_VTBL DerivedVtbl_Default
#endif
extern "C" int OSDisableInterrupts();
extern "C" void OSRestoreInterrupts(int enabled);
extern "C" unsigned int REF_COUNT_GLOBAL;
extern "C" void* BASE_VTBL[];
extern "C" void* DERIVED_VTBL[];

struct InlineRefObject {
    void** vtable;
    unsigned int refCount;
};

extern "C" void* FUNC_NAME() {
    unsigned int flags = FLAGS_VAL;
    InlineRefObject* obj = (InlineRefObject*)NiNewObject(ALLOC_SIZE, &flags);
    if (obj != 0) {
        obj->vtable = BASE_VTBL;
        obj->refCount = 0;
        bool wasEnabled = OSDisableInterrupts() != 0;
        REF_COUNT_GLOBAL++;
        OSRestoreInterrupts(wasEnabled);
        obj->vtable = DERIVED_VTBL;
    }
    return obj;
}
#endif
