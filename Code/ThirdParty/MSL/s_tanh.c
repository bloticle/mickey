#define __HI(x) (*(int *)&x)

extern double expm1(double x);

static const double one = 1.0, two = 2.0, tiny = 1.0e-300;

double tanh(double x) {
    double t, z;
    int jx, ix;

    /* High word of |x|. */
    jx = __HI(x);
    ix = jx & 0x7fffffff;

    /* x is INF or NaN */
    if (ix >= 0x7ff00000) {
        if (jx >= 0) return one / x + one; /* tanh(+-inf)=+-1 */
        else         return one / x - one; /* tanh(NaN) = NaN */
    }

    /* |x| < 22 */
    if (ix < 0x40360000) {
        if (ix < 0x3c800000) /* |x| < 2**-55 */
            return x * (one + x); /* tanh(small) = small */
        if (ix >= 0x3ff00000) { /* |x| >= 1 */
            t = expm1(two * __fabs(x));
            z = one - two / (t + two);
        } else {
            t = expm1(-two * __fabs(x));
            z = -t / (t + two);
        }
    /* |x| > 22, return +-1 */
    } else {
        z = one; /* raise inexact flag */
    }
    return (jx >= 0) ? z : -z;
}
