// Forwarding thunk supplying a constant third argument (r5).
// Matches retail 8-byte thunks emitting `li r5, VAL; b Target`.

extern "C" {
void Target(void* a, void* b, int value);

void ForwardWithConstArg2(void* a, void* b)
{
    Target(a, b, CONST_VALUE);
}
}
