// Store GlobalFlag ? (GlobalBase + GlobalIdx * 0x600) : 0 into *out.

extern "C" {
extern unsigned int GlobalFlag;
extern unsigned int GlobalIdx;
extern char GlobalBase[];

void GetSlot600IfFlag(char** out)
{
    if (GlobalFlag != 0) {
        *out = GlobalBase + GlobalIdx * 0x600;
    } else {
        *out = 0;
    }
}
}
