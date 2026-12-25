// Tail-call Register(&Slot, Name + 0x9, &Mgr).

extern "C" {
extern void* Slot;
extern char Name[];
extern void* Mgr;

void Register(void* slot, const char* name, void* mgr);

void RegisterNamedOffset9()
{
    Register(&Slot, Name + 0x9, &Mgr);
}
}
