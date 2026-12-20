// Provisional identities from EM1 REL .text 0x368B58 and 0x368B60.
// Retail assembly shows a constant count followed by an indexed BSS pointer lookup.
extern "C" {
extern void* lbl_1_bss_2CCE0[];
int fn_1_368B58(void*) { return 8; }
void* fn_1_368B60(void*, unsigned index) { return lbl_1_bss_2CCE0[index]; }
}
