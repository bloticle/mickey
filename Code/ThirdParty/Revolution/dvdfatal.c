#define NULL ((void*)0)

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed char s8;
typedef int BOOL;
#define TRUE 1
#define FALSE 0

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef void (*DVDOptionalCommandChecker)(void);

extern u8 SCGetLanguage(void);
extern s8 SCGetProductGameRegion(void);
extern void OSSetFontEncode(u16 encode);
extern void OSFatal(GXColor fg, GXColor bg, const char* msg);
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

static void (*FatalFunc)(void) = NULL;

extern const char lbl_806E922C[];
extern const char lbl_806E92D0[];
extern const char* __DVD_FatalMsgJP[];
extern const char* __DVD_FatalMsgEU[];
static const char* __DVD_FatalMsgKR[2] = { lbl_806E922C, lbl_806E92D0 };

extern const GXColor lbl_806FF038;

void __DVDShowFatalMessage(void) {
    const char* const* message;
    GXColor bg = { 0, 0, 0, 0 };
    GXColor fg = lbl_806FF038;

    if (SCGetLanguage() == 0) {
        OSSetFontEncode(1);
    } else {
        OSSetFontEncode(0);
    }

    switch (SCGetProductGameRegion()) {
    default:
        message = __DVD_FatalMsgJP;
        break;
    case 2:
        message = __DVD_FatalMsgEU;
        break;
    case 4:
    case 5:
        message = __DVD_FatalMsgKR;
        break;
    }

    OSFatal(fg, bg, (SCGetLanguage() > 6) ? message[1] : message[SCGetLanguage()]);
}

BOOL DVDSetAutoFatalMessaging(BOOL enable) {
    BOOL enabled;
    BOOL prev;

    enabled = OSDisableInterrupts();
    prev = FatalFunc ? TRUE : FALSE;
    FatalFunc = enable ? __DVDShowFatalMessage : NULL;
    OSRestoreInterrupts(enabled);
    return prev;
}

BOOL __DVDGetAutoFatalMessaging(void) {
    return FatalFunc ? TRUE : FALSE;
}

void __DVDPrintFatalMessage(void) {
    if (FatalFunc == NULL) {
        return;
    }
    FatalFunc();
}
