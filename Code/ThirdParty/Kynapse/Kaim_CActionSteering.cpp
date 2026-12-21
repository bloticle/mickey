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
void* fn_1_4165D8(void*, int);
struct CActionBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned int GetTypeID() const;
};

int fn_1_190BF4(int);
extern char lbl_1_data_409D0[];
extern void* lbl_1_data_40980[];
extern unsigned char lbl_1_bss_35F98[];
extern unsigned char lbl_1_bss_35FA4[];
extern const float lbl_1_rodata_291E8;
extern const float lbl_1_rodata_291EC;

struct CActionSteeringObj : public CActionBase {
    unsigned char m_enabled;
    float m_value;
};

static inline CActionSteeringObj* MakeObj(void* p) {
    CActionSteeringObj* r = (CActionSteeringObj*)p;
    if (r != 0) {
        r->m_enabled = 0;
        *(void***)r = (void**)lbl_1_data_40980;
    }
    return r;
}

CActionSteeringObj* fn_1_416AD0(void) {
    void* obj = 0;
    KaimAllocator* alloc = (KaimAllocator*)lbl_1_bss_4E1BC;
    void* res = alloc->Alloc(0xC, &obj);
    if (lbl_1_bss_4E1C0 != 0) {
        lbl_1_bss_4E1C0(obj, 0xC, res);
    }
    CActionSteeringObj* r = MakeObj(obj);
    ((KaimClassMeta*)lbl_1_bss_35FA4)->SetMeta(*(void**)r);
    return r;
}

void* fn_1_416BC0(CActionSteeringObj* self, CActionSteeringObj* other) {
    unsigned int id1 = self->GetTypeID();
    unsigned int id2 = other->GetTypeID();
    if (id2 == id1) {
        float val = other->m_value;
        do {
            if (lbl_1_rodata_291E8 <= val && val <= lbl_1_rodata_291EC) {
                self->m_value = val;
            }
        } while (fn_1_190BF4(1) != 0);
        self->m_enabled = 1;
    }
    return self;
}

void* fn_1_416CA8(void) {
    return lbl_1_bss_35FA4;
}

void* fn_1_416CB4(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}

void fn_1_416D00(void) {
    fn_1_455DEC(lbl_1_bss_35FA4, lbl_1_data_409D0, (void* (*)())fn_1_416AD0, 0);
    __register_global_object(lbl_1_bss_35FA4, (void*)fn_1_4165D8, lbl_1_bss_35F98);
}
}
