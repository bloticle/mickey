extern "C" {
extern void* lbl_1_data_41FF0[];
extern void* lbl_1_bss_5A108;
extern void fn_1_422004();
extern void fn_1_422090();
extern void fn_1_456934(void*, void*, void*);
extern void fn_1_4569AC(void*, void*, void*);
struct PathObjMgr {
    void* vtbl;
    void* m_4; void* m_8; void* m_c;
    void* m_10; void* m_14; void* m_18;
    void* m_1c;
    void* m_20;
};
PathObjMgr* fn_1_42198C(PathObjMgr* self) {
    self->vtbl = lbl_1_data_41FF0;
    self->m_20 = 0;
    fn_1_456934(lbl_1_bss_5A108, (void*)fn_1_422004, self);
    fn_1_4569AC(lbl_1_bss_5A108, (void*)fn_1_422090, self);
    self->m_4 = 0;
    self->m_8 = 0;
    self->m_c = 0;
    self->m_14 = 0;
    self->m_18 = 0;
    self->m_10 = 0;
    return self;
}
}
