// Forwarding thunk supplying a constant second argument (r4).
// Matches retail 8-byte thunks emitting `li r4, VAL; b Target`.

extern "C" {
void Target(void* self, int value);

void ForwardWithConstArg1(void* self)
{
    Target(self, CONST_VALUE);
}
}
