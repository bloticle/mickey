// Return the address of a statically allocated object or table.
// Matches retail DOL functions emitting lis/addi/blr for a single symbol.

extern "C" {
extern char targetObject[];

void* GetGlobalAddress()
{
    return targetObject;
}
}
