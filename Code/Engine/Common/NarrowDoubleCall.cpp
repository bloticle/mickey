// Call a double-returning function and narrow the result to float.

extern "C" {
double CallDouble(double x, double y);

float NarrowDoubleCall(double x, double y)
{
    return static_cast<float>(CallDouble(x, y));
}
}
