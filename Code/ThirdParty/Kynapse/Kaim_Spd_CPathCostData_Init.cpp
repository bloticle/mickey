extern "C" {
extern void __register_global_object(void* obj, void* dtor, void* node);
extern void fn_1_420934(void*, const char*, void*);
extern void fn_1_420C68();
extern void fn_1_42097C();
extern void fn_1_45FEAC(void*, const char*, void*, void*);
extern void fn_1_2D3820();
extern char lbl_1_data_41EA8[];
extern char lbl_1_data_41EE8[];
extern unsigned char lbl_1_bss_41B88[];
extern unsigned char lbl_1_bss_41B94[];
extern unsigned char lbl_1_bss_41BB0[];
extern unsigned char lbl_1_bss_41BBC[];

void* fn_1_4217F0(void) { return lbl_1_bss_41B94; }
void fn_1_4217FC(void) {
    fn_1_420934(lbl_1_bss_41B94, lbl_1_data_41EA8, (void*)fn_1_420C68);
    __register_global_object(lbl_1_bss_41B94, (void*)fn_1_42097C, lbl_1_bss_41B88);
}
void fn_1_421854(void) {
    fn_1_45FEAC(lbl_1_bss_41BBC, lbl_1_data_41EE8, 0, 0);
    __register_global_object(lbl_1_bss_41BBC, (void*)fn_1_2D3820, lbl_1_bss_41BB0);
}
}
