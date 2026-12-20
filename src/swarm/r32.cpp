// Provisional name; retail REL .text 0x3865A0, auto_00_00340C2C_text.s.
// Table identity inferred only from relocation label; no EM2 identity claimed.
extern "C" {
extern char* lbl_1_bss_2D36C[];
char* fn_1_3865A0(unsigned index) { return lbl_1_bss_2D36C[index] + 4; }
}
