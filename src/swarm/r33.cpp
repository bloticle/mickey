// Provisional names; EM1 retail .text 0x38A158..0x38A170.
// Evidence: auto_00_00340C2C_text.s; word copied/cleared at offset 0x70.
struct R33Object { unsigned char unknown[0x70]; unsigned value; };
extern "C" void fn_1_38A158(R33Object* self, const unsigned* value) { self->value = *value; }
extern "C" void fn_1_38A164(R33Object* self) { self->value = 0; }
