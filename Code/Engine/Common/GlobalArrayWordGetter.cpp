// Return an element from a global pointer array indexed by the second argument.

extern "C" {
extern void* Table[];

void* GlobalArrayWordGetter(void* unused, unsigned int index)
{
    (void)unused;
    return Table[index];
}
}
