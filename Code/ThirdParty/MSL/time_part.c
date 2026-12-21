#define NULL ((void *)0)

typedef long time_t;
typedef unsigned long clock_t;

typedef struct {
    int quot;
    int rem;
} div_t;

typedef struct {
    long quot;
    long rem;
} ldiv_t;

struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};

/* externs */
extern ldiv_t div(long numer, long denom);
extern ldiv_t __msl_ldiv(long numer, long denom);
#define __msl_div(a, b) div((long)(a), (long)(b))
extern long __msl_lmod(long x, long y);
extern int __msl_add(int *x, int y);
extern int __msl_ladd(long *x, long y);
extern int __msl_lmul(long *x, long y);

extern clock_t __get_clock(void);
extern time_t __get_time(void);
extern int __to_gm_time(time_t *time);
extern int __isdst(void);

static const short __msl_month_to_days[2][13] = {
    { 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 },
    { 0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335, 366 }
};

#define seconds_per_minute 60L
#define seconds_per_hour   (60L * seconds_per_minute)
#define seconds_per_day    (24L * seconds_per_hour)
#define seconds_1900_to_1970 (((365L * 70L) + 17L) * 24L * 60L * 60L)

#define is_leap_year_m(year) \
    ((__msl_lmod((year), 4) == 0) && (__msl_lmod((year), 100) != 0 || __msl_lmod((year), 400) == 100))

static __inline int leap_year(int year) {
    return (__msl_lmod(year, 4) == 0) && (__msl_lmod(year, 100) != 0 || __msl_lmod(year, 400) == 100);
}

static int leap_days(int year, int mon) {
    int n;
    ldiv_t q;

    q = __msl_div(year, 4);
    n = q.quot;
    q = __msl_div(year, 100);
    n -= q.quot;

    if (year < 100) {
        q = __msl_ldiv(year + 899, 1000);
        n += q.quot;
    } else {
        q = __msl_ldiv(year - 100, 1000);
        n = n + q.quot + 1;
    }

    if (leap_year(year)) {
        if (year < 0) {
            if (mon > 1)
                n += 1;
        } else {
            if (mon <= 1)
                n -= 1;
        }
    }

    return n;
}

static __inline int adjust(int *x, int y, int *z) {
    ldiv_t q = __msl_ldiv(*x, y);
    *x = q.rem;
    return __msl_add(z, q.quot);
}

void time2tm(time_t inTime, struct tm *tm) {
    unsigned long years, months, days, seconds;
    int is_leap_year;
    unsigned long time = (unsigned long)inTime + (unsigned long)seconds_1900_to_1970;

    if (!tm)
        return;

    days = time / seconds_per_day;
    seconds = time % seconds_per_day;

    tm->tm_wday = (days + 1) % 7;

    years = 0;
    for (;;) {
        unsigned long days_this_year = is_leap_year_m((int)years) ? 366 : 365;
        if (days < days_this_year)
            break;
        days -= days_this_year;
        years += 1;
    }

    tm->tm_year = (int)years;
    tm->tm_yday = (int)days;

    months = 0;
    is_leap_year = is_leap_year_m((int)years);
    for (;;) {
        unsigned long days_thru_this_month = __msl_month_to_days[is_leap_year][months + 1];
        if (days < days_thru_this_month) {
            days -= __msl_month_to_days[is_leap_year][months];
            break;
        }
        months += 1;
    }

    tm->tm_mon = (int)months;
    tm->tm_mday = (int)days + 1;

    tm->tm_hour = seconds / seconds_per_hour;
    seconds %= seconds_per_hour;
    tm->tm_min = seconds / seconds_per_minute;
    tm->tm_sec = seconds % seconds_per_minute;
}

int __tm2time(struct tm *tm, time_t *time) {
    long days;
    unsigned long seconds, day_secs;

    if (!tm || !time)
        return 0;

    tm->tm_mday--;

    if (!adjust(&tm->tm_sec, 60, &tm->tm_min)) goto fail;
    if (!adjust(&tm->tm_min, 60, &tm->tm_hour)) goto fail;
    if (!adjust(&tm->tm_hour, 24, &tm->tm_mday)) goto fail;
    if (!adjust(&tm->tm_mon, 12, &tm->tm_year)) goto fail;

    days = tm->tm_year;
    if (!__msl_lmul(&days, 365)) goto fail;
    if (!__msl_ladd(&days, leap_days(tm->tm_year, tm->tm_mon))) goto fail;
    if (!__msl_ladd(&days, __msl_month_to_days[0][tm->tm_mon])) goto fail;
    if (!__msl_ladd(&days, tm->tm_mday)) goto fail;

    if (days < 0 || days > (unsigned long)(0xFFFFFFFFUL / seconds_per_day))
        goto fail;

    day_secs = (unsigned long)days * seconds_per_day;
    seconds = tm->tm_hour * seconds_per_hour + tm->tm_min * seconds_per_minute + tm->tm_sec;
    if (seconds > 0xFFFFFFFFUL - day_secs)
        goto fail;

    seconds += day_secs;
    *time = (time_t)(seconds - (unsigned long)seconds_1900_to_1970);
    time2tm((time_t)(seconds - (unsigned long)seconds_1900_to_1970), tm);
    return 1;

fail:
    return 0;
}

static __inline void clear_tm(struct tm *tm) {
    tm->tm_sec = 0;
    tm->tm_min = 0;
    tm->tm_hour = 0;
    tm->tm_mday = 1;
    tm->tm_mon = 0;
    tm->tm_year = 0;
    tm->tm_wday = 1;
    tm->tm_yday = 0;
    tm->tm_isdst = -1;
}

clock_t clock(void) {
    return __get_clock();
}


volatile const double lbl_806FDBE8 = 4503601774854144.0;

double difftime(time_t time1, time_t time0) {
    union { struct { unsigned long hi, lo; } u; double d; } c1, c2;
    if (time1 >= time0) {
        double base = lbl_806FDBE8;
        c2.u.lo = (time1 - time0) ^ 0x80000000UL;
        c2.u.hi = 0x43300000UL;
        return c2.d - base;
    } else {
        double base = lbl_806FDBE8;
        c1.u.lo = (time0 - time1) ^ 0x80000000UL;
        c1.u.hi = 0x43300000UL;
        return -(c1.d - base);
    }
}

time_t mktime(struct tm *timeptr) {
    struct tm tm = *timeptr;
    time_t time;

    if (!__tm2time(&tm, &time))
        return (time_t)-1;

    *timeptr = tm;
    return time;
}

time_t time(time_t *timer) {
    time_t the_time = __get_time();
    if (timer)
        *timer = the_time;
    return the_time;
}

struct tm lbl_806FFE98;
struct tm lbl_806FFEBC;

struct tm *gmtime(const time_t *timer) {
    time_t time;

    if (!timer) {
        clear_tm(&lbl_806FFE98);
        return &lbl_806FFE98;
    }

    time = *timer;
    if (!__to_gm_time(&time))
        return NULL;

    time2tm(time, &lbl_806FFE98);
    lbl_806FFE98.tm_isdst = 0;
    return &lbl_806FFE98;
}

struct tm *localtime(const time_t *timer) {
    if (!timer) {
        clear_tm(&lbl_806FFEBC);
        lbl_806FFEBC.tm_isdst = __isdst();
        return &lbl_806FFEBC;
    }

    time2tm(*timer, &lbl_806FFEBC);
    return &lbl_806FFEBC;
}

