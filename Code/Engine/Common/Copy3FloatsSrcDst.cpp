// Copy three floats from src (r3) to dst (r4).

extern "C" {
void Copy3FloatsSrcDst(const float* src, float* dst)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
}
