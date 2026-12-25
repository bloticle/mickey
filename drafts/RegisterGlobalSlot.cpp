// Register a global RTTI/slot object and schedule its destructor.

extern "C" {
struct RegBlock {
    unsigned char pad00[0x08];
    unsigned char reg08[0x0C];
    unsigned int w14;
};

extern RegBlock GlobalBlock;
extern const char GlobalName[];
extern unsigned int GlobalVal;

void RegisterSlot(void* block, const char* name, void* base);
void DtorObj(void* obj);
void __register_global_object(void* obj, void (*dtor)(void*), void* reg);

void RegisterGlobalSlot()
{
    RegisterSlot(&GlobalBlock, GlobalName, 0);
    GlobalBlock.w14 = GlobalVal;
    __register_global_object(&GlobalBlock.w14, DtorObj, &GlobalBlock.reg08);
}
}
