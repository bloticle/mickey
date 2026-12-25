// Store MakeFn() into GlobalFn and register (&Slot, Name + 0x1C, &Mgr).

extern "C" {
extern void* GlobalFn;
extern char GlobalSlot;
extern char GlobalName[];
extern char GlobalMgr;

void* MakeFn();
void RegisterTarget(void* slot, const char* name, void* mgr);

void InitFactoryAndRegister1C()
{
    GlobalFn = MakeFn();
    RegisterTarget(&GlobalSlot, GlobalName + 0x1C, &GlobalMgr);
}
}
