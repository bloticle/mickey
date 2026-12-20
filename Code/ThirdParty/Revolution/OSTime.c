typedef unsigned long u32;
typedef unsigned long long u64;
typedef signed long s32;
typedef signed long long s64;
typedef int BOOL;
typedef s64 OSTime;
typedef u32 OSTick;

typedef struct OSCalendarTime {
    int sec;
    int min;
    int hour;
    int mday;
    int mon;
    int year;
    int wday;
    int yday;
    int msec;
    int usec;
} OSCalendarTime;

#define OS_BUS_CLOCK   (*(u32*)0x800000F8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)

#define OSTicksToSeconds(ticks)      ((ticks) / (OS_TIMER_CLOCK))
#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))
#define OSTicksToMicroseconds(ticks) (((ticks) * 8) / (OS_TIMER_CLOCK / 125000))

#define BIAS 0xB2575

static int YearDays[12] = {
    0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334,
};

static int LeapYearDays[12] = {
    0, 31, 60, 91, 121, 152, 182, 213, 244, 274, 305, 335,
};

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

static OSTime OS_SYSTEM_TIME : 0x800030D8;

asm OSTime OSGetTime(void) {
    nofralloc
loop:
    mftbu r3
    mftb r4
    mftbu r5
    cmpw r3, r5
    bne loop
    blr
}

asm OSTick OSGetTick(void) {
    nofralloc
    mftb r3
    blr
}

OSTime __OSGetSystemTime(void) {
    BOOL enabled;
    OSTime* timeAdjustAddr = (OSTime*)0x800030D8;
    OSTime result;

    enabled = OSDisableInterrupts();
    result = OSGetTime() + *timeAdjustAddr;
    OSRestoreInterrupts(enabled);
    return result;
}

OSTime __OSTimeToSystemTime(OSTime time) {
    BOOL enabled;
    OSTime* timeAdjustAddr = (OSTime*)0x800030D8;
    OSTime result;

    enabled = OSDisableInterrupts();
    result = *timeAdjustAddr + time;
    OSRestoreInterrupts(enabled);
    return result;
}

static inline BOOL IsLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static inline int GetLeapDays(int year) {
    if (year < 1) {
        return 0;
    }
    return (year + 3) / 4 - (year - 1) / 100 + (year - 1) / 400;
}

static inline void GetDates(int days, OSCalendarTime* cal) {
    int year;
    int n;
    int month;
    const int* md;

    cal->wday = (days + 6) % 7;

    for (year = days / 365; days < (n = year * 365 + GetLeapDays(year));) {
        year--;
    }

    days -= n;
    cal->year = year;
    cal->yday = days;

    md = IsLeapYear(year) ? LeapYearDays : YearDays;
    for (month = 12; days < md[--month];) {
    }
    cal->mon = month;
    cal->mday = days - md[month] + 1;
}

void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime* td) {
    int days;
    int secs;
    OSTime d;

    d = ticks % (OSTime)OS_TIMER_CLOCK;
    if (d < 0) {
        d += (OSTime)OS_TIMER_CLOCK;
    }

    td->usec = (int)(OSTicksToMicroseconds(d) % 1000);
    td->msec = (int)(OSTicksToMilliseconds(d) % 1000);

    ticks -= d;
    days = (int)(OSTicksToSeconds(ticks) / 86400 + BIAS);
    secs = (int)(OSTicksToSeconds(ticks) % 86400);
    if (secs < 0) {
        days -= 1;
        secs += 86400;
    }

    GetDates(days, td);

    td->hour = secs / 60 / 60;
    td->min = (secs / 60) % 60;
    td->sec = secs % 60;
}
