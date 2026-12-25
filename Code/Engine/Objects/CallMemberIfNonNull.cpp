// Null-checked forwarding call on a pointer member: `if (self->ptr) Target(self->ptr);`.
// Matches retail 20-byte DOL functions emitting `lwz r3, A(r3); cmpwi r3, 0; beqlr; b Target`.

extern "C" {
void Target(void* ptr);

void CallMemberIfNonNull(char* self)
{
    void* ptr = *reinterpret_cast<void**>(self + MEMBER_OFFSET);
    if (ptr != 0)
        Target(ptr);
}
}
