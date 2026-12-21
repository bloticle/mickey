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

extern char lbl_1_data_40ED8[];
extern void* lbl_1_data_40E80[];
extern unsigned char lbl_1_bss_36158[];
extern unsigned char lbl_1_bss_36164[];
extern const float lbl_1_rodata_29250;

struct CEntityTorsoOrientationObj : public CEntityAttrBase {
    float m_x;
    float m_y;
    float m_z;
};

static inline CEntityTorsoOrientationObj* MakeObj(void* p) {
    CEntityTorsoOrientationObj* r = (CEntityTorsoOrientationObj*)p;
    if (r != 0) {
        *(void***)r = (void**)lbl_1_data_40E80;
        float v = lbl_1_rodata_29250;
        r->m_x = v;
        r->m_y = v;
        r->m_z = v;
    }
    return r;
}

CEntityTorsoOrientationObj* fn_1_419240(void) {
    void* obj = 0;
    KaimAllocator* alloc = (KaimAllocator*)lbl_1_bss_4E1BC;
    void* res = alloc->Alloc(0x10, &obj);
    if (lbl_1_bss_4E1C0 != 0) {
        lbl_1_bss_4E1C0(obj, 0x10, res);
    }
    CEntityTorsoOrientationObj* r = MakeObj(obj);
    ((KaimClassMeta*)lbl_1_bss_36164)->SetMeta(*(void**)r);
    return r;
}

void* fn_1_41933C(CEntityTorsoOrientationObj* self, CEntityTorsoOrientationObj* other) {
    unsigned int id1 = self->GetTypeID();
    unsigned int id2 = other->GetTypeID();
    if (id2 == id1) {
        self->m_x = other->m_x;
        self->m_y = other->m_y;
        self->m_z = other->m_z;
    }
    return self;
}

void* fn_1_4193C4(void) {
    return lbl_1_bss_36164;
}

void* fn_1_4193D0(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}

void fn_1_41941C(void) {
    fn_1_45FEF0(lbl_1_bss_36164, lbl_1_data_40ED8, (void* (*)())fn_1_419240, 0);
    __register_global_object(lbl_1_bss_36164, (void*)fn_1_417500, lbl_1_bss_36158);
}
}
