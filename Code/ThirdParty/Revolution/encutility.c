typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef s32 ENCResult;
typedef s32 ENCBreakType;

#define ENC_OK              0
#define ENC_ERR_INVALID_PARAM -3

#define ENC_BR_KEEP         0
#define ENC_BR_CRLF         1
#define ENC_BR_CR           2
#define ENC_BR_LF           3

extern const char* __ENCVersion;
static s32 enc_initialized;

extern void OSRegisterVersion(const char* version);
extern void* memset(void* dst, int val, u32 n);

ENCResult ENCiCheckParameters(s32 dstnotnull, s32* dstlen, s32* dstlimit, s32* dstvalid,
                              s32 srcnotnull, s32* srclen, s32* srclimit, s32* srcvalid) {
    ENCResult res = ENC_OK;

    if (!enc_initialized) {
        OSRegisterVersion(__ENCVersion);
        enc_initialized = 1;
    }

    if (srclen != 0) {
        *srclimit = *srclen;
    } else {
        *srclimit = -1;
    }

    if (dstlen != 0) {
        *dstlimit = *dstlen;
    } else {
        *dstlimit = -1;
        res = ENC_ERR_INVALID_PARAM;
    }

    if (!srcnotnull) {
        res = ENC_ERR_INVALID_PARAM;
    }

    if (!dstnotnull) {
        *dstvalid = 0;
        *dstlimit = -1;
    }

    if (*srclimit < 0) {
        *srcvalid = 0;
    }

    if (res != ENC_OK) {
        *dstlen = 0;
        *srclen = 0;
    }

    return res;
}

s32 ENCiCheckBreakType(u32 c1, u32 c2) {
    if (c1 == 0x0A) {
        return 1;
    }
    if (c1 == 0x0D) {
        return (c2 == 0x0A) ? 2 : 1;
    }
    return 0;
}

s32 ENCiWriteBreakType(u8* dst, u32 width, ENCBreakType type, s32 write) {
    if (write) {
        memset(dst, 0, width - 1);
        switch (type) {
        case ENC_BR_CRLF:
            *(u8*)((u32)dst + width - 1) = 0x0D;
            memset(dst + width, 0, width - 1);
            *(u8*)(width * 2 + (u32)dst - 1) = 0x0A;
            return 2;
        case ENC_BR_CR:
            *(u8*)((u32)dst + width - 1) = 0x0D;
            return 1;
        case ENC_BR_LF:
            *(u8*)((u32)dst + width - 1) = 0x0A;
            return 1;
        }
    } else {
        switch (type) {
        case ENC_BR_CRLF:
            return 2;
        case ENC_BR_CR:
            return 1;
        case ENC_BR_LF:
            return 1;
        }
    }
    return 0;
}
