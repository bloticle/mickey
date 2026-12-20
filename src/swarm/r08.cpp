// EM1 retail REL .text 0x2C6AB8..0x2C6AE8. Names and layouts provisional.
// Provenance: retail disassembly; no cross-game identity assumed.
struct Owner08 { unsigned char pad[20]; unsigned short count; };
struct Cursor08 { Owner08* owner; unsigned index; void* node; void* previous; };
extern "C" unsigned fn_1_2C6AB8(const unsigned* object) { return object[7]; }
extern "C" void fn_1_2C6AC0(Cursor08* cursor, Owner08* owner) {
    cursor->index = 0; cursor->node = 0; cursor->previous = 0;
    cursor->owner = owner; cursor->index = owner->count;
    cursor->previous = 0; cursor->node = 0;
}
