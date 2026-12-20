// Provenance: EM1 retail REL .text 0x2D0FE0..0x2D0FF8.
// Provisional names and layout: each function reads the word at offset 0x1c.
struct R10Object { unsigned char unknown[0x1c]; unsigned value; };
extern "C" unsigned fn_1_2D0FE0(const R10Object* self) { return self->value; }
extern "C" unsigned fn_1_2D0FE8(const R10Object* self) { return self->value; }
extern "C" unsigned fn_1_2D0FF0(const R10Object* self) { return self->value; }
