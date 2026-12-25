// Forwarding thunk dereferencing the second argument and supplying two integer constants.
// Matches retail 16-byte functions emitting `lwz r4, OFF(r4); li r5, C1; li r6, C2; b Target`.

extern "C" {
void Target(void* self, void* inner, int c1, int c2);

void ForwardDerefArg1Consts(void* self, char* arg1)
{
    Target(self, *reinterpret_cast<void**>(arg1 + DEREF_OFFSET), CONST_1, CONST_2);
}
}
