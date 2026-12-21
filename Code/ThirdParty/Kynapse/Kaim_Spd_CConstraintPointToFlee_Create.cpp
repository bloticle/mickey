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
extern void* fn_1_41C85C(void*);
extern unsigned char lbl_1_bss_39EF4[];
void* fn_1_41C77C(void) {
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(0x248, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 0x248, res);
    void* r = obj ? fn_1_41C85C(obj) : obj;
    ((KaimClassMeta*)lbl_1_bss_39EF4)->SetMeta(*(void**)r);
    return r;
}
}
