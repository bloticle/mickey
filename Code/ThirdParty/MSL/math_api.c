#define FP_NAN       1
#define FP_INFINITE  2
#define FP_ZERO      3
#define FP_NORMAL    4
#define FP_SUBNORMAL 5

#define __HI(x) (*(int *)&x)
#define __LO(x) (*(1 + (int *)&x))

int __signbitd(double x) {
    return __HI(x) & 0x80000000;
}

int __fpclassifyd(double x) {
    switch (__HI(x) & 0x7ff00000) {
        case 0x7ff00000:
            if ((__HI(x) & 0x000fffff) || (__LO(x) & 0xffffffff))
                return FP_NAN;
            else
                return FP_INFINITE;
            break;
        case 0:
            if ((__HI(x) & 0x000fffff) || (__LO(x) & 0xffffffff))
                return FP_SUBNORMAL;
            else
                return FP_ZERO;
            break;
    }
    return FP_NORMAL;
}
