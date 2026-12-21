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

struct CEntityAttrBase {
    virtual void v0();
    virtual void v1();
    virtual unsigned int GetTypeID() const;
};

int fn_1_190BF4(int);
struct CEntityVisualAcutenessObj;
void fn_1_419674(CEntityVisualAcutenessObj* self, float a);
struct KaimWorldConfig {
    unsigned char pad[0xC];
    float m_scale;
};
struct VisualAcutenessConsts {
    float m_def;
    float m_mul;
    float m_angle;
};
extern KaimWorldConfig* lbl_1_bss_5A108;
extern char lbl_1_data_40F48[];
extern void* lbl_1_data_40EF0[];
extern unsigned char lbl_1_bss_36180[];
extern unsigned char lbl_1_bss_3618C[];
extern const float lbl_1_rodata_29258[];
extern const float lbl_1_rodata_29264;
extern const float lbl_1_rodata_29268;

struct CEntityVisualAcutenessObj : public CEntityAttrBase {
    float m_dist;
    float m_angle;
    
};

static inline CEntityVisualAcutenessObj* MakeObj(void* p, const float* c) {
    CEntityVisualAcutenessObj* r = (CEntityVisualAcutenessObj*)p;
    if (r != 0) {
        *(void***)r = (void**)lbl_1_data_40EF0;
        float s = lbl_1_bss_5A108 ? lbl_1_bss_5A108->m_scale : c[0];
        r->m_dist = c[1] * s;
        r->m_angle = c[2];
    }
    return r;
}

CEntityVisualAcutenessObj* fn_1_419478(void) {
    const float* c = lbl_1_rodata_29258;
    void* obj = 0;
    KaimAllocator* alloc = (KaimAllocator*)lbl_1_bss_4E1BC;
    void* res = alloc->Alloc(0xC, &obj);
    if (lbl_1_bss_4E1C0 != 0) {
        lbl_1_bss_4E1C0(obj, 0xC, res);
    }
    CEntityVisualAcutenessObj* r = MakeObj(obj, c);
    ((KaimClassMeta*)lbl_1_bss_3618C)->SetMeta(*(void**)r);
    return r;
}

void* fn_1_4195A0(CEntityVisualAcutenessObj* self, CEntityVisualAcutenessObj* other) {
    unsigned int id1 = self->GetTypeID();
    unsigned int id2 = other->GetTypeID();
    if (id2 == id1) {
        float dist = other->m_dist;
        do {
            if (lbl_1_rodata_29264 <= dist) {
                self->m_dist = dist;
            }
        } while (fn_1_190BF4(1) != 0);
        fn_1_419674(self, other->m_angle);
    }
    return self;
}

void* fn_1_419668(void) {
    return lbl_1_bss_3618C;
}

void fn_1_419674(CEntityVisualAcutenessObj* self, float a) {
    if (a < lbl_1_rodata_29264) {
        self->m_angle = lbl_1_rodata_29264;
    } else if (a > lbl_1_rodata_29268) {
        self->m_angle = lbl_1_rodata_29268;
    } else {
        self->m_angle = a;
    }
}

void* fn_1_4196AC(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}

void fn_1_4196F8(void) {
    fn_1_45FEF0(lbl_1_bss_3618C, lbl_1_data_40F48, (void* (*)())fn_1_419478, 0);
    __register_global_object(lbl_1_bss_3618C, (void*)fn_1_417500, lbl_1_bss_36180);
}
}
