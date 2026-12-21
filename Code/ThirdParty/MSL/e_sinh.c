#define __HI(x) (*(int *)&x)
#define __LO(x) (*(1 + (int *)&x))

extern double __ieee754_exp(double x);
extern double expm1(double x);

static const double one = 1.0, shuge = 1.0e307;

double __ieee754_sinh(double x) {
    double t, w, h;
    int ix, jx;
    unsigned int lx;

    /* High word of |x|. */
    jx = __HI(x);
    ix = jx & 0x7fffffff;

    /* x is INF or NaN */
    if (ix >= 0x7ff00000) return x + x;

    h = 0.5;
    if (jx < 0) h = -h;
    /* |x| in [0,22], return sign(x)*0.5*(E+E/(E+1))) */
    if (ix < 0x40360000) {
        if (ix < 0x3e300000) /* |x| < 2**-28 */
            if (shuge + x > one) return x; /* sinh(tiny) = tiny with inexact */
        t = expm1(__fabs(x));
        if (ix < 0x3ff00000) return h * (2.0 * t - t * t / (t + one));
        return h * (t + t / (t + one));
    }

    /* |x| in [22, log(maxdouble)] return 0.5*exp(|x|) */
    if (ix < 0x40862E42) return h * __ieee754_exp(__fabs(x));

    /* |x| in [log(maxdouble), overflowthresold] */
    lx = *((((*(unsigned int *)&one) >> 29)) + (unsigned int *)&x);
    if (ix < 0x408633CE ||
        ((ix == 0x408633ce) && (lx <= (unsigned int)0x8fb9f87d))) {
        w = __ieee754_exp(0.5 * __fabs(x));
        t = h * w;
        return t * w;
    }

    /* |x| > overflowthresold, sinh(x) overflow */
    return x * shuge;
}
