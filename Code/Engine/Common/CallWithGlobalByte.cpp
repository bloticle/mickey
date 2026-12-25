// Pass global byte value to target.

extern "C" {
extern unsigned char GlobalByte;
void ForwardTarget(unsigned char val);

void CallWithGlobalByte()
{
    ForwardTarget(GlobalByte);
}
}
