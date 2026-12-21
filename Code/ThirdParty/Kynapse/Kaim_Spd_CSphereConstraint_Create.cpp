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
extern unsigned char fn_1_4604E8(void*);
extern void fn_1_460454(void*, void*);
extern void* lbl_1_data_41320[];
extern unsigned char lbl_1_bss_39F1C[];
extern const float lbl_1_rodata_29288;
struct Elem16 { unsigned char d[0x10]; };
struct Container {
    unsigned char pad[0xF8];
    Elem16 items[0x14];
    unsigned int m_238;
    unsigned int m_count;
};
void fn_1_41CF84(Container* self) {
    for (unsigned int i = 0; i < self->m_count; i++) {
        if (!fn_1_4604E8(&self->items[i])) {
            fn_1_460454(&self->items[i], &self->items[self->m_count - 1]);
            self->m_count--;
            i--;
        }
    }
}
struct SphereObj {
    void* vtbl;
    unsigned int m_4;
    float m_8, m_c, m_10, m_14;
};
static inline SphereObj* Init_41D01C(void* p) {
    SphereObj* r = (SphereObj*)p;
    if (r != 0) {
        r->m_4 = 0;
        r->vtbl = lbl_1_data_41320;
        float z = lbl_1_rodata_29288;
        r->m_8 = z; r->m_c = z; r->m_10 = z; r->m_14 = z;
    }
    return r;
}
SphereObj* fn_1_41D01C(void) {
    void* obj = 0;
    void* res = ((KaimAllocator*)lbl_1_bss_4E1BC)->Alloc(0x18, &obj);
    if (lbl_1_bss_4E1C0 != 0) lbl_1_bss_4E1C0(obj, 0x18, res);
    SphereObj* r = Init_41D01C(obj);
    ((KaimClassMeta*)lbl_1_bss_39F1C)->SetMeta(r->vtbl);
    return r;
}
}
