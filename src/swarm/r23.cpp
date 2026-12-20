// Provisional names; behavior recovered from retail REL .text 0x338374..0x338398.
// Global identity unresolved; retail relocation slots remain zero before linking.
extern "C" {
extern unsigned char r23_global;
void r23_clear(void*, unsigned char* output) { *output = 0; }
unsigned char* r23_address() { return &r23_global; }
unsigned char r23_value() { return r23_global; }
}
