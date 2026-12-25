// Return the address of a fixed-offset member within a global object.
// Matches retail 16-byte functions emitting `lis r3, s@ha; addi r3, r3, s@l; addi r3, r3, OFF; blr`.

extern "C" {
extern char globalObj[];

void* GetGlobalSubobject()
{
    return globalObj + SUB_OFFSET;
}
}
