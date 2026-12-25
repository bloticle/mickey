// Null-checked vtable pointer assignment.
// Matches retail 24-byte functions emitting `cmpwi r3, 0; beqlr; lis/addi r4; stw r4, 0(r3); blr`.

extern "C" {
extern char vtableSym[];

void ResetVtable(void** object)
{
    if (object != 0)
        *object = vtableSym;
}
}
