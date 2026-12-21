extern "C" {
extern void* lbl_1_data_40D88[];
extern void (*lbl_1_data_45F60)(void*);
struct OutlineSlot { void* vtbl; void* m_p4; void* m_buf; unsigned int m_c; unsigned char m_flag; };
OutlineSlot* fn_1_4180EC(OutlineSlot* self) {
    self->vtbl = lbl_1_data_40D88; self->m_p4 = 0; self->m_buf = 0; self->m_c = 0; self->m_flag = 0; return self;
}
OutlineSlot* fn_1_418110(OutlineSlot* self, int flag) {
    if (self != 0) {
        self->vtbl = lbl_1_data_40D88;
        void* p = self->m_buf;
        if (p != 0) { if (p != 0) { if (p != 0) { lbl_1_data_45F60((char*)p - 0x10); } } }
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
}
