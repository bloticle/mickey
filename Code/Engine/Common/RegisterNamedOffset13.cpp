// Register (&Slot, Name + 0x13, &Mgr).

extern "C" {
extern char GlobalSlot;
extern char GlobalName[];
extern char GlobalMgr;
void RegisterTarget(void* slot, const char* name, void* mgr);

void RegisterNamedOffset13()
{
    RegisterTarget(&GlobalSlot, GlobalName + 0x13, &GlobalMgr);
}
}
