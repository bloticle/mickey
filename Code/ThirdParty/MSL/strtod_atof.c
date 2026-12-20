extern double __strtold(
    int max_width,
    int (*ReadProc)(void *, int, int),
    void *ReadProcArg,
    int *chars_scanned,
    int *overflow
);

extern int __StringRead(void *isc, int ch, int Action);
extern int errno;

typedef struct {
    const char *NextChar;
    int NullCharDetected;
} __InStrCtrl;

#define INT_MAX 0x7FFFFFFF
#define ERANGE 34

double strtod(const char *str, char **end) {
    double value;
    int count, overflow;
    __InStrCtrl isc;

    isc.NextChar = str;
    isc.NullCharDetected = 0;

    value = __strtold(INT_MAX, __StringRead, &isc, &count, &overflow);

    if (end)
        *end = (char *)str + count;

    if (overflow)
        errno = ERANGE;

    return value;
}

double atof(const char *str) {
    double value;
    int overflow, count;
    __InStrCtrl isc;

    isc.NextChar = str;
    isc.NullCharDetected = 0;

    value = __strtold(INT_MAX, __StringRead, &isc, &count, &overflow);

    if (overflow)
        errno = ERANGE;

    return value;
}
