extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void (*lbl_1_bss_4E1C0)(void*, int, void*);
extern void* lbl_1_bss_4E1BC;
extern signed char lbl_1_bss_11E2;
struct KaimAllocator {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4();
    virtual void* Alloc(int size, void** out);
};
struct KaimClassRegistry {
    void* list[0xF00];
    int count;
    void PushBack(void* p) { list[count++] = p; }
};
extern KaimClassRegistry lbl_1_bss_11E4;
static inline KaimClassRegistry& GetClassRegistry() {
    if (!lbl_1_bss_11E2) { lbl_1_bss_11E4.count = 0; lbl_1_bss_11E2 = 1; }
    return lbl_1_bss_11E4;
}
struct KaimClassMeta {
    void* m_ptr0; void* m_meta;
    void SetMeta(void* meta) { if (m_meta == 0) { m_meta = meta; GetClassRegistry().PushBack(this); } }
};
extern void* lbl_1_data_41758[];
extern unsigned char lbl_1_bss_3DD04[];
struct WrapObj { void* vtbl; void* m_4; };
static inline WrapObj* Init_41DDB0(void* p) {
    WrapObj* r = (WrapObj*)p;
    if (r != 0) { r->vtbl = lbl_1_data_41758; r->m_4 = 0; }
    return r;
}
WrapObj* fn_1_41DDB0(void) {
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(8, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 8, res);
    WrapObj* r = Init_41DDB0(obj);
    ((KaimClassMeta*)lbl_1_bss_3DD04)->SetMeta(r->vtbl);
    return r;
}
}
