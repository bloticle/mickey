// Multiple-inheritance `this` pointer adjuster thunk.
// Matches retail 8-byte thunks emitting `subi r3, r3, OFFSET; b Target`.

extern "C" {
void Target(void* self);

void Thunk(void* self)
{
    Target(static_cast<char*>(self) - ADJUST_OFFSET);
}
}
