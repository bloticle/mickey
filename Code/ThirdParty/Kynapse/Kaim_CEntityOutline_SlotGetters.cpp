extern "C" {
struct OutlineSlot {
    void* vtbl;
    void* m_p4;
};

void fn_1_4182A4(OutlineSlot* self) {
    self->m_p4 = 0;
}

int fn_1_4182B0(void) {
    return 8;
}
}
