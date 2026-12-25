// Store the result of MakeFn() into GlobalSlot and register Slot with Mgr.

extern "C" {
extern void* GlobalSlot;
extern char NameTable[];
extern void* Slot;
extern void* Mgr;

void* MakeFn();
void Register(void* slot, void* name, void* mgr);

void InitNiStreamFn()
{
    GlobalSlot = MakeFn();
    Register(&Slot, NameTable + 0xC, &Mgr);
}
}
