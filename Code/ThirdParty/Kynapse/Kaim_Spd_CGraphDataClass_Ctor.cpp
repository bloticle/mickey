extern "C" {
extern void __register_global_object(void* obj, void* dtor, void* node);
extern void fn_1_420754();
extern unsigned int fn_1_456A24();
extern unsigned char fn_1_420B54(void*);
extern void* lbl_1_data_41E00[];
extern unsigned int lbl_1_data_45A10;
extern signed char lbl_1_bss_41A70;
extern unsigned char lbl_1_data_41D28;
extern unsigned char lbl_1_bss_41B78[];
struct NamedPtr { const char* name; };
struct PtrTable { NamedPtr* items[0x40]; int count; };
extern PtrTable lbl_1_bss_41A74;
static inline PtrTable& GetTbl2() {
    if (!lbl_1_bss_41A70) {
        if (lbl_1_data_41D28) { lbl_1_bss_41A74.count = 0; }
        lbl_1_data_41D28 = 0;
        __register_global_object(&lbl_1_bss_41A74, (void*)fn_1_420754, lbl_1_bss_41B78);
        lbl_1_bss_41A70 = 1;
    }
    return lbl_1_bss_41A74;
}
struct GraphDataClass {
    const char* name;
    void* m_4;
    int m_8;
    void* vtbl;
    void* m_10;
    void* m_14;
    unsigned int m_18;
};
GraphDataClass* fn_1_420A2C(GraphDataClass* self, const char* name, void* factory, void* a5, unsigned int a6, int a7) {
    self->m_4 = 0;
    self->vtbl = lbl_1_data_41E00;
    self->name = name;
    if (!fn_1_420B54(self)) {
        self->m_8 = -1;
    } else {
        self->m_8 = GetTbl2().count - 1;
    }
    self->m_10 = factory;
    self->m_14 = a5;
    if (a6 == 1) self->m_18 = fn_1_456A24();
    else self->m_18 = 0;
    if (a7 != 0) lbl_1_data_45A10 |= self->m_18;
    return self;
}
}
