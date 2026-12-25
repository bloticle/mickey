// Forwarding helper passing a global byte flag as the first argument.
// Matches retail 16-byte REL functions emitting `lis/lbz r3, flag; mr r4, r3; b Target`.

extern "C" {
extern unsigned char flagGlobal;
void Target(unsigned char flag, void* arg);

void Forward(void* arg)
{
    Target(flagGlobal, arg);
}
}
