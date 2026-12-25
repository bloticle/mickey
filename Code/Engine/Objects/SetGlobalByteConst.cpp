// Store a constant byte into a global unsigned char variable.
// Matches retail 16-byte functions emitting `lis r3, s@ha; li r0, V; stb r0, s@l(r3); blr`.

extern "C" {
extern unsigned char globalByte;

void SetGlobalByteConst()
{
    globalByte = CONST_VALUE;
}
}
