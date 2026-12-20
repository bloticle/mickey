// Provisional byte-field accessors. Provenance: retail REL .text 0x2E00F4..0x2E0104.
// Original class and field meanings are unknown; offsets verified from EM1 instructions.
struct R12Object { unsigned char unknown[0x48]; unsigned char field48, field49; };
extern "C" unsigned char fn_1_2E00F4(const R12Object* self) { return self->field48; }
extern "C" unsigned char fn_1_2E00FC(const R12Object* self) { return self->field49; }
