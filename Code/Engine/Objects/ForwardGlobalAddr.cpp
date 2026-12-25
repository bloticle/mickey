// Forwarding thunk passing a statically allocated global address as the first argument.
// Matches retail 12-byte functions emitting `lis r3, sym@ha; addi r3, r3, sym@l; b Target`.

extern "C" {
extern char globalSym[];
void Target(void* arg);

void ForwardGlobalAddr()
{
    Target(globalSym);
}
}
