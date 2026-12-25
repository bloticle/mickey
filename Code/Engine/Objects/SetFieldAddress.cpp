// Assign a vtable pointer or global address to an object's field at OFFSET.
// Matches retail 16-byte functions emitting `lis/addi r4, sym; stw r4, OFF(r3); blr`.

extern "C" {
extern char vtableSym[];

void SetVtableField(char* object)
{
    *reinterpret_cast<void**>(object + FIELD_OFFSET) = vtableSym;
}
}
