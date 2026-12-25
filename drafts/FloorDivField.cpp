// Floor-divide float field at FLOAT_OFF by denom using GlobalZero threshold.

#ifndef FLOAT_OFF
#define FLOAT_OFF 0x0
#endif

extern "C" {
extern const float GlobalZero;

int FloorDivField(const char* obj, float denom)
{
    float x = *reinterpret_cast<const float*>(obj + FLOAT_OFF);
    return (x >= GlobalZero) ? static_cast<int>(x / denom) : (static_cast<int>(x / denom) - 1);
}
}
