typedef unsigned long long clock_t;
typedef long time_t;

extern unsigned long OSGetTick(void);
extern long long OSGetTime(void);
extern long long __div2i(long long num, long long den);

#define OS_TIMER_CLOCK (*(unsigned long *)0x800000F8 >> 2)
#define BIAS ((long)((((365L * 30L) + 7L) * 24L + 0L) * 60L * 60L))

clock_t __get_clock(void) {
    return (clock_t)OSGetTick();
}

time_t __get_time(void) {
    long long t = OSGetTime();
    return (time_t)__div2i(t, (long long)OS_TIMER_CLOCK) - 0x43E83E00L;
}

int __to_gm_time(time_t *time) {
    (void)time;
    return 0;
}

int __isdst(void) {
    return 0;
}
