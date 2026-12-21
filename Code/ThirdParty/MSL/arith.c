#define INT_MAX 0x7FFFFFFF
#define INT_MIN (-INT_MAX - 1)
#define LONG_MAX 0x7FFFFFFFL
#define LONG_MIN (-LONG_MAX - 1L)

typedef struct {
    int quot;
    int rem;
} div_t;

typedef struct {
    long quot;
    long rem;
} ldiv_t;

int abs(int n) {
    if (n < 0)
        return -n;
    return n;
}

div_t div(int x, int y) {
    int q, r, x_sign, y_sign;
    div_t ret;

    x_sign = 1;
    y_sign = 1;

    if (x < 0) {
        x = -x;
        x_sign = -1;
    }
    if (y < 0) {
        y = -y;
        y_sign = -1;
    }

    q = (x / y) * (x_sign * y_sign);
    r = (x * x_sign) - (y_sign * (y * q));

    ret.quot = q;
    ret.rem = r;
    return ret;
}

int __msl_add(int *x, int y) {
    int z = *x;

    if (y < 0) {
        if (z < 0 && y < INT_MIN - z)
            return 0;
    } else {
        if (z > 0 && y > INT_MAX - z)
            return 0;
    }

    *x = z + y;
    return 1;
}

int __msl_ladd(long *x, long y) {
    long z = *x;

    if (y < 0) {
        if (z < 0 && y < LONG_MIN - z)
            return 0;
    } else {
        if (z > 0 && y > LONG_MAX - z)
            return 0;
    }

    *x = z + y;
    return 1;
}

int __msl_lmul(long *x, long y) {
    long z = *x;
    int sign;

    sign = ((z < 0) ^ (y < 0)) ? -1 : 1;

    if (z < 0)
        z = -z;
    if (y < 0)
        y = -y;

    if (z > LONG_MAX / y)
        return 0;

    *x = z * y * sign;
    return 1;
}

ldiv_t ldiv(long x, long y) {
    long q, r, x_sign, y_sign, q_sign;
    ldiv_t ret;

    x_sign = 1;
    y_sign = 1;

    if (x < 0) {
        x = -x;
        x_sign = -1;
    }
    if (y < 0) {
        y = -y;
        y_sign = -1;
    }

    q_sign = x_sign * y_sign;
    q = q_sign * (x / y);
    r = (x * x_sign) - (q * y * y_sign);

    if (r != 0 && q_sign < 0) {
        q -= 1;
        r += y * y_sign;
    }

    ret.quot = q;
    ret.rem = r;
    return ret;
}

long __msl_mod(long x, long y) {
    long q, r, x_sign, y_sign, q_sign;

    x_sign = 1;
    y_sign = 1;

    if (x < 0) {
        x = -x;
        x_sign = -1;
    }
    if (y < 0) {
        y = -y;
        y_sign = -1;
    }

    q_sign = x_sign * y_sign;
    q = x / y;
    r = (x * x_sign) - (q * (q_sign * y) * y_sign);

    if (r != 0 && q_sign < 0) {
        r += y * y_sign;
    }

    return r;
}
