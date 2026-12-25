// Copy three floats from src (r4) to dst (r3).

extern "C" {
void Copy3FloatsDstSrc(float* dst, const float* src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
}
