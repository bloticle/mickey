// Dispatch to Fallback for indices below LIMIT, otherwise index into Table offset by LIMIT.

extern "C" {
void* Fallback(void* self, unsigned int index);
extern void* Table[];

void* GlobalOrFallback(void* self, unsigned int index)
{
    if (index < LIMIT)
        return Fallback(self, index);
    return Table[index - LIMIT];
}
}
