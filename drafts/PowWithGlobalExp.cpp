// Return (float)pow(x, GlobalExp) where GlobalExp is an SDA21 double.

extern "C" {
extern const double GlobalExp;
double pow(double base, double exp);

float PowWithGlobalExp(float x)
{
    return static_cast<float>(pow(x, GlobalExp));
}
}
