extern "C" {
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
extern signed char lbl_1_bss_11E2;
struct KaimAllocator {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4();
    virtual void* Alloc(int size, void** out);
};
struct KaimClassRegistry { void* list[0xF00]; int count; void PushBack(void* p) { list[count++] = p; } };
extern KaimClassRegistry lbl_1_bss_11E4;
static inline KaimClassRegistry& GetClassRegistry() {
    if (!lbl_1_bss_11E2) { lbl_1_bss_11E4.count = 0; lbl_1_bss_11E2 = 1; }
    return lbl_1_bss_11E4;
}
struct KaimClassMeta {
    void* m_ptr0; void* m_meta;
    void SetMeta(void* meta) { if (m_meta == 0) { m_meta = meta; GetClassRegistry().PushBack(this); } }
};
extern void* lbl_1_data_41E20[];
extern unsigned char lbl_1_bss_41B94[];
extern const float lbl_1_rodata_292C0;
struct GraphWithCount { unsigned char pad[0x14]; int m_14; };
struct PathCostDataObj {
    void* vtbl;
    void* m_4;
    void* m_8;
    int m_c;
    float m_10;
    int m_14;
};
PathCostDataObj* fn_1_420D58(PathCostDataObj* self, GraphWithCount* cls);
void* fn_1_420C68(GraphWithCount* arg) {
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(0x18, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 0x18, res);
    void* r = obj ? fn_1_420D58((PathCostDataObj*)obj, arg) : obj;
    ((KaimClassMeta*)lbl_1_bss_41B94)->SetMeta(*(void**)r);
    return r;
}
PathCostDataObj* fn_1_420D58(PathCostDataObj* self, GraphWithCount* cls) {
    self->m_4 = cls;
    self->vtbl = lbl_1_data_41E20;
    self->m_10 = lbl_1_rodata_292C0;
    self->m_14 = 0;
    int n = cls->m_14;
    self->m_c = n;
    if (n != 0) {
        int sz = n * n;
        void* buf = 0;
        void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(sz, &buf);
        if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(buf, sz, res);
        self->m_8 = buf;
    } else {
        self->m_8 = 0;
    }
    return self;
}
}
