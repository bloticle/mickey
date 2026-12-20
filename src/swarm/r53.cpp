// Provisional byte-swap helpers, inferred solely from retail EM1 instructions.
// Provenance: auto_00_0042A1BC_text.s, REL .text 0x42A6A8..0x42A6DC.
extern "C" void fn_1_42A6A8(unsigned short* value) {
    *value = (*value >> 8) | (*value << 8);
}
extern "C" void fn_1_42A6BC(unsigned int* value) {
    unsigned int x = *value;
    *value = ((x << 8) & 0x00ff0000) | (x << 24) |
             ((x >> 8) & 0x0000ff00) | (x >> 24);
}
