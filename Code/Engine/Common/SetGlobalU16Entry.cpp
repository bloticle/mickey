// Store u16 val into GlobalU16Table[idx] where idx is u8.

extern "C" {
extern unsigned short GlobalU16Table[];

void SetGlobalU16Entry(unsigned char idx, unsigned short val)
{
    GlobalU16Table[idx] = val;
}
}
