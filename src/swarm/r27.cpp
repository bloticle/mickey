// Provisional accessors inferred solely from retail REL instructions.
extern "C" {
unsigned int fn_1_3582A8(unsigned char* p) { return p[0x30] & 1; }
void fn_1_3582B4(unsigned char* p, unsigned int bits) { p[0x30] |= (unsigned char)bits; }
unsigned char fn_1_3582C8(unsigned char* p) { return p[0x59]; }
}
