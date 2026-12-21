extern "C" {
extern void (*lbl_1_data_45F60)(void*);
extern void __register_global_object(void* obj, void* dtor, void* node);
extern const char* fn_1_45B780(void*);
extern void fn_1_465D38(void*, const char*, void*, int, int, int);
extern void fn_1_41E1D8();
extern void fn_1_420A2C(void*, const char*, void*, int, int, int);
extern char lbl_1_data_41D2C[];
extern void* lbl_1_data_41D40[];
extern unsigned char lbl_1_bss_41928[];
extern unsigned char lbl_1_bss_41934[];
void* fn_1_420884(void* self, int flag);
void* fn_1_4208E8(void* self, int flag);
void* fn_1_42097C(void* self, int flag);
void* fn_1_4209E0(void* self, int flag);

struct Obj420754 {
    unsigned char pad[0x100];
    void* m_100;
};
Obj420754* fn_1_420754(Obj420754* self, int flag) {
    if (self != 0) {
        self->m_100 = 0;
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
int fn_1_4207A8(void* self, void* arg) {
    if (arg != 0 && fn_1_45B780(arg) != 0 && fn_1_45B780(arg)[0] == '_') {
        return 1;
    }
    return 0;
}
void* fn_1_420808(void) { return lbl_1_bss_41934; }
void fn_1_420814(void) {}
void fn_1_420818(void) {}
void fn_1_42081C(void) {}
void fn_1_420820(void) {
    fn_1_465D38(lbl_1_bss_41934, lbl_1_data_41D2C, (void*)fn_1_41E1D8, 0, 0, 0);
    __register_global_object(lbl_1_bss_41934, (void*)fn_1_420884, lbl_1_bss_41928);
}
void* fn_1_420884(void* self, int flag) {
    if (self != 0) {
        fn_1_4208E8(self, 0);
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
void* fn_1_4208E8(void* self, int flag) {
    if (self != 0 && flag > 0) lbl_1_data_45F60(self);
    return self;
}
struct Obj420934 {
    unsigned char pad[0xC];
    void* m_c;
};
Obj420934* fn_1_420934(Obj420934* self, const char* name, void* factory) {
    fn_1_420A2C(self, name, factory, 0, 0, 0);
    self->m_c = lbl_1_data_41D40;
    return self;
}
void* fn_1_42097C(void* self, int flag) {
    if (self != 0) {
        fn_1_4209E0(self, 0);
        if (flag > 0) lbl_1_data_45F60(self);
    }
    return self;
}
void* fn_1_4209E0(void* self, int flag) {
    if (self != 0 && flag > 0) lbl_1_data_45F60(self);
    return self;
}
}
