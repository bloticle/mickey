extern "C" {
extern void* lbl_1_data_40D28[];
extern const float lbl_1_rodata_29234;
extern const float lbl_1_rodata_29238;

struct CEntityOutline {
    void* vtbl;
    void* m_p4;
    void* m_p8;
    unsigned int m_c;
    unsigned int m_10;
    unsigned int m_14;
    float m_18;
    float m_1c;
    float m_20;
    float m_24;
    float m_28;
    float m_2c;
};

CEntityOutline* fn_1_4184B4(CEntityOutline* self) {
    self->vtbl = lbl_1_data_40D28;
    self->m_p4 = 0;
    self->m_p8 = 0;
    self->m_c = 0;
    self->m_10 = 5;
    self->m_14 = 5;
    float f0 = lbl_1_rodata_29234;
    self->m_1c = f0;
    self->m_20 = f0;
    self->m_28 = f0;
    self->m_2c = f0;
    float f1 = lbl_1_rodata_29238;
    self->m_18 = f1;
    self->m_24 = f1;
    return self;
}
}
