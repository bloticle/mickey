// Register (&Slot, Name + 0x18, &Mgr).

extern "C" {
extern char GlobalSlot;
extern char GlobalName[];
extern char GlobalMgr;
void RegisterTarget(void* slot, const char* name, void* mgr);

void RegisterNamedOffset18()
{
    RegisterTarget(&GlobalSlot, GlobalName + 0x18, &GlobalMgr);
}
}
