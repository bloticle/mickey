// Store GlobalBase + GlobalIdx * 0x600 + SLOT_OFF into *out (or 0 if GlobalFlag == 0).

#ifndef SLOT_OFF
#define SLOT_OFF 0x480
#endif

extern "C" {
extern unsigned int GlobalIdx;
extern char GlobalBase[];

void GetSlot600Offset(char** out)
{
    *out = GlobalBase + GlobalIdx * 0x600 + SLOT_OFF;
}
}
