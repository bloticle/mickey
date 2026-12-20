// Provisional names; recovered from EM1 retail REL .text 0x2DDE44..0x2DDE64.
// Three interior-field addresses and one unsigned byte field access.
extern "C" {
void* fn_1_2DDE44(char* self) { return self + 0x158; }
void* fn_1_2DDE4C(char* self) { return self + 0xe8; }
void* fn_1_2DDE54(char* self) { return self + 0xe4; }
unsigned char fn_1_2DDE5C(unsigned char* self) { return self[0x154]; }
}
