// Provisional names; recovered from EM1 retail REL .text 0x370240..0x37025c.
// Second function indexes a relocation-backed table; identity unresolved.
extern "C" {
extern unsigned int lbl_1_bss_2CF64[];
int fn_1_370240() { return 7; }
unsigned int fn_1_370248(void*, unsigned int index) { return lbl_1_bss_2CF64[index]; }
}
