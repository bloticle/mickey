// Retail EM1 REL .text 0x2C92DC..0x2C92EC; provisional field accessors.
// Provenance: both retail functions load the 32-bit field at offset 0x1C.
struct R09Object { unsigned char unknown[0x1c]; unsigned value; };
extern "C" unsigned fn_1_2C92DC(const R09Object* p) { return p->value; }
extern "C" unsigned fn_1_2C92E4(const R09Object* p) { return p->value; }
