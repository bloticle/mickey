// Provisional names; reconstructed from EM1 retail REL .text 0x2A80D4..0x2A8104.
// Field identities unresolved. Offsets and store order are retail evidence.
struct State05 { void* owner; unsigned count; unsigned cursor; unsigned limit; };
struct Owner05 { unsigned char reserved[20]; unsigned short count; };
extern "C" unsigned r05_get_field28(const unsigned* object) { return object[7]; }
extern "C" void r05_initialize(State05* state, Owner05* owner) {
    state->count = 0;
    state->cursor = 0;
    state->limit = 0;
    state->owner = owner;
    state->count = owner->count;
    state->limit = 0;
    state->cursor = 0;
}
