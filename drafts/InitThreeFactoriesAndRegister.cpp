// Populate three global factory slots and register the block.

extern "C" {
struct FactoryBlock {
    void* p0;
    void* p4;
    void* p8;
    void* pC;
    unsigned char r10[4];
};

extern FactoryBlock GlobalBlock;
extern const char GlobalName[];
extern void* GlobalMgr;

void* MakeFn0();
void* MakeFn1();
void* MakeFn2();
void RegisterSlot(void* slot, const char* name, void* mgr);

void InitThreeFactoriesAndRegister()
{
    GlobalBlock.p0 = MakeFn0();
    GlobalBlock.p4 = MakeFn1();
    GlobalBlock.p8 = MakeFn2();
    RegisterSlot(&GlobalBlock.r10, GlobalName, &GlobalMgr);
}
}
