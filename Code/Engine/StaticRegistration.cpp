// Start-up functions that register descriptors or cache handles in globals.
// The registered types are not named yet; every address is bound per unit.
#ifdef REGISTER_DESCRIPTOR
extern "C" {
extern char Guard[];
extern char Descriptor[];
extern const char Name[];
extern char Base[];
void InitializeGuard(void* guard);
void RegisterDescriptor(void* descriptor, const char* name, void* base);

void InitializeDescriptor()
{
    InitializeGuard(Guard);
    RegisterDescriptor(Descriptor, Name, Base);
}
}
#endif

#ifdef CACHE_PAIR
extern "C" {
extern void* First;
extern void* Second;
void* GetFirst();
void* GetSecond();

void CachePair()
{
    First = GetFirst();
    Second = GetSecond();
}
}
#endif
