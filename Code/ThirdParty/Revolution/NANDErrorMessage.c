typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef char s8;
typedef int BOOL;

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef struct ErrorMsgEntry {
    s32 code;
    s32 region;
    const char** msgs;
} ErrorMsgEntry;

typedef struct ErrorMsgTable {
    ErrorMsgEntry e[21];
} ErrorMsgTable;

typedef void (*NANDErrorMsgFunc)(s32 code);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSFatal(GXColor fg, GXColor bg, const char* msg);
extern u8 SCGetLanguage(void);
extern s8 SCGetProductArea(void);
extern void OSReport_or_FontEncoding(BOOL shiftJis);

static const GXColor sFgColor = { 0xFF, 0xFF, 0xFF, 0xFF };
extern const char* sFallbackMsgs[7];
extern const ErrorMsgTable sErrorMsgTable;
static NANDErrorMsgFunc sErrorMsgFunc;

static inline const char** search(s32 code, s32 region) {
    u8 i = 0;
    ErrorMsgTable table = sErrorMsgTable;

    while (i < 21) {
        if (table.e[i].region == region) {
            if (code == table.e[i].code) {
                return table.e[i].msgs;
            }
            i++;
        } else {
            i += 7;
        }
    }

    return sFallbackMsgs;
}

static void __nandPrintErrorMessage(s32 code) {
    GXColor bg = { 0, 0, 0, 0 };
    GXColor fg = sFgColor;
    const char** msgs;
    const char* msg;

    if (SCGetLanguage() == 0) {
        OSReport_or_FontEncoding(1);
    } else {
        OSReport_or_FontEncoding(0);
    }

    switch (SCGetProductArea()) {
    default:
        msgs = search(code, 0);
        break;
    case 2:
        msgs = search(code, 1);
        break;
    case 4:
    case 5:
        msgs = search(code, 2);
        break;
    }

    if (SCGetLanguage() > 6) {
        msg = msgs[1];
    } else {
        msg = msgs[SCGetLanguage()];
    }

    OSFatal(fg, bg, msg);
}

BOOL NANDSetAutoErrorMessaging(BOOL flag) {
    BOOL enabled = OSDisableInterrupts();
    BOOL prev = (sErrorMsgFunc != 0);

    sErrorMsgFunc = flag ? __nandPrintErrorMessage : 0;
    OSRestoreInterrupts(enabled);
    return prev;
}

void __NANDCallErrorMessageFunc(s32 code) {
    if (sErrorMsgFunc != 0) {
        sErrorMsgFunc(code);
    }
}
