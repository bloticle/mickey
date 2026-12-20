// Retail EM1 REL .text 0x324A00..0x324A10; names and byte-field meaning provisional.
// Provenance: auto_00_002D2F9C_text.s and direct retail comparison.
struct R20Object { unsigned char unknown[0x31]; unsigned char value; };
extern "C" unsigned char fn_1_324A00(const R20Object* self) { return self->value; }
extern "C" void fn_1_324A08(R20Object* self, unsigned char value) { self->value = value; }
