// Retail SEME4Q REL .text 0x4604D8..0x4604E8.
// Provisional names/types; evidence: two word accessors at object offset 12.
struct R60Object { unsigned int unknown[3]; unsigned int value; };
extern "C" unsigned int fn_1_4604D8(const R60Object* self) { return self->value; }
extern "C" unsigned int fn_1_4604E0(const R60Object* self) { return self->value; }
