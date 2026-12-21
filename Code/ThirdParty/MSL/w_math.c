extern double __ieee754_acos(double x);
extern double __ieee754_asin(double x);
extern double __ieee754_atan2(double y, double x);
extern double __ieee754_cosh(double x);
extern double __ieee754_exp(double x);
extern double __ieee754_fmod(double x, double y);
extern double __ieee754_log(double x);
extern double __ieee754_log10(double x);
extern double __ieee754_pow(double x, double y);
extern double __ieee754_sinh(double x);

double acos(double x)            { return __ieee754_acos(x); }
double asin(double x)            { return __ieee754_asin(x); }
double atan2(double y, double x) { return __ieee754_atan2(y, x); }
double cosh(double x)            { return __ieee754_cosh(x); }
double exp(double x)             { return __ieee754_exp(x); }
double fmod(double x, double y)  { return __ieee754_fmod(x, y); }
double log(double x)             { return __ieee754_log(x); }
double log10(double x)           { return __ieee754_log10(x); }
double pow(double x, double y)   { return __ieee754_pow(x, y); }
double sinh(double x)            { return __ieee754_sinh(x); }
