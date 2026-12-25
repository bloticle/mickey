// Null-checked multiple-inheritance `this` pointer adjuster thunk.
// Matches retail 16-byte thunks emitting `cmpwi r3, 0; beq +8; subi r3, r3, OFFSET; b Target`.

extern "C" {
void Target(void* self);

void Thunk(void* self)
{
    if (self != 0)
        self = static_cast<char*>(self) - ADJUST_OFFSET;
    Target(self);
}
}
