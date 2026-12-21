typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef int s32;
typedef int BOOL;

extern int strcmp(const char* s1, const char* s2);

typedef struct {
    s8 area;
    char string[4];
} ProductAreaEntry;

typedef struct {
    s8 region;
    char string[3];
} ProductGameRegionEntry;

static ProductAreaEntry ProductAreaAndStringTbl[] = {
    { 0, "JPN" },
    { 1, "USA" },
    { 2, "EUR" },
    { 3, "AUS" },
    { 4, "BRA" },
    { 5, "TWN" },
    { 5, "ROC" },
    { 6, "KOR" },
    { 7, "HKG" },
    { 8, "ASI" },
    { 9, "LTN" },
    { 10, "SAF" },
    { 11, "CHN" },
    { -1, "" }
};

static ProductGameRegionEntry ProductGameRegionAndStringTbl[] = {
    { 0, "JP" },
    { 1, "US" },
    { 2, "EU" },
    { 4, "KR" },
    { 5, "CN" },
    { -1, "" }
};

BOOL __SCGetProductInfo(const char* type, char* buf, u32 bufSize) {
    u8* p = (u8*)0x80003800;
    BOOL found = 0;
    u32 i = 0;
    u32 key = 0x73B5DBFA;
    u32 typeIdx = 0;
    u32 outIdx = 0;
    u8 ch;

    for (i = 0; i < 256; i++) {
        ch = p[i];
        if (ch != 0) {
            ch = (u8)(ch ^ key);
            if (type[typeIdx] == '\0' && ch == '=') {
                found = 1;
                break;
            }
            typeIdx = ((ch ^ type[typeIdx]) & 0xDF) == 0 ? typeIdx + 1 : 0;
        }
        key = (key >> 31) | (key << 1);
    }

    if (found) {
        for (i++; i < 256 && outIdx < bufSize; i++) {
            key = (key >> 31) | (key << 1);
            ch = p[i];
            if (ch != 0) {
                ch = (u8)(ch ^ key);
                if (ch == '\r' || ch == '\n') {
                    ch = 0;
                }
            }
            buf[outIdx++] = (char)ch;
            if (ch == 0) {
                return 1;
            }
        }
    }
    return 0;
}

s8 SCGetProductArea(void) {
    s8 area;
    char buf[4];
    ProductAreaEntry* entry = ProductAreaAndStringTbl;

    if (__SCGetProductInfo("AREA", buf, sizeof(buf))) {
        while ((area = entry->area) != -1) {
            if (strcmp(entry->string, buf) == 0) {
                return area;
            }
            entry++;
        }
    }
    return -1;
}

s8 SCGetProductGameRegion(void) {
    s8 region;
    char buf[3];
    ProductGameRegionEntry* entry = ProductGameRegionAndStringTbl;

    if (__SCGetProductInfo("GAME", buf, sizeof(buf))) {
        while ((region = entry->region) != -1) {
            if (strcmp(entry->string, buf) == 0) {
                return region;
            }
            entry++;
        }
    }
    return -1;
}
