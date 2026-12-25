// Store the address of GlobalSrc into GlobalDst.

extern "C" {
extern char GlobalSrc;
extern void* GlobalDst;

void SetGlobalToAddr()
{
    GlobalDst = &GlobalSrc;
}
}
