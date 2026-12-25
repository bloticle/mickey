// Fill two floats from GlobalFloat.

extern "C" {
extern const float GlobalFloat;

void Fill2FloatsFromGlobal(float* dst)
{
    float v = GlobalFloat;
    dst[0] = v;
    dst[1] = v;
}
}
