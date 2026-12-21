extern "C" {
extern void (*lbl_1_data_45F60)(void*);
struct Obj41EFD4 {
    unsigned char pad[0x100];
    void* m_100;
};
Obj41EFD4* fn_1_41EFD4(Obj41EFD4* self, int flag) {
    if (self != 0) {
        self->m_100 = 0;
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
}
