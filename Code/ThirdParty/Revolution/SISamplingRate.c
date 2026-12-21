typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int BOOL;

typedef struct XY {
    u16 line;
    u8 count;
} XY;

static u32 SamplingRate;

static XY XYNTSC[12] = {
    { 246, 2 },
    {  14, 19 },
    {  30, 9 },
    {  44, 6 },
    {  52, 5 },
    {  65, 4 },
    {  87, 3 },
    {  87, 3 },
    {  87, 3 },
    { 131, 2 },
    { 131, 2 },
    { 131, 2 },
};

static XY XYPAL[12] = {
    { 296, 2 },
    {  15, 21 },
    {  29, 11 },
    {  45, 7 },
    {  52, 6 },
    {  63, 5 },
    {  78, 4 },
    { 104, 3 },
    { 104, 3 },
    { 104, 3 },
    { 104, 3 },
    { 156, 2 },
};

#define VI_NTSC      0
#define VI_PAL       1
#define VI_MPAL      2
#define VI_DEBUG_PAL 5

extern u16 __VIRegs[59] : 0xCC002000;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void OSReport(const char* msg, ...);
extern u32 VIGetTvFormat(void);
extern void SISetXY(u32 line, u8 count);

void SISetSamplingRate(u32 msec) {
    XY* xy;
    BOOL enabled;

    if (msec > 11) {
        msec = 11;
    }

    enabled = OSDisableInterrupts();
    SamplingRate = msec;

    switch (VIGetTvFormat()) {
    case VI_NTSC:
    case VI_MPAL:
    case VI_DEBUG_PAL:
        xy = XYNTSC;
        break;
    case VI_PAL:
        xy = XYPAL;
        break;
    default:
        OSReport("SISetSamplingRate: unknown TV format. Use default.");
        msec = 0;
        xy = XYNTSC;
        break;
    }

    SISetXY(((__VIRegs[54] & 1) + 1) * xy[msec].line, xy[msec].count);
    OSRestoreInterrupts(enabled);
}

void SIRefreshSamplingRate(void) {
    SISetSamplingRate(SamplingRate);
}
