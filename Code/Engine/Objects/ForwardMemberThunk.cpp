// Forwarding thunk that dereferences a pointer member from `self` and tail-calls.
// Matches retail 8-byte thunks emitting `lwz r3, OFFSET(r3); b Target`.

extern "C" {
void Target(void* member);

void Thunk(void* self)
{
    Target(*reinterpret_cast<void**>(static_cast<char*>(self) + MEMBER_OFFSET));
}
}
