// Provisional identities from retail REL .text 0x3A0C9C..0x3A0CC0.
// Evidence: three empty bodies, a byte-global accessor, and an address accessor.
extern "C" {
extern unsigned char lbl_1_bss_2D360;
extern unsigned char lbl_1_bss_2D358[];
void fn_1_3A0C9C() {}
void fn_1_3A0CA0() {}
void fn_1_3A0CA4() {}
unsigned char fn_1_3A0CA8() { return lbl_1_bss_2D360; }
void* fn_1_3A0CB4() { return lbl_1_bss_2D358; }
}
