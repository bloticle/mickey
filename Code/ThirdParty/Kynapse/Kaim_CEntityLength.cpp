extern "C" {
void fn_1_455DEC(void*, const char*, void* (*)(), void*);
void __register_global_object(void*, void*, void*);
extern void (*lbl_1_data_45F60)(void*);
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
extern signed char lbl_1_bss_11E2;

struct KaimAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void* Alloc(int size, void** out);
};

struct KaimClassRegistry {
    void* list[0xF00];
    int count;
    void PushBack(void* p) {
        list[count++] = p;
    }
};

extern KaimClassRegistry lbl_1_bss_11E4;

static inline KaimClassRegistry& GetClassRegistry() {
    if (!lbl_1_bss_11E2) {
        lbl_1_bss_11E4.count = 0;
        lbl_1_bss_11E2 = 1;
    }
    return lbl_1_bss_11E4;
}

struct KaimClassMeta {
    void* m_ptr0;
    void* m_meta;
    void SetMeta(void* meta) {
        if (m_meta == 0) {
            m_meta = meta;
            GetClassRegistry().PushBack(this);
        }
    }
};
void* fn_1_417500(void*, int);
void fn_1_45FEF0(void*, const char*, void* (*)(), void*);
struct CEntityAttrBase {
    virtual void v0();
    virtual void v1();
    virtual unsigned int GetTypeID() const;
};

struct KaimWorldConfig {
    unsigned char pad[0xC];
    float m_scale;
};
extern KaimWorldConfig* lbl_1_bss_5A108;
extern char lbl_1_data_40CB8[];
extern void* lbl_1_data_40C70[];
extern unsigned char lbl_1_bss_360B0[];
extern unsigned char lbl_1_bss_360BC[];
extern const float lbl_1_rodata_29210;
extern const float lbl_1_rodata_29214;

struct CEntityLengthObj : public CEntityAttrBase {
    float m_value;
};

static inline CEntityLengthObj* MakeObj(void* p) {
    CEntityLengthObj* r = (CEntityLengthObj*)p;
    if (r != 0) {
        *(void***)r = (void**)lbl_1_data_40C70;
        float s = lbl_1_bss_5A108 ? lbl_1_bss_5A108->m_scale : lbl_1_rodata_29210;
        r->m_value = lbl_1_rodata_29214 * s;
    }
    return r;
}

CEntityLengthObj* fn_1_417C64(void) {
    void* obj = 0;
    KaimAllocator* alloc = (KaimAllocator*)lbl_1_bss_4E1BC;
    void* res = alloc->Alloc(0x8, &obj);
    if (lbl_1_bss_4E1C0 != 0) {
        lbl_1_bss_4E1C0(obj, 0x8, res);
    }
    CEntityLengthObj* r = MakeObj(obj);
    ((KaimClassMeta*)lbl_1_bss_360BC)->SetMeta(*(void**)r);
    return r;
}

void* fn_1_417D7C(CEntityLengthObj* self, CEntityLengthObj* other) {
    unsigned int id1 = self->GetTypeID();
    unsigned int id2 = other->GetTypeID();
    if (id2 == id1) {
        self->m_value = other->m_value;
    }
    return self;
}

void* fn_1_417DF4(void) {
    return lbl_1_bss_360BC;
}

void* fn_1_417E00(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}

void fn_1_417E4C(void) {
    fn_1_45FEF0(lbl_1_bss_360BC, lbl_1_data_40CB8, (void* (*)())fn_1_417C64, 0);
    __register_global_object(lbl_1_bss_360BC, (void*)fn_1_417500, lbl_1_bss_360B0);
}
}
