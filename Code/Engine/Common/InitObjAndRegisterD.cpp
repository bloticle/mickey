// Initialize GlobalObj and register (&Slot, Name + 0x0D, &Mgr).

extern "C" {
extern char GlobalObj;
extern char GlobalSlot;
extern char GlobalName[];
extern char GlobalMgr;

void InitObj(void* obj);
void RegisterTarget(void* slot, const char* name, void* mgr);

void InitObjAndRegisterD()
{
    InitObj(&GlobalObj);
    RegisterTarget(&GlobalSlot, GlobalName + 0x0D, &GlobalMgr);
}
}
