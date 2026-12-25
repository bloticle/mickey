// Pointer-adjusting thunk for the second argument (r4).
// Matches retail 8-byte thunks emitting `addi/subi r4, r4, OFFSET; b Target`.

extern "C" {
void Target(void* first, void* second);

void Thunk(void* first, void* second)
{
    Target(first, static_cast<char*>(second) + ADJUST_OFFSET);
}
}
