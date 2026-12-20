// Provisional identity: MSB-first packed bit accessor.
// Provenance: retail REL .text 0x458A0C..0x458A2C; symbol fn_1_458A0C.
struct PackedBits { unsigned char* bytes; };
extern "C" int fn_1_458A0C(PackedBits* bits, unsigned index) {
    return (bits->bytes[index >> 3] >> (7 - (index & 7))) & 1;
}
