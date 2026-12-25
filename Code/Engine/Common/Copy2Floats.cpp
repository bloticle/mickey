// Copy two floats from src to dst.

extern "C" void Copy2Floats(float* dst, const float* src)
{
    dst[0] = src[0];
    dst[1] = src[1];
}
