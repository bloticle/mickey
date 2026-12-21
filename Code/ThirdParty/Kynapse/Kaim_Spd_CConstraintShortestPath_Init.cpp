extern "C" {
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
void fn_1_41B3E8(void) {}
int fn_1_41B3EC(void) { return 1; }
extern void* lbl_1_data_414B8[];
extern unsigned char lbl_1_bss_39E7C[];
struct Obj_fn_1_41B3F4 {
    void* vtbl;
    unsigned int m_4;
};
static inline Obj_fn_1_41B3F4* Init_fn_1_41B3F4(void* p) {
    Obj_fn_1_41B3F4* r = (Obj_fn_1_41B3F4*)p;
    if (r != 0) {
        r->m_4 = 0;
        r->vtbl = lbl_1_data_414B8;
    }
    return r;
}
Obj_fn_1_41B3F4* fn_1_41B3F4(void) {
    void* obj = 0;
    KaimAllocator* alloc = (KaimAllocator*)lbl_1_bss_4E1BC;
    void* res = alloc->Alloc(8, &obj);
    if (lbl_1_bss_4E1C0 != 0) {
        lbl_1_bss_4E1C0(obj, 8, res);
    }
    Obj_fn_1_41B3F4* r = Init_fn_1_41B3F4(obj);
    ((KaimClassMeta*)lbl_1_bss_39E7C)->SetMeta(r->vtbl);
    return r;
}
}
