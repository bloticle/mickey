// Write { 0x1C, 3 } into out (arg2).

extern "C" {
struct PairU32 {
    unsigned int w0;
    unsigned int w4;
};

void Write1CAnd3(void* /*a*/, void* /*b*/, PairU32* out)
{
    out->w4 = 3;
    out->w0 = 0x1C;
}
}
