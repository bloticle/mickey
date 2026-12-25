// Copy three floats from a global vector into out[0..2].

extern "C" {
extern const float GlobalVec3[3];

void CopyGlobalVec3(void* /*a*/, void* /*b*/, float* out)
{
    const float* src = GlobalVec3;
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
}
}
