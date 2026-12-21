extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void* lbl_1_data_41FF0[];
extern void* lbl_1_bss_5A108;
extern void fn_1_1C3154(void*);
extern void* fn_1_421C08(void*, int);
extern void fn_1_422004();
extern void fn_1_422090();
extern void fn_1_456970(void*, void*, void*);
extern void fn_1_4569E8(void*, void*, void*);
extern void fn_8000D664(void*, void (*)(void*, int), void (*)(void*), int);
struct VirtDtor { virtual void Dtor(int); };
struct PathObjMgr {
    void* vtbl;
    void* m_4;
    unsigned char pad[0xC];
    void* m_14;
    unsigned char pad2[0x8];
    VirtDtor* m_20;
};
PathObjMgr* fn_1_421A20(PathObjMgr* self, int flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_41FF0;
        void* p14 = self->m_14;
        if (p14 != 0) { if (p14 != 0) fn_8000D664(p14, (void (*)(void*, int))fn_1_421C08, fn_1_1C3154, 0); }
        if (self->m_4 != 0) lbl_1_data_45F60(self->m_4);
        VirtDtor* p20 = self->m_20;
        if (p20 != 0) { if (p20 != 0) p20->Dtor(1); }
        fn_1_456970(lbl_1_bss_5A108, (void*)fn_1_422004, self);
        fn_1_4569E8(lbl_1_bss_5A108, (void*)fn_1_422090, self);
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
}
