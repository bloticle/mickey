// Return the value of a global unsigned byte variable.
// Matches retail 12-byte functions emitting `lis r3, sym@ha; lbz r3, sym@l(r3); blr`.

extern "C" {
extern unsigned char globalByte;

unsigned char GetGlobalByte()
{
    return globalByte;
}
}
