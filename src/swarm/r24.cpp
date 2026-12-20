// Retail EM1 REL .text 0x340C2C..0x340C80. Names and signatures provisional.
// Provenance: auto_00_00340C2C_text.s; array initialization helper arguments.
extern "C" {
extern char lbl_1_bss_26FF0[], lbl_1_bss_26DF8[], lbl_1_bss_26DA8[];
void fn_1_714(void*);
void fn_1_9DC(void*);
void fn_8000D5EC(void*, void (*)(void*), unsigned, unsigned);
void fn_1_340C2C() { fn_8000D5EC(lbl_1_bss_26FF0, fn_1_714, 4, 543); }
void fn_1_340C48() { fn_8000D5EC(lbl_1_bss_26DF8, fn_1_714, 4, 8); }
void fn_1_340C64() { fn_8000D5EC(lbl_1_bss_26DA8, fn_1_9DC, 8, 8); }
}
