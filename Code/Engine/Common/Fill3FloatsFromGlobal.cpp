// Fill three floats from GlobalFloat.

extern "C" {
extern const float GlobalFloat;

void Fill3FloatsFromGlobal(float* dst)
{
    float v = GlobalFloat;
    dst[0] = v;
    dst[1] = v;
    dst[2] = v;
}
}
