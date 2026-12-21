extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void* lbl_1_data_41030[];
extern void* lbl_1_data_418A4[];
extern void* lbl_1_data_41AE8[];
extern void fn_1_1C3154(void*);
extern void* fn_1_419A24(void*, int);
extern void fn_8000D664(void*, void (*)(void*, int), void (*)(void*), int);

struct Obj420330 {
    void* vtbl;
    void* m_4;
};
void fn_1_420330(Obj420330* self) {
    self->vtbl = lbl_1_data_41030;
    self->m_4 = 0;
}
void* fn_1_420348(void* self, int flag) {
    if (self != 0 && flag > 0) lbl_1_data_45F60(self);
    return self;
}
struct Obj420394 {
    void* vtbl;
    unsigned int m_4;
    void* m_8;
    void* m_c;
    unsigned char m_10;
};
void fn_1_420394(Obj420394* self) {
    self->vtbl = lbl_1_data_418A4;
    self->m_8 = 0;
    self->m_c = 0;
    self->m_10 = 0;
}
struct VirtDel {
    virtual void Dtor(int);
};
struct GraphSlot {
    unsigned char pad[0x24];
    void* m_24;
    VirtDel* m_28;
    VirtDel* m_2c;
    void* m_30;
    void* m_34;
    void* m_38;
    void* m_3c;
};
void fn_1_4203B4(GraphSlot* self) {
    VirtDel* p28 = self->m_28;
    if (p28 != 0) { if (p28 != 0) { if (p28 != 0) { p28->Dtor(1); } } }
    VirtDel* p2c = self->m_2c;
    if (p2c != 0) { if (p2c != 0) { if (p2c != 0) { p2c->Dtor(1); } } }
    void* p30 = self->m_30;
    if (p30 != 0) { if (p30 != 0) { fn_8000D664(p30, (void (*)(void*, int))fn_1_419A24, fn_1_1C3154, 0); } }
    void* p34 = self->m_34;
    if (p34 != 0) { if (p34 != 0) { fn_8000D664(p34, (void (*)(void*, int))fn_1_419A24, fn_1_1C3154, 0); } }
    void* p38 = self->m_38;
    if (p38 != 0) { lbl_1_data_45F60(p38); }
    void* p3c = self->m_3c;
    if (p3c != 0) { lbl_1_data_45F60(p3c); }
    self->m_24 = 0;
    self->m_28 = 0;
    self->m_2c = 0;
    self->m_30 = 0;
    self->m_34 = 0;
    self->m_38 = 0;
    self->m_3c = 0;
}
struct Obj4204D4 {
    void* vtbl;
    void* m_4;
    unsigned char pad[0x10];
    unsigned int m_18;
};
Obj4204D4* fn_1_4204D4(Obj4204D4* self, int flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_41AE8;
        if (self->m_18 != 0) {
            void* p = self->m_4;
            if (p != 0) {
                fn_8000D664(p, (void (*)(void*, int))fn_1_420348, fn_1_1C3154, 0);
            }
        }
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
}
