// Initialize a global slot with InitFn and register its destructor.

extern "C" {
extern char GlobalSlot;
extern char GlobalData;
extern char GlobalReg;

void CallbackFn();
void InitFn(void* slot, void* data, void (*cb)());
void DtorFn(void* slot);
void __register_global_object(void* obj, void (*dtor)(void*), void* reg);

void RegisterGlobalWithDtor()
{
    InitFn(&GlobalSlot, &GlobalData, CallbackFn);
    __register_global_object(&GlobalSlot, DtorFn, &GlobalReg);
}
}
