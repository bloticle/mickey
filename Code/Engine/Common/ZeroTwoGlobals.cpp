// Zero two global 32-bit words.

extern "C" {
extern unsigned int Global0;
extern unsigned int Global1;

void ZeroTwoGlobals()
{
    Global0 = 0;
    Global1 = 0;
}
}
