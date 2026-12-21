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
extern char lbl_1_data_40D18[];
extern void* lbl_1_data_40CC8[];
extern unsigned char lbl_1_bss_360D8[];
extern unsigned char lbl_1_bss_360E4[];
extern const float lbl_1_rodata_29218;
extern const float lbl_1_rodata_2921C;

struct CEntityMaxSpeedObj : public CEntityAttrBase {
    float m_value;
};

static inline CEntityMaxSpeedObj* MakeObj(void* p) {
    CEntityMaxSpeedObj* r = (CEntityMaxSpeedObj*)p;
    if (r != 0) {
        *(void***)r = (void**)lbl_1_data_40CC8;
        float s = lbl_1_bss_5A108 ? lbl_1_bss_5A108->m_scale : lbl_1_rodata_29218;
        r->m_value = lbl_1_rodata_2921C * s;
    }
    return r;
}

CEntityMaxSpeedObj* fn_1_417EA8(void) {
    void* obj = 0;
    KaimAllocator* alloc = (KaimAllocator*)lbl_1_bss_4E1BC;
    void* res = alloc->Alloc(0x8, &obj);
    if (lbl_1_bss_4E1C0 != 0) {
        lbl_1_bss_4E1C0(obj, 0x8, res);
    }
    CEntityMaxSpeedObj* r = MakeObj(obj);
    ((KaimClassMeta*)lbl_1_bss_360E4)->SetMeta(*(void**)r);
    return r;
}

void* fn_1_417FC0(CEntityMaxSpeedObj* self, CEntityMaxSpeedObj* other) {
    unsigned int id1 = self->GetTypeID();
    unsigned int id2 = other->GetTypeID();
    if (id2 == id1) {
        self->m_value = other->m_value;
    }
    return self;
}

void* fn_1_418038(void) {
    return lbl_1_bss_360E4;
}

void* fn_1_418044(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}

void fn_1_418090(void) {
    fn_1_45FEF0(lbl_1_bss_360E4, lbl_1_data_40D18, (void* (*)())fn_1_417EA8, 0);
    __register_global_object(lbl_1_bss_360E4, (void*)fn_1_417500, lbl_1_bss_360D8);
}
}
