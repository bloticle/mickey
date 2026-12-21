extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void* lbl_1_data_41F88[];
extern void fn_1_1C3154(void*);
extern void fn_8000D664(void*, void (*)(void*, int), void (*)(void*), int);
void* fn_1_421BBC(void* self, int flag);

struct Obj421B24 {
    void* vtbl;
    void* m_4;
    unsigned char pad[0x10];
    unsigned int m_18;
};
Obj421B24* fn_1_421B24(Obj421B24* self, int flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_41F88;
        if (self->m_18 != 0) {
            void* p = self->m_4;
            if (p != 0) {
                fn_8000D664(p, (void (*)(void*, int))fn_1_421BBC, fn_1_1C3154, 0);
            }
        }
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
void* fn_1_421BBC(void* self, int flag) {
    if (self != 0 && flag > 0) lbl_1_data_45F60(self);
    return self;
}
void* fn_1_421C08(void* self, int flag) {
    if (self != 0 && flag > 0) lbl_1_data_45F60(self);
    return self;
}
}
