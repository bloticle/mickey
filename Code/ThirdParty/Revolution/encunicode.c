typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef s32 ENCResult;
typedef s32 ENCBreakType;

#define ENC_OK              0
#define ENC_ERR_NO_BUF_LEFT -1
#define ENC_ERR_INVALID_FORMAT -4

extern ENCResult ENCiCheckParameters(s32 dstnotnull, s32* dstlen, s32* dstlimit, s32* dstvalid,
                                     s32 srcnotnull, s32* srclen, s32* srclimit, s32* srcvalid);
extern s32 ENCiCheckBreakType(u32 c1, u32 c2);
extern s32 ENCiWriteBreakType(u8* dst, u32 width, ENCBreakType type, s32 write);

static u32 utf8_to_ucs4(const u8* src, s32 len);
static ENCResult ENCiConvertStringUtf8ToUtf16(u16* dst, s32* dstlen, const u8* src, s32* srclen, ENCBreakType brtype);

ENCResult ENCConvertStringUtf8ToUtf16(u16* dst, s32* dstlen, const u8* src, s32* srclen) {
    return ENCiConvertStringUtf8ToUtf16(dst, dstlen, src, srclen, 0);
}

static ENCResult ENCiConvertStringUtf8ToUtf16(u16* dst, s32* dstlen, const u8* src, s32* srclen, ENCBreakType brtype) {
    s32 srclimit = -1;
    s32 dstlimit = -1;
    s32 dstvalid = 1;
    s32 srcvalid = 1;
    s32 srccnt = 0;
    s32 dstcnt = 0;
    ENCResult ret;
    u32 c;
    s32 u16len;
    s32 u8len;
    u32 ucs4;

    ret = ENCiCheckParameters(dst != 0, dstlen, &dstlimit, &dstvalid,
                              src != 0, srclen, &srclimit, &srcvalid);
    if (ret != ENC_OK) {
        return ret;
    }

    if ((srclimit >= 3 || !srcvalid) && src[0] == 0xEF && src[1] == 0xBB && src[2] == 0xBF) {
        srccnt = 3;
        src += 3;
    }

    while ((c = *src) != 0 && (srccnt < srclimit || !srcvalid)) {
        if (dstcnt >= dstlimit && dstvalid) {
            ret = ENC_ERR_NO_BUF_LEFT;
            break;
        }

        if (brtype > 0) {
            u8 next = (srclimit - srccnt > 1 || !srcvalid) ? src[1] : 0;
            u8len = ENCiCheckBreakType(c, next);
            if (u8len > 0) {
                s32 written = ENCiWriteBreakType((u8*)dst, 2, brtype, dstvalid);
                if (dstlimit - dstcnt < written && dstvalid) {
                    ret = ENC_ERR_NO_BUF_LEFT;
                    break;
                }
                src += u8len;
                srccnt += u8len;
                dstcnt += written;
                if (dstvalid) {
                    dst += written;
                }
                continue;
            }
        }

        if (c < 0x80) {
            if (dstvalid) {
                *dst = c;
                dst++;
            }
            dstcnt++;
            src++;
            srccnt++;
            continue;
        }

        if ((c & 0xE0) == 0xC0) {
            u8len = 2;
            u16len = 1;
        } else if ((c & 0xF0) == 0xE0) {
            u8len = 3;
            u16len = 1;
        } else if ((c & 0xF8) == 0xF0) {
            u8len = 4;
            u16len = 2;
        } else {
            ret = ENC_ERR_INVALID_FORMAT;
            break;
        }

        if (srclimit - srccnt < u8len && srcvalid) {
            break;
        }

        ucs4 = utf8_to_ucs4(src, u8len);
        if (ucs4 == 0) {
            ret = ENC_ERR_INVALID_FORMAT;
            break;
        }

        if (dstvalid) {
            if (dstlimit - dstcnt < u16len) {
                ret = ENC_ERR_NO_BUF_LEFT;
                break;
            }
            if (u16len == 1) {
                *dst = (u16)ucs4;
            }
            if (u16len == 2) {
                dst[0] = (u16)(((ucs4 >> 10) + 0xD7C0) & 0xFFFF);
                dst[1] = (u16)((ucs4 & 0x3FF) + 0xDC00);
            }
            dst += u16len;
        }

        dstcnt += u16len;
        src += u8len;
        srccnt += u8len;
    }

    if (srclen != 0) {
        *srclen = srccnt;
    }
    if (dstlen != 0) {
        *dstlen = dstcnt;
    }

    return ret;
}

static u32 utf8_to_ucs4(const u8* src, s32 len) {
    u32 ret = 0;
    s32 i;
    u32 c;

    switch (len) {
    case 1:
        ret = src[0];
        break;
    case 2:
        ret = src[0] & 0x1F;
        break;
    case 3:
        ret = src[0] & 0x0F;
        break;
    case 4:
        ret = src[0] & 0x07;
        break;
    default:
        return 0;
    }

    for (i = 1; i < len; i++) {
        c = src[i];
        if ((c & 0xC0) != 0x80) {
            return 0;
        }
        ret <<= 6;
        ret += (c & 0x3F);
    }

    return ret;
}
