// Forwarding helper passing two static symbols and a constant flag after `self`.
// Matches retail 24-byte Gamebryo/engine registration stubs.

extern "C" {
extern char symA[];
extern char symB[];
void Target(void* self, void* a, void* b, int flag);

void ForwardTwoSymsWithFlag(void* self)
{
    Target(self, symA, symB, CONST_FLAG);
}
}
