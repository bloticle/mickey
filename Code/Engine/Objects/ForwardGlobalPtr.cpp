// Forwarding thunk loading a global 32-bit pointer as the first argument.
// Matches retail 12-byte functions emitting `lis r3, sym@ha; lwz r3, sym@l(r3); b Target`.

extern "C" {
extern void* globalPtr;
void Target(void* arg);

void ForwardGlobalPtr()
{
    Target(globalPtr);
}
}
