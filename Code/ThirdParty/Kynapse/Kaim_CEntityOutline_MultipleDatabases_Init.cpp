extern "C" {
void fn_1_45FEF0(void*, const char*, void* (*)(), void*);
void __register_global_object(void*, void*, void*);
void* fn_1_417500(void*, int);
void* fn_1_418DEC(void);
extern char lbl_1_data_40E58[];
extern unsigned char lbl_1_bss_3610C[];
extern unsigned char lbl_1_bss_36130[];
extern unsigned char lbl_1_bss_3613C[];

void* fn_1_4191D4(void) {
    return lbl_1_bss_3613C;
}

void fn_1_4191E0(void) {
    fn_1_45FEF0(lbl_1_bss_3613C, lbl_1_data_40E58, fn_1_418DEC, lbl_1_bss_3610C);
    __register_global_object(lbl_1_bss_3613C, (void*)fn_1_417500, lbl_1_bss_36130);
}
}
