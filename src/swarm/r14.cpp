// Retail EM1 REL .text 0x2F6680..0x2F6690, verified from retail instructions.
// Names and layout are provisional; only the float field at +0x1c is known.
struct R14Value { char unknown[0x1c]; float value; };
extern "C" void fn_1_2F6680(R14Value* self, float value) { self->value = value; }
extern "C" float fn_1_2F6688(const R14Value* self) { return self->value; }
