extern "C" {
void fn_1_45FEF0(void*, const char*, void* (*)(), void*);
void __register_global_object(void*, void*, void*);
void* fn_1_417500(void*, int);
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

void* fn_1_4184B4(void*);
void* fn_1_418508(void*, int);
extern void* lbl_1_data_40DE0[];
extern unsigned char lbl_1_bss_3613C[];

struct CEntityOutlineMDB {
    void* vtbl;
};

CEntityOutlineMDB* fn_1_418ECC(CEntityOutlineMDB* self);

CEntityOutlineMDB* fn_1_418DEC(void) {
    void* obj = 0;
    KaimAllocator* alloc = (KaimAllocator*)lbl_1_bss_4E1BC;
    void* res = alloc->Alloc(0x30, &obj);
    if (lbl_1_bss_4E1C0 != 0) {
        lbl_1_bss_4E1C0(obj, 0x30, res);
    }
    CEntityOutlineMDB* r = (CEntityOutlineMDB*)obj;
    if (r != 0) {
        r = fn_1_418ECC(r);
    }
    ((KaimClassMeta*)lbl_1_bss_3613C)->SetMeta(*(void**)r);
    return r;
}

CEntityOutlineMDB* fn_1_418ECC(CEntityOutlineMDB* self) {
    fn_1_4184B4(self);
    self->vtbl = lbl_1_data_40DE0;
    return self;
}

void* fn_1_418F08(void* self, int flag) {
    if (self != 0) {
        fn_1_418508(self, 0);
        if (flag > 0) {
            lbl_1_data_45F60(self);
        }
    }
    return self;
}
}
