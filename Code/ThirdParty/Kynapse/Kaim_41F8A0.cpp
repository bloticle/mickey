extern "C" {
extern void* lbl_1_data_41C38[];
char* strncpy(char*, const char*, unsigned int);
struct Obj41F8A0 {
    void* vtbl;
    char name[0x80];
    unsigned int m_84;
    unsigned char m_88;
    unsigned char pad[0x83];
    void* m_10c;
    unsigned char m_110;
};
Obj41F8A0* fn_1_41F8A0(Obj41F8A0* self, const char* name, unsigned int id, unsigned char b88, unsigned char b110) {
    self->vtbl = lbl_1_data_41C38;
    self->m_84 = id;
    self->m_88 = b88;
    self->m_10c = 0;
    self->m_110 = b110;
    strncpy(self->name, name, 0x80);
    self->name[0x7F] = 0;
    return self;
}
}
