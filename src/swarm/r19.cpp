// Provisional names; inferred only from retail REL .text 0x319718..0x319728.
// First getter loads float at +0x4c; second loads unsigned byte at +0x50.
struct R19Object { unsigned char pad[0x4c]; float value; unsigned char flag; };
extern "C" float r19_get_value(R19Object* self) { return self->value; }
extern "C" unsigned char r19_get_flag(R19Object* self) { return self->flag; }
