// Return the value of a global 32-bit pointer/word variable.
// Matches retail 12-byte functions emitting `lis r3, sym@ha; lwz r3, sym@l(r3); blr`.

extern "C" {
extern unsigned int globalWord;

unsigned int GetGlobalWord()
{
    return globalWord;
}
}
