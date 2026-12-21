extern "C" {
void* fn_1_4165D8(void*, int);
void fn_1_455DEC(void*, const char*, void (*)(), void*);
void __register_global_object(void*, void*, void*);
extern void (*lbl_1_data_45F60)(void*);
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
extern signed char lbl_1_bss_11E2;
extern char lbl_1_data_40910[];
extern void* lbl_1_data_408C0[];
extern unsigned char lbl_1_bss_35F48[];
extern unsigned char lbl_1_bss_35F54[];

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

struct CActionBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual unsigned int GetTypeID() const;
};

struct CActionRotateObj : public CActionBase {
    unsigned char m_enabled;
    float m_value;
};

struct CActionRotateClass {
    void* m_ptr0;
    void* m_meta;
    void SetMeta(void* meta) {
        if (m_meta == 0) {
            m_meta = meta;
            GetClassRegistry().PushBack(this);
        }
    }
};

static inline CActionRotateObj* MakeRotate(void* p) {
    CActionRotateObj* r = (CActionRotateObj*)p;
    if (r != 0) {
        r->m_enabled = 0;
        *(void***)r = (void**)lbl_1_data_408C0;
    }
    return r;
}


CActionRotateObj* fn_1_416688(void) {
    void* obj = 0;
    KaimAllocator* alloc = (KaimAllocator*)lbl_1_bss_4E1BC;
    void* res = alloc->Alloc(0xC, &obj);
    if (lbl_1_bss_4E1C0 != 0) {
        lbl_1_bss_4E1C0(obj, 0xC, res);
    }
    CActionRotateObj* r = MakeRotate(obj);
    ((CActionRotateClass*)lbl_1_bss_35F54)->SetMeta(*(void**)r);
    return r;
}


void* fn_1_416778(CActionRotateObj* self, CActionRotateObj* other) {
    unsigned int id1 = self->GetTypeID();
    unsigned int id2 = other->GetTypeID();
    if (id2 == id1) {
        self->m_value = other->m_value;
        self->m_enabled = 1;
    }
    return self;
}

void* fn_1_4167F8(void) {
    return lbl_1_bss_35F54;
}

void* fn_1_416804(void* self, int flag) {
    if (self != 0 && flag > 0) {
        lbl_1_data_45F60(self);
    }
    return self;
}

void fn_1_416850(void) {
    fn_1_455DEC(lbl_1_bss_35F54, lbl_1_data_40910, (void (*)())fn_1_416688, 0);
    __register_global_object(lbl_1_bss_35F54, (void*)fn_1_4165D8, lbl_1_bss_35F48);
}
}
