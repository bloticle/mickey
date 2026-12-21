extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void* lbl_1_data_41BE0[];
extern void* lbl_1_data_41948[];
extern void fn_1_1C3154(void*);
extern void fn_8000D664(void*, void (*)(void*, int), void (*)(void*), int);
void* fn_1_41FC68(void* self, int flag);

struct Obj41FBD0 {
    void* vtbl;
    void* m_4;
    unsigned char pad[0x10];
    unsigned int m_18;
};
Obj41FBD0* fn_1_41FBD0(Obj41FBD0* self, int flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_41BE0;
        if (self->m_18 != 0) {
            void* p = self->m_4;
            if (p != 0) {
                fn_8000D664(p, (void (*)(void*, int))fn_1_41FC68, fn_1_1C3154, 0);
            }
        }
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
void* fn_1_41FC68(void* self, int flag) {
    if (self != 0 && flag > 0) lbl_1_data_45F60(self);
    return self;
}
struct Obj41FCB4 {
    void* vtbl;
    unsigned int m_4;
    void* m_8;
    void* m_c;
    unsigned char m_10;
};
void fn_1_41FCB4(Obj41FCB4* self) {
    self->vtbl = lbl_1_data_41948;
    self->m_8 = 0;
    self->m_c = 0;
    self->m_10 = 0;
}
}
