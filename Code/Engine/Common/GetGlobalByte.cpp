// Return a global byte (SDA21).

extern "C" {
extern unsigned char GlobalByte;

unsigned char GetGlobalByte()
{
    return GlobalByte;
}
}
