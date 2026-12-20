// Provisional flag setter; EM1 retail .text 0x3BA2CC, asm auto_00_003A9014_text.s.
// Layout and flag meaning remain unidentified; offset and operation are confirmed.
struct R39Object { unsigned char unknown[0xd0]; unsigned char flags; };
extern "C" void fn_1_3BA2CC(R39Object* self) { self->flags |= 0x80; }
