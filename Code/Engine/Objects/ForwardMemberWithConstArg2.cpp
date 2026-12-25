// Forward member pointer and constant third argument to a tail-called function.
// Matches retail 12-byte thunks emitting `lwz r3, OFF(r3); li r5, VAL; b Target`.

extern "C" {
void Target(void* member, void* arg1, int value);

void ForwardMemberWithConstArg2(char* self, void* arg1)
{
    Target(*reinterpret_cast<void**>(self + MEMBER_OFFSET), arg1, CONST_VALUE);
}
}
