extern double frexp(double x, int *eptr);
extern double ldexp(double x, int n);

double scalbn(double x, int n) {
    int exp;
    x = frexp(x, &exp);
    exp += n;
    return ldexp(x, exp);
}
