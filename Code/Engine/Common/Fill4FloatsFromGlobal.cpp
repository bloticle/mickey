// Fill four floats at dst[0..3] from GlobalFloat.

extern "C" {
extern const float GlobalFloat;

void Fill4FloatsFromGlobal(float* dst)
{
    float v = GlobalFloat;
    dst[0] = v;
    dst[1] = v;
    dst[2] = v;
    dst[3] = v;
}
}
