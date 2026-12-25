// Copy two SDA21 globals into *out0 and *out1.

extern "C" {
extern unsigned int Global0;
extern unsigned int Global1;

void GetTwoGlobalsSDA(unsigned int* out0, unsigned int* out1)
{
    *out0 = Global0;
    *out1 = Global1;
}
}
