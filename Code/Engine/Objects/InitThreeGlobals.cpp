// Forwarding initializer passing three statically allocated global addresses.
// Matches retail 28-byte functions emitting 3 lis/addi pairs followed by a tail branch.

extern "C" {
extern char globalA[];
extern char globalB[];
extern char globalC[];
void Target(void* a, void* b, void* c);

void Init()
{
    Target(globalA, globalB, globalC);
}
}
