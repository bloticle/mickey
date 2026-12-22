typedef struct __va_list_struct {
    char gpr;
    char fpr;
    char reserved[2];
    char* input_arg_area;
    char* reg_save_area;
} va_list[1];

#define va_start(ap, fmt) __builtin_va_info(&ap)
#define va_end(ap) ((void)0)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef s32 ISFSFileDescriptor;
typedef void (*ISFSCallback)(s32 result, void* ctxt);
typedef void (*NANDLoggingCallback)(BOOL result, s32 code);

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

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern s64 OSGetTime(void);
extern void OSTicksToCalendarTime(s64 ticks, OSCalendarTime* td);
extern int vsnprintf(char* s, u32 n, const char* fmt, va_list arg);
extern int snprintf(char* s, u32 n, const char* fmt, ...);
extern char* strncpy(char* dst, const char* src, u32 n);
extern void* memset(void* dst, int val, u32 n);
extern int atoi(const char* str);
extern const char* nandGetHomeDir(void);

extern s32 ISFS_OpenAsync(const char* filepath, u32 access, ISFSCallback cb, void* ctxt);
extern s32 ISFS_SeekAsync(ISFSFileDescriptor fd, s32 offset, s32 whence, ISFSCallback cb, void* ctxt);
extern s32 ISFS_ReadAsync(ISFSFileDescriptor fd, void* buffer, u32 length, ISFSCallback cb, void* ctxt);
extern s32 ISFS_WriteAsync(ISFSFileDescriptor fd, const void* buffer, u32 length, ISFSCallback cb, void* ctxt);
extern s32 ISFS_CloseAsync(ISFSFileDescriptor fd, ISFSCallback cb, void* ctxt);

static ISFSFileDescriptor s_fd = -255;
static s32 s_code;
static NANDLoggingCallback s_callback;
static int s_stage;
static char s_workBuf[3][256];

static void asyncRoutine(s32 result, void* ctxt);

static BOOL reserveFileDescriptor(void) {
    BOOL enabled;
    BOOL busy;

    enabled = OSDisableInterrupts();
    if (s_fd == -255) {
        s_fd = -254;
        busy = FALSE;
    } else {
        busy = TRUE;
    }
    OSRestoreInterrupts(enabled);

    return !busy;
}

BOOL NANDLoggingAddMessageAsync(NANDLoggingCallback cb, s32 code, const char* fmt, ...) {
    va_list args;

    if (!reserveFileDescriptor()) {
        return FALSE;
    }

    va_start(args, fmt);
    vsnprintf(s_workBuf[0], 256, fmt, args);
    va_end(args);

    s_callback = cb;
    s_stage = 1;

    if (code == -117 || code == -9) {
        s_code = code;
    }

    if (ISFS_OpenAsync("/shared2/test2/nanderr.log", 3, asyncRoutine, 0) == 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static inline void callbackCaller(BOOL result) {
    if (s_callback) {
        s_callback(result, s_code);
    }
}

static void asyncRoutine(s32 result, void* ctxt) {
    char* buf = s_workBuf[0];
    (void)ctxt;

    if (++s_stage == 2) {
        if (result >= 0) {
            s_fd = result;
            if (ISFS_SeekAsync(s_fd, 0, 0, asyncRoutine, 0) != 0) {
                callbackCaller(FALSE);
            }
        } else {
            callbackCaller(FALSE);
        }
    } else if (s_stage == 3) {
        if (result == 0) {
            if (ISFS_ReadAsync(s_fd, buf + 256, 256, asyncRoutine, 0) != 0) {
                callbackCaller(FALSE);
            }
        } else {
            callbackCaller(FALSE);
        }
    } else if (s_stage == 4) {
        if (result == 256) {
            if (ISFS_SeekAsync(s_fd, 0, 0, asyncRoutine, 0) != 0) {
                callbackCaller(FALSE);
            }
        } else {
            callbackCaller(FALSE);
        }
    } else if (s_stage == 5) {
        if (result == 0) {
            OSCalendarTime td;
            char title[64];
            int count;
            int n;
            char* p = buf + 256;
            p[255] = '\0';
            count = atoi(p);
            memset(buf + 512, ' ', 254);

            OSTicksToCalendarTime(OSGetTime(), &td);
            strncpy(title, nandGetHomeDir() + 7, 17);
            title[8] = '-';
            title[17] = '\0';

            n = snprintf(buf + 512, 256, "%d %04d/%02d/%02d %02d:%02d:%02d %s %s",
                         count % 63 + 1,
                         td.year, td.mon + 1, td.mday, td.hour, td.min, td.sec,
                         title, buf);
            if (n < 256) {
                (buf + 512)[n] = ' ';
            }
            (buf + 512)[254] = '\r';
            (buf + 512)[255] = '\n';

            if (ISFS_WriteAsync(s_fd, buf + 512, 256, asyncRoutine, 0) != 0) {
                callbackCaller(FALSE);
            }
        } else {
            callbackCaller(FALSE);
        }
    } else if (s_stage == 6) {
        if (result == 256) {
            int pos = atoi(buf + 256);
            if (ISFS_SeekAsync(s_fd, pos * 256, 0, asyncRoutine, 0) != 0) {
                callbackCaller(FALSE);
            }
        } else {
            callbackCaller(FALSE);
        }
    } else if (s_stage == 7) {
        int pos = atoi(buf + 256);
        if (result == pos * 256) {
            if (ISFS_WriteAsync(s_fd, buf + 512, 256, asyncRoutine, 0) != 0) {
                callbackCaller(FALSE);
            }
        } else {
            callbackCaller(FALSE);
        }
    } else if (s_stage == 8) {
        if (result == 256) {
            if (ISFS_CloseAsync(s_fd, asyncRoutine, 0) != 0) {
                callbackCaller(FALSE);
            }
        } else {
            callbackCaller(FALSE);
        }
    } else if (s_stage == 9) {
        if (result == 0) {
            s_fd = -255;
            callbackCaller(TRUE);
        } else {
            callbackCaller(FALSE);
        }
    }
}
