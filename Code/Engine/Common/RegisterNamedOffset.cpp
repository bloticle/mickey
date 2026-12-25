// Register (&Slot, Name + NAME_OFF, &Mgr).

#ifndef NAME_OFF
#define NAME_OFF 0x10
#endif

extern "C" {
extern char GlobalSlot;
extern char GlobalName[];
extern char GlobalMgr;
void RegisterTarget(void* slot, const char* name, void* mgr);

void RegisterNamedOffset()
{
    RegisterTarget(&GlobalSlot, GlobalName + NAME_OFF, &GlobalMgr);
}
}
