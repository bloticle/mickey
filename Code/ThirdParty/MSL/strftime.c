#pragma fp_contract on

typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} va_list[1];

#define va_start(ap, fmt) __builtin_va_info(&ap)
#define va_end(ap) ((void)0)

#define NULL ((void *)0)
typedef unsigned long size_t;
typedef long time_t;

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

struct __loc_time_cmpt {
    char pad[8];
    char *am_pm;
    char *DateTime_Format;
    char *Twelve_hr_format;
    char *Date_Format;
    char *Time_Format;
    char *Day_Names;
    char *MonthNames;
    char *TimeZone;
};

struct __locale {
    char pad[0x44];
    struct __loc_time_cmpt *time_cmpt_ptr;
};

extern struct __locale _current_locale;
extern int vsprintf(char *s, const char *format, va_list arg);
extern char *strchr(const char *str, int chr);
extern char *strcpy(char *dst, const char *src);
extern char *strncpy(char *dst, const char *src, size_t n);
extern size_t strlen(const char *str);
extern void *memcpy(void *dst, const void *src, size_t n);
extern long __msl_lmod(long x, long y);
extern time_t __get_time(void);
extern int __to_gm_time(time_t *time);
extern void __time2tm(time_t time, struct tm *tm);
extern int __tm2time(struct tm *tm, time_t *time);

static const struct tm default_tm = { 0, 0, 0, 1, 0, 0, 1, 0, -1 };

static char __strftime_buf[32];
extern struct tm lbl_806FFE98;
extern struct tm lbl_806FFEBC;
#define __gmt_tm lbl_806FFE98
#define __loc_tm lbl_806FFEBC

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

static __inline double msl_difftime(time_t time1, time_t time0) {
    return (time1 >= time0) ? (double)(time1 - time0) : -(double)(time0 - time1);
}

static __inline time_t msl_mktime(struct tm *timeptr) {
    struct tm tm = *timeptr;
    time_t time;
    if (!__tm2time(&tm, &time))
        return (time_t)-1;
    *timeptr = tm;
    return time;
}

static __inline time_t msl_mktime_ro(struct tm timeptr) {
    time_t time;
    if (!__tm2time(&timeptr, &time))
        return (time_t)-1;
    return time;
}

static __inline struct tm *msl_gmtime(const time_t *timer) {
    time_t time;
    if (!timer) {
        clear_tm(&__gmt_tm);
        return &__gmt_tm;
    }
    time = *timer;
    if (!__to_gm_time(&time))
        return NULL;
    __time2tm(time, &__gmt_tm);
    __gmt_tm.tm_isdst = 0;
    return &__gmt_tm;
}

static __inline struct tm *msl_localtime(const time_t *timer) {
    __time2tm(*timer, &__loc_tm);
    return &__loc_tm;
}

static int emit(char *str, size_t size, size_t *max_size, const char *format_str, ...) {
    va_list args;
    va_start(args, format_str);

    if (size > *max_size)
        return 0;

    *max_size -= size;
    return vsprintf(str, format_str, args);
}

static __inline int week_num(const struct tm *tm, int starting_day) {
    int days = tm->tm_yday;
    days -= __msl_lmod(tm->tm_wday - starting_day, 7);
    if (days < 0)
        return 0;
    return (days / 7) + 1;
}

static time_t ISO8601NewYear(int year) {
    struct tm ts;
    short StartMday[7] = { 2, 3, 4, 29, 30, 31, 1 };

    ts.tm_sec = 0;
    ts.tm_min = 0;
    ts.tm_hour = 0;
    ts.tm_mon = 0;
    ts.tm_isdst = -1;
    ts.tm_mday = 0;
    ts.tm_wday = 7;
    ts.tm_year = year;

    while (ts.tm_wday != 0 && ts.tm_mday <= 7) {
        ts.tm_mday++;
        msl_mktime(&ts);
    }

    ts.tm_mday = StartMday[ts.tm_mday - 1];
    if (ts.tm_mday >= 29) {
        ts.tm_mon = 11;
        ts.tm_year--;
    }

    return msl_mktime(&ts);
}

static int ISO8601Week(const struct tm *tmptr, int *ISO8601Year) {
    struct Entry {
        int year;
        time_t newyear;
    } Year0, Year1, Year2, *ThisYear;
    struct tm tm = *tmptr;
    time_t ofs;
    int i;

    Year0.year = tmptr->tm_year - 1;
    Year0.newyear = ISO8601NewYear(Year0.year);
    Year1.year = tmptr->tm_year;
    Year1.newyear = ISO8601NewYear(Year1.year);
    Year2.year = tmptr->tm_year + 1;
    Year2.newyear = ISO8601NewYear(Year2.year);

    ofs = msl_mktime(&tm);
    if (Year0.newyear <= ofs && ofs < Year1.newyear)
        ThisYear = &Year0;
    else if (Year1.newyear <= ofs && ofs < Year2.newyear)
        ThisYear = &Year1;
    else
        ThisYear = &Year2;

    *ISO8601Year = ThisYear->year;
    i = (int)(msl_difftime(ofs, ThisYear->newyear) / 86400.0 / 7.0) + 1;
    return i;
}

static __inline void msl_extract_field(const char *src, int index) {
    int i = 0;
    const char *p = src;
    char *q;
    while (i <= index) {
        q = strchr(p, '|');
        if (i == index) {
            if (q == NULL) {
                strcpy(__strftime_buf, p);
            } else {
                strncpy(__strftime_buf, p, (size_t)(q - p));
                __strftime_buf[q - p] = '\0';
            }
            break;
        }
        p = q + 1;
        i++;
    }
}

size_t strftime(char *str, size_t max_size, const char *format_str, const struct tm *timeptr) {
    struct tm tm;
    struct tm default_tm_local = default_tm;
    size_t num_chars, chars_written, space_remaining;
    const char *format_ptr;
    const char *curr_format;
    int n, ISO8601Year, ISO8601WeekNo;
    char *name;
    char temp_string[32];
    struct tm *loc_ptr = &lbl_806FFEBC;

    if ((space_remaining = --max_size) <= 0)
        return 0;

    tm = default_tm_local;
    if (timeptr) {
        tm = *timeptr;
        if (msl_mktime(&tm) == (time_t)-1)
            tm = default_tm_local;
    }

    format_ptr = format_str;
    chars_written = 0;

    while (*format_ptr) {
        if (!(curr_format = strchr(format_ptr, '%'))) {
            if ((num_chars = strlen(format_ptr)) != 0) {
                if (num_chars <= space_remaining) {
                    memcpy(str, format_ptr, num_chars);
                    chars_written += num_chars;
                    str += num_chars;
                    space_remaining -= num_chars;
                } else
                    return 0;
            }
            break;
        }

        if ((num_chars = (size_t)(curr_format - format_ptr)) != 0) {
            if (num_chars <= space_remaining) {
                memcpy(str, format_ptr, num_chars);
                chars_written += num_chars;
                str += num_chars;
                space_remaining -= num_chars;
            } else
                return 0;
        }

        format_ptr = curr_format;
        if (*(format_ptr + 1) == 'E' || *(format_ptr + 1) == 'O')
            format_ptr++;

        switch (*++format_ptr) {
            case 'a':
                msl_extract_field(_current_locale.time_cmpt_ptr->Day_Names, tm.tm_wday * 2);
                strcpy(temp_string, __strftime_buf);
                num_chars = emit(str, strlen(temp_string), &space_remaining, "%s", temp_string);
                break;

            case 'A':
                msl_extract_field(_current_locale.time_cmpt_ptr->Day_Names, tm.tm_wday * 2 + 1);
                strcpy(temp_string, __strftime_buf);
                num_chars = emit(str, strlen(temp_string), &space_remaining, "%s", temp_string);
                break;

            case 'b':
            case 'h':
                msl_extract_field(_current_locale.time_cmpt_ptr->MonthNames, tm.tm_mon * 2);
                num_chars = emit(str, 3, &space_remaining, "%.3s", __strftime_buf);
                break;

            case 'B':
                msl_extract_field(_current_locale.time_cmpt_ptr->MonthNames, tm.tm_mon * 2 + 1);
                strcpy(temp_string, __strftime_buf);
                num_chars = emit(str, strlen(temp_string), &space_remaining, "%s", temp_string);
                break;

            case 'c':
                num_chars = strftime(str, space_remaining + 1, _current_locale.time_cmpt_ptr->DateTime_Format, &tm);
                space_remaining -= num_chars;
                break;

            case 'd':
                num_chars = emit(str, 2, &space_remaining, "%.2d", tm.tm_mday);
                break;

            case 'D':
                num_chars = strftime(str, space_remaining + 1, "%m/%d/%y", &tm);
                break;

            case 'e':
                num_chars = emit(str, 2, &space_remaining, "%2d", tm.tm_mday);
                break;

            case 'F':
                num_chars = emit(str, 10, &space_remaining, "%.4d-%.2d-%.2d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
                break;

            case 'g':
                ISO8601WeekNo = ISO8601Week(timeptr, &ISO8601Year);
                num_chars = emit(str, 2, &space_remaining, "%.2d", ISO8601Year % 100);
                break;

            case 'G':
                ISO8601WeekNo = ISO8601Week(timeptr, &ISO8601Year);
                num_chars = emit(str, 4, &space_remaining, "%.4d", ISO8601Year + 1900);
                break;

            case 'H':
                num_chars = emit(str, 2, &space_remaining, "%.2d", tm.tm_hour);
                break;

            case 'I':
                num_chars = emit(str, 2, &space_remaining, "%.2d", (n = tm.tm_hour % 12) ? n : 12);
                break;

            case 'j':
                num_chars = emit(str, 3, &space_remaining, "%.3d", tm.tm_yday + 1);
                break;

            case 'm':
                num_chars = emit(str, 2, &space_remaining, "%.2d", tm.tm_mon + 1);
                break;

            case 'M':
                num_chars = emit(str, 2, &space_remaining, "%.2d", tm.tm_min);
                break;

            case 'n':
                num_chars = emit(str, 2, &space_remaining, "\n");
                break;

            case 'p':
                msl_extract_field(_current_locale.time_cmpt_ptr->am_pm, tm.tm_hour >= 12 ? 1 : 0);
                num_chars = emit(str, strlen(__strftime_buf), &space_remaining, "%s", __strftime_buf);
                break;

            case 'r':
                num_chars = strftime(str, space_remaining + 1, _current_locale.time_cmpt_ptr->Twelve_hr_format, &tm);
                space_remaining -= num_chars;
                break;

            case 'R':
                num_chars = strftime(str, space_remaining + 1, "%H:%M", &tm);
                space_remaining -= num_chars;
                break;

            case 'S':
                num_chars = emit(str, 2, &space_remaining, "%.2d", tm.tm_sec);
                break;

            case 't':
                num_chars = emit(str, 2, &space_remaining, "\t");
                break;

            case 'T':
                num_chars = strftime(str, space_remaining + 1, "%H:%M:%S", &tm);
                space_remaining -= num_chars;
                break;

            case 'u':
                if (tm.tm_wday == 0)
                    num_chars = emit(str, 1, &space_remaining, "7");
                else
                    num_chars = emit(str, 1, &space_remaining, "%.1d", tm.tm_wday);
                break;

            case 'U':
                num_chars = emit(str, 2, &space_remaining, "%.2d", week_num(&tm, 0));
                break;

            case 'V':
                ISO8601WeekNo = ISO8601Week(timeptr, &ISO8601Year);
                num_chars = emit(str, 2, &space_remaining, "%.2d", ISO8601WeekNo);
                break;

            case 'w':
                num_chars = emit(str, 1, &space_remaining, "%.1d", tm.tm_wday);
                break;

            case 'W':
                num_chars = emit(str, 2, &space_remaining, "%.2d", week_num(&tm, 1));
                break;

            case 'x':
                num_chars = strftime(str, space_remaining + 1, _current_locale.time_cmpt_ptr->Date_Format, &tm);
                space_remaining -= num_chars;
                break;

            case 'X':
                num_chars = strftime(str, space_remaining + 1, _current_locale.time_cmpt_ptr->Time_Format, &tm);
                space_remaining -= num_chars;
                break;

            case 'C':
            case 'y':
                num_chars = emit(str, 2, &space_remaining, "%.2d", tm.tm_year % 100);
                break;

            case 'Y':
                num_chars = emit(str, 4, &space_remaining, "%.4d", tm.tm_year + 1900);
                break;

            case 'z': {
                time_t local, utc;
                double diff, hour, min;
                struct tm *tm_utc;
                struct tm *tm_local;
                struct tm tmp;

                local = __get_time();
                tm_utc = msl_gmtime(&local);
                if (tm_utc == NULL) {
                    num_chars = emit(str, 4, &space_remaining, "0000");
                    break;
                }
                __time2tm(local, loc_ptr);
                tmp = *loc_ptr;
                utc = msl_mktime(&tmp);
                local = msl_mktime(tm_utc);
                diff = msl_difftime(utc, local);
                hour = (double)((int)diff / 3600);
                min = diff / 60.0 - hour * 60.0;
                {
                    int im = (int)min;
                    min = (double)(im < 0 ? -im : im);
                }
                num_chars = emit(str, 5, &space_remaining, "%+03.0f%02.0f", hour, min);
                break;
            }

            case 'Z':
                name = _current_locale.time_cmpt_ptr->TimeZone;
                if (*name == '\0') {
                    num_chars = 0;
                    str[0] = '\0';
                } else {
                    num_chars = emit(str, strlen(name), &space_remaining, "%s", name);
                }
                break;

            case '%':
                num_chars = emit(str, 2, &space_remaining, "%%", *format_ptr);
                break;

            default:
                num_chars = emit(str, 2, &space_remaining, "%%%c", *format_ptr);
                break;
        }

        if (!num_chars)
            return 0;

        chars_written += num_chars;
        str += num_chars;
        format_ptr++;
    }

    *str = '\0';
    return (chars_written > max_size) ? 0 : chars_written;
}
