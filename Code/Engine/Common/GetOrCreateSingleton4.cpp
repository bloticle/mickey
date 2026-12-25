// Lazy-allocate a 4-byte singleton via NiAlloc, construct it, and return it.

extern "C" {
extern void* GlobalInst;
void* NiAlloc(unsigned int size, int* tag);
void CtorInst(void* inst);

void* GetOrCreateSingleton4()
{
    if (GlobalInst == 0) {
        int tag = 0;
        void* inst = NiAlloc(4, &tag);
        GlobalInst = inst;
        CtorInst(inst);
    }
    return GlobalInst;
}
}
