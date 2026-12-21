extern "C" {
extern void* lbl_1_data_40D28[];
extern void (*lbl_1_data_45F60)(void*);
void* fn_1_418110(void*, int);
void fn_1_4185C0(void*);
void fn_8000D664(void*, void (*)(void*, int), void (*)(void*), int);

struct CEntityOutline {
    void* vtbl;
    void* m_buf;
    void* m_slots;
};

static inline void KaimFreeAligned(void* p) {
    if (p != 0) { lbl_1_data_45F60((char*)p - 0x10); }
}

CEntityOutline* fn_1_418508(CEntityOutline* self, int flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_40D28;
        void* buf = self->m_buf;
        if (buf != 0) { if (buf != 0) { if (buf != 0) { lbl_1_data_45F60((char*)buf - 0x10); } } }
        void* slots = self->m_slots;
        if (slots != 0) {
            if (slots != 0) {
                fn_8000D664(slots, (void (*)(void*, int))fn_1_418110, fn_1_4185C0, 0);
            }
        }
        if (flag > 0) {
            lbl_1_data_45F60(self);
        }
    }
    return self;
}
}
