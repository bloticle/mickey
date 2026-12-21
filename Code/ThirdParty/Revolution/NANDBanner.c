typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct NANDBanner {
    u32 signature;
    u32 flag;
    u16 iconSpeed;
    u8 reserved[22];
    u16 comment[2][32];
    u8 bannerTexture[192 * 64 * 2];
    u8 iconTexture[8][48 * 48 * 2];
} NANDBanner;

extern void* memset(void* dst, int val, u32 n);
extern int wcscmp(const u16* s1, const u16* s2);
extern u16* wcsncpy(u16* dst, const u16* src, u32 n);

void NANDInitBanner(NANDBanner* banner, u32 flag, const u16* title, const u16* comment) {
    memset(banner, 0, sizeof(NANDBanner));
    banner->flag = flag;
    banner->signature = 0x5749424E;

    if (wcscmp(title, L"") == 0) {
        wcsncpy(banner->comment[0], L" ", 32);
    } else {
        wcsncpy(banner->comment[0], title, 32);
    }

    if (wcscmp(comment, L"") == 0) {
        wcsncpy(banner->comment[1], L" ", 32);
    } else {
        wcsncpy(banner->comment[1], comment, 32);
    }
}
