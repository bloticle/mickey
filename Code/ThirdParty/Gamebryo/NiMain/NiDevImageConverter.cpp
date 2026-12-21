typedef unsigned long size_t;
typedef unsigned int NiUInt32;
typedef unsigned short NiUInt16;
typedef unsigned char NiUInt8;

extern "C" {
void* memcpy(void*, const void*, size_t);
}

struct NiMemHint {
    enum Hint {
        NONE = 0,
        USAGE_TEXTURE = 2 << 16,
        IS_BULK = 1 << 30,
        TEXTURE = USAGE_TEXTURE | IS_BULK
    };
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* NiMalloc(size_t stSizeInBytes, const NiMemHint& kHint = NiMemHint(0));
void NiFree(void* pvMem);

inline int NiMemcpy(void* pvDest, size_t stDestSize, const void* pvSrc, size_t stCount) {
    if (stDestSize < stCount)
        return -1;
    memcpy(pvDest, pvSrc, stCount);
    return 0;
}

#define NiAlloc2(T, count, hint) ((T*)NiMalloc(sizeof(T) * (count), NiMemHint(hint)))

class NiSystemDesc {
public:
    static inline const NiSystemDesc& GetSystemDesc() { return *ms_pkSystemDesc; }
    inline bool IsLittleEndian() const { return false; }

protected:
    static NiSystemDesc* ms_pkSystemDesc;
};

namespace NiEndian {
    inline void Swap16(char* pcValue) {
        char cTemp = pcValue[0];
        pcValue[0] = pcValue[1];
        pcValue[1] = cTemp;
    }
}

class NiPalette {
public:
    class PaletteEntry {
    public:
        unsigned char m_ucRed;
        unsigned char m_ucGreen;
        unsigned char m_ucBlue;
        unsigned char m_ucAlpha;
    };

    inline const PaletteEntry* GetEntries() const { return m_pkPalette; }

protected:
    unsigned char m_pad[0x14];
    PaletteEntry* m_pkPalette;
};

class NiPixelData {
public:
    inline unsigned int GetNumMipmapLevels() const { return m_uiMipmapLevels; }
    inline unsigned int GetWidth(unsigned int uiMipmapLevel = 0, unsigned int uiFace = 0) const {
        (void)uiFace;
        return m_puiWidth[uiMipmapLevel];
    }
    inline unsigned int GetHeight(unsigned int uiMipmapLevel = 0, unsigned int uiFace = 0) const {
        (void)uiFace;
        return m_puiHeight[uiMipmapLevel];
    }
    inline unsigned char* GetPixels(unsigned int uiMipmapLevel = 0, unsigned int uiFace = 0) {
        return m_pucPixels + uiFace * m_puiOffsetInBytes[m_uiMipmapLevels] +
            m_puiOffsetInBytes[uiMipmapLevel];
    }

protected:
    unsigned char m_pad[0x50];
    unsigned char* m_pucPixels;
    unsigned int* m_puiWidth;
    unsigned int* m_puiHeight;
    unsigned int* m_puiOffsetInBytes;
    unsigned int m_uiMipmapLevels;
};

class NiDevImageConverter {
public:
    class PixelBits {
    public:
        inline PixelBits() {}
        unsigned int m_uiRM, m_uiGM, m_uiBM, m_uiAM;
        unsigned char m_ucRS, m_ucGS, m_ucBS, m_ucAS;
        unsigned char m_ucRQ, m_ucGQ, m_ucBQ, m_ucAQ;
    };

    static void ConvertBUMPLUMA32ToBUMPLUMA32_WII(NiPixelData* pkDest);
    static void ConvertRGBA16ToBGRA16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGB16To16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGBA16ToBGRA4443(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGBA32ToBGRA4443(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertBGRA16ToRGBA16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPAL4To24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPAL4To32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPALA4To24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPALA4To32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPAL8To16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPAL8To24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPAL8To32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPALA8To16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPALA8To24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertPALA8To32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGB24To16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGB24ToBGR565_BE(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGB24To24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGB24To32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGBA32To16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGBA32To24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertRGBA32To32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void Convert16ToRGB24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void Convert16AlphaToRGBA32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void Convert16NoAlphaToRGBA32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void Convert24ToRGB24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void Convert24ToRGBA32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void Convert32ToRGB24(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void Convert32AlphaToRGBA32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void Convert32NoAlphaToRGBA32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertBUMPLUMA32To32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertBUMPLUMA32To16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertBUMP16To32(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
    static void ConvertBUMP16To16(unsigned int uiWidth,
        unsigned int uiHeight, unsigned int uiDestSize,
        unsigned char* pucDest, const NiPalette* pkSrcPal,
        const PixelBits& kDestBits, const unsigned char* pucSrc,
        const PixelBits& kSrcBits);
};

#define PackPixel(val, kBits, cComp) \
    (((((unsigned long)val) >> kBits.m_uc##cComp##Q) \
    << kBits.m_uc##cComp##S) & kBits.m_ui##cComp##M)

#define UnpackPixel(pS, kBits, cComp) \
    ((unsigned char)((((*pS) & kBits.m_ui##cComp##M) \
    >> kBits.m_uc##cComp##S) << kBits.m_uc##cComp##Q))

#define UnpackPixelDirect(val, kBits, cComp) \
    ((unsigned char)((((val) & kBits.m_ui##cComp##M) \
    >> kBits.m_uc##cComp##S) << kBits.m_uc##cComp##Q))

void NiDevImageConverter::ConvertBUMPLUMA32ToBUMPLUMA32_WII(
    NiPixelData* pkDest)
{
    unsigned int l, i, j;
    unsigned int uiLevels, uiWidth, uiHeight;
    uiLevels = pkDest->GetNumMipmapLevels();
    for (l = 0; l < uiLevels; l++)
    {
        unsigned char* pucPixels = pkDest->GetPixels(l);

        uiWidth = pkDest->GetWidth(l);
        uiHeight = pkDest->GetHeight(l);

        for (j = 0; j < uiHeight; j++)
        {
            for (i = 0; i < uiWidth; i++)
            {
                unsigned char ucTemp = pucPixels[1];
                ucTemp += 128;

                pucPixels[2] = ucTemp;

                ucTemp = pucPixels[0];

                pucPixels[0] = pucPixels[3];
                pucPixels[1] = 0xff;

                ucTemp += 128;
                pucPixels[3] = ucTemp;
                pucPixels += 4;
            }
        }
    }
}

void NiDevImageConverter::ConvertRGBA16ToBGRA16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;
    unsigned short* pusW = (unsigned short*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR, ucG, ucB, ucA;
            ucR = UnpackPixel(pusSrc, kSrcBits, R);
            ucG = UnpackPixel(pusSrc, kSrcBits, G);
            ucB = UnpackPixel(pusSrc, kSrcBits, B);
            ucA = UnpackPixel(pusSrc, kSrcBits, A);

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(ucA, kDestBits, A));

            pusW++;
            pusSrc++;
        }
    }
}

void NiDevImageConverter::ConvertRGB16To16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;
    unsigned short* pusW = (unsigned short*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR, ucG, ucB;
            ucR = UnpackPixel(pusSrc, kSrcBits, R);
            ucG = UnpackPixel(pusSrc, kSrcBits, G);
            ucB = UnpackPixel(pusSrc, kSrcBits, B);

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B));

            pusW++;
            pusSrc++;
        }
    }
}

void NiDevImageConverter::ConvertRGBA16ToBGRA4443(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;
    unsigned short* pusW = (unsigned short*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR, ucG, ucB, ucA;
            ucR = UnpackPixel(pusSrc, kSrcBits, R);
            ucG = UnpackPixel(pusSrc, kSrcBits, G);
            ucB = UnpackPixel(pusSrc, kSrcBits, B);
            ucA = UnpackPixel(pusSrc, kSrcBits, A);

            if (ucA)
            {
                bool bOneBitAlpha =
                    !(kSrcBits.m_uiAM & (kSrcBits.m_uiAM - 1));
                ucA = (bOneBitAlpha ? 0xE0 : (ucA & 0xE0));
            }

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(ucA, kDestBits, A));

            pusW++;
            pusSrc++;
        }
    }
}

void NiDevImageConverter::ConvertRGBA32ToBGRA4443(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    unsigned short* pusW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);
            unsigned char ucA = *(pucSrc++);

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(ucA, kDestBits, A));

            pusW++;
        }
    }
}

void NiDevImageConverter::ConvertBGRA16ToRGBA16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int uiDestSize, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    ConvertRGBA16ToBGRA16(uiWidth, uiHeight, uiDestSize, pucDest, pkSrcPal,
        kDestBits, pucSrc, kSrcBits);
}

void NiDevImageConverter::ConvertPAL4To24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;

    unsigned char* pucExpanded = NiAlloc2(unsigned char, uiHeight * uiWidth,
        NiMemHint::TEXTURE);
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    if (uiHeight == uiWidth && uiHeight == 1)
    {
        *pucExpanded = pucSrc[0] >> 4;
    }
    else
    {
        for (i = 0; i < uiHeight * (uiWidth >> 1); i++)
        {
            *pucExpanded++ = pucSrc[i] >> 4;
            *pucExpanded++ = pucSrc[i] & 0x0f;
        }
    }

    pucExpanded = pucStart;

    if (kDestBits.m_uiRM == 0x000000ff)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;

                pucExpanded++;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x00ff0000)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;

                pucExpanded++;
            }
        }
    }

    NiFree(pucStart);
}

void NiDevImageConverter::ConvertPAL4To32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned char* pucExpanded = NiAlloc2(unsigned char, uiHeight * uiWidth,
        NiMemHint::TEXTURE);
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    if (uiHeight == uiWidth && uiHeight == 1)
    {
        *pucExpanded = pucSrc[0] >> 4;
    }
    else
    {
        for (i = 0; i < uiHeight * (uiWidth >> 1); i++)
        {
            *pucExpanded++ = pucSrc[i] >> 4;
            *pucExpanded++ = pucSrc[i] & 0x0f;
        }
    }

    pucExpanded = pucStart;

    unsigned long aulLut[16];
    for (i = 0; i < 16; i++)
    {
        aulLut[i] = (unsigned long)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(255, kDestBits, A));
    }

    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(puiDW++) = aulLut[*(pucExpanded++)];
    }

    NiFree(pucStart);
}

void NiDevImageConverter::ConvertPALA4To24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;

    unsigned char* pucExpanded = NiAlloc2(unsigned char, uiHeight * uiWidth,
        NiMemHint::TEXTURE);
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    for (i = 0; i < uiHeight * (uiWidth >> 1); i++)
    {
        *pucExpanded++ = pucSrc[i] >> 4;
        *pucExpanded++ = pucSrc[i] & 0x0f;
    }

    pucExpanded = pucStart;

    bool bIsLittleEndian = NiSystemDesc::GetSystemDesc().IsLittleEndian();

    if ((bIsLittleEndian && kDestBits.m_uiRM == 0x000000FF) ||
        (!bIsLittleEndian && kDestBits.m_uiRM == 0x00FF0000))
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;

                pucExpanded++;
            }
        }
    }
    else if ((bIsLittleEndian && kDestBits.m_uiRM == 0x00FF0000) ||
        (!bIsLittleEndian && kDestBits.m_uiRM == 0x000000FF))
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucExpanded].m_ucBlue;
                *(pucDest++) = pkPal[*pucExpanded].m_ucGreen;
                *(pucDest++) = pkPal[*pucExpanded].m_ucRed;

                pucExpanded++;
            }
        }
    }

    NiFree(pucStart);
}

void NiDevImageConverter::ConvertPALA4To32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned char* pucExpanded = NiAlloc2(unsigned char, uiHeight * uiWidth,
        NiMemHint::TEXTURE);
    unsigned char* pucStart = pucExpanded;

    unsigned int i;

    if (!(uiWidth & 0x1))
    {
        for (i = 0; i < uiHeight * (uiWidth >> 1); i++)
        {
            *pucExpanded++ = pucSrc[i] >> 4;
            *pucExpanded++ = pucSrc[i] & 0x0f;
        }

        pucExpanded = pucStart;

        unsigned long aulLut[16];
        for (i = 0; i < 16; i++)
        {
            aulLut[i] = (unsigned long)(
                PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
                PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
                PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
                PackPixel(pkPal[i].m_ucAlpha, kDestBits, A));
        }

        unsigned int* puiDW = (unsigned int*)pucDest;
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
                *(puiDW++) = aulLut[*(pucExpanded++)];
        }
    }
    else
    {
        for (i = 0; i < (uiHeight == 1 ? uiHeight : (uiHeight >> 1)); i++)
        {
            *pucExpanded++ = pucSrc[i] >> 4;
            if (uiHeight > 1)
                *pucExpanded++ = pucSrc[i] & 0x0f;
        }

        pucExpanded = pucStart;

        unsigned long aulLut[16];
        for (i = 0; i < 16; i++)
        {
            aulLut[i] = (unsigned long)(
                PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
                PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
                PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
                PackPixel(pkPal[i].m_ucAlpha, kDestBits, A));
        }

        unsigned int* puiDW = (unsigned int*)pucDest;
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
                *(puiDW++) = aulLut[*(pucExpanded++)];
        }
    }

    NiFree(pucStart);
}

void NiDevImageConverter::ConvertPAL8To16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned short ausLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        ausLut[i] = (unsigned short)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(255, kDestBits, A));
    }

    unsigned short* pusW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(pusW++) = ausLut[*(pucSrc++)];
    }
}

void NiDevImageConverter::ConvertPAL8To24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;

    bool bIsLittleEndian = NiSystemDesc::GetSystemDesc().IsLittleEndian();

    if ((bIsLittleEndian && kDestBits.m_uiRM == 0x000000FF) ||
        (!bIsLittleEndian && kDestBits.m_uiRM == 0x00FF0000))
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;

                pucSrc++;
            }
        }
    }
    else if ((bIsLittleEndian && kDestBits.m_uiRM == 0x00FF0000) ||
        (!bIsLittleEndian && kDestBits.m_uiRM == 0x000000FF))
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;

                pucSrc++;
            }
        }
    }
}

void NiDevImageConverter::ConvertPAL8To32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned long aulLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        aulLut[i] = (unsigned long)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(255, kDestBits, A));
    }

    unsigned int* puiDW = (unsigned int*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(puiDW++) = aulLut[*(pucSrc++)];
    }
}

void NiDevImageConverter::ConvertPALA8To16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned short ausLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        ausLut[i] = (unsigned short)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(pkPal[i].m_ucAlpha, kDestBits, A));
    }

    unsigned short* pusW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(pusW++) = ausLut[*(pucSrc++)];
    }
}

void NiDevImageConverter::ConvertPALA8To24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    if (kDestBits.m_uiGM != 0x0000ff00)
        return;

    if (kDestBits.m_uiRM == 0x000000ff)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;

                pucSrc++;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x00ff0000)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = pkPal[*pucSrc].m_ucBlue;
                *(pucDest++) = pkPal[*pucSrc].m_ucGreen;
                *(pucDest++) = pkPal[*pucSrc].m_ucRed;

                pucSrc++;
            }
        }
    }
}

void NiDevImageConverter::ConvertPALA8To32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette* pkSrcPal, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    const NiPalette::PaletteEntry* pkPal = pkSrcPal->GetEntries();

    unsigned long aulLut[256];
    for (unsigned int i = 0; i < 256; i++)
    {
        aulLut[i] = (unsigned long)(
            PackPixel(pkPal[i].m_ucRed, kDestBits, R) |
            PackPixel(pkPal[i].m_ucGreen, kDestBits, G) |
            PackPixel(pkPal[i].m_ucBlue, kDestBits, B) |
            PackPixel(pkPal[i].m_ucAlpha, kDestBits, A));
    }

    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
            *(puiDW++) = aulLut[*(pucSrc++)];
    }
}

void NiDevImageConverter::ConvertRGB24To16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    unsigned short* pusW = (unsigned short*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(0xff, kDestBits, A));

            pusW++;
        }
    }
}

void NiDevImageConverter::ConvertRGB24ToBGR565_BE(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits&,
    const unsigned char* pucSrc, const PixelBits&)
{
    unsigned short* pusW = (unsigned short*)pucDest;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);

            *pusW = ((unsigned short)(ucR & 0xf8) << 8) |
                ((unsigned short)(ucG & 0xfc) << 3) |
                ((unsigned short)(ucB & 0xf8) >> 3);

            if (NiSystemDesc::GetSystemDesc().IsLittleEndian())
            {
                NiEndian::Swap16(reinterpret_cast<char*>(pusW));
            }
            pusW++;
        }
    }
}

void NiDevImageConverter::ConvertRGB24To24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int uiDestSize, unsigned char* pucDest,
    const NiPalette*, const PixelBits& kDestBits,
    const unsigned char* pucSrc, const PixelBits&)
{
    if (kDestBits.m_uiGM != 0x00ff00)
        return;

    if (kDestBits.m_uiRM == 0x00ff0000)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc + 2);
                *(pucDest++) = *(pucSrc + 1);
                *(pucDest++) = *pucSrc;

                pucSrc += 3;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x000000ff)
    {
        NiMemcpy(pucDest, uiDestSize, pucSrc, 3 * uiWidth * uiHeight);
    }
}

void NiDevImageConverter::ConvertRGB24To32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits& kDestBits, const unsigned char* pucSrc,
    const PixelBits&)
{
    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);

            *puiDW = (unsigned int)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(255, kDestBits, A));

            puiDW++;
        }
    }
}

void NiDevImageConverter::ConvertRGBA32To16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits& kDestBits, const unsigned char* pucSrc,
    const PixelBits&)
{
    unsigned short* pusW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucR = *(pucSrc++);
            unsigned char ucG = *(pucSrc++);
            unsigned char ucB = *(pucSrc++);
            unsigned char ucA = *(pucSrc++);

            *pusW = (unsigned short)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(ucA, kDestBits, A));

            pusW++;
        }
    }
}

void NiDevImageConverter::ConvertRGBA32To24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits& kDestBits, const unsigned char* pucSrc,
    const PixelBits&)
{
    if (kDestBits.m_uiGM != 0x0000ff00)
        return;

    if (kDestBits.m_uiRM == 0x00ff0000)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc + 2);
                *(pucDest++) = *(pucSrc + 1);
                *(pucDest++) = *pucSrc;
                pucSrc += 4;
            }
        }
    }
    else if (kDestBits.m_uiRM == 0x000000ff)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                pucSrc++;
            }
        }
    }
}

void NiDevImageConverter::ConvertRGBA32To32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits& kDestBits, const unsigned char* pucSrc,
    const PixelBits& kSrcBits)
{
    unsigned int* puiDW = (unsigned int*)pucDest;
    unsigned int* puiSW = (unsigned int*)pucSrc;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned int uiRGBA = *puiSW++;
            unsigned char ucR = UnpackPixelDirect(uiRGBA, kSrcBits, R);
            unsigned char ucG = UnpackPixelDirect(uiRGBA, kSrcBits, G);
            unsigned char ucB = UnpackPixelDirect(uiRGBA, kSrcBits, B);
            unsigned char ucA = UnpackPixelDirect(uiRGBA, kSrcBits, A);

            *puiDW++ = (unsigned int)(
                PackPixel(ucR, kDestBits, R) |
                PackPixel(ucG, kDestBits, G) |
                PackPixel(ucB, kDestBits, B) |
                PackPixel(ucA, kDestBits, A));
        }
    }
}

void NiDevImageConverter::Convert16ToRGB24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits&, const unsigned char* pucSrc,
    const PixelBits& kSrcBits)
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, B);

            pusSrc++;
        }
    }
}

void NiDevImageConverter::Convert16AlphaToRGBA32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits&, const unsigned char* pucSrc,
    const PixelBits& kSrcBits)
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, B);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, A);

            pusSrc++;
        }
    }
}

void NiDevImageConverter::Convert16NoAlphaToRGBA32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits&, const unsigned char* pucSrc,
    const PixelBits& kSrcBits)
{
    const unsigned short* pusSrc = (const unsigned short*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(pusSrc, kSrcBits, B);
            *(pucDest++) = 255;

            pusSrc++;
        }
    }
}

void NiDevImageConverter::Convert24ToRGB24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int uiDestSize, unsigned char* pucDest,
    const NiPalette*, const PixelBits&,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    if (kSrcBits.m_uiGM != 0x00ff00)
        return;

    if (kSrcBits.m_uiRM == 0x00ff0000)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc + 2);
                *(pucDest++) = *(pucSrc + 1);
                *(pucDest++) = *pucSrc;

                pucSrc += 3;
            }
        }
    }
    else if (kSrcBits.m_uiRM == 0x000000ff)
    {
        NiMemcpy(pucDest, uiDestSize, pucSrc, 3 * uiWidth * uiHeight);
    }
}

void NiDevImageConverter::Convert24ToRGBA32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits&,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    if (kSrcBits.m_uiGM != 0x0000ff00)
        return;

    if (kSrcBits.m_uiRM == 0x00ff0000)
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc + 2);
                *(pucDest++) = *(pucSrc + 1);
                *(pucDest++) = *pucSrc;
                *(pucDest++) = 255;

                pucSrc += 3;
            }
        }
    }
    else
    {
        for (unsigned int y = 0; y < uiHeight; y++)
        {
            for (unsigned int x = 0; x < uiWidth; x++)
            {
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = *(pucSrc++);
                *(pucDest++) = 255;
            }
        }
    }
}

void NiDevImageConverter::Convert32ToRGB24(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits&,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned int* puiSrc = (const unsigned int*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, B);

            puiSrc++;
        }
    }
}

void NiDevImageConverter::Convert32AlphaToRGBA32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits&,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned int* puiSrc = (const unsigned int*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, B);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, A);

            puiSrc++;
        }
    }
}

void NiDevImageConverter::Convert32NoAlphaToRGBA32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int, unsigned char* pucDest,
    const NiPalette*, const PixelBits&,
    const unsigned char* pucSrc, const PixelBits& kSrcBits)
{
    const unsigned int* puiSrc = (const unsigned int*)pucSrc;

    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, R);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, G);
            *(pucDest++) = UnpackPixel(puiSrc, kSrcBits, B);
            *(pucDest++) = 255;

            puiSrc++;
        }
    }
}

void NiDevImageConverter::ConvertBUMPLUMA32To32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits& kDestBits, const unsigned char* pucSrc,
    const PixelBits&)
{
    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucU = *(pucSrc++);
            unsigned char ucV = *(pucSrc++);
            unsigned char ucL = *(pucSrc++);
            pucSrc++;

            *puiDW = (unsigned int)(
                PackPixel(ucU, kDestBits, R) |
                PackPixel(ucV, kDestBits, G) |
                PackPixel(ucL, kDestBits, A));

            puiDW++;
        }
    }
}

void NiDevImageConverter::ConvertBUMPLUMA32To16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits& kDestBits, const unsigned char* pucSrc,
    const PixelBits&)
{
    unsigned short* puiW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucU = *(pucSrc++);
            unsigned char ucV = *(pucSrc++);
            unsigned char ucL = *(pucSrc++);
            pucSrc++;

            *puiW = (unsigned short)(
                PackPixel(ucU, kDestBits, R) |
                PackPixel(ucV, kDestBits, G) |
                PackPixel(ucL, kDestBits, A));

            puiW++;
        }
    }
}

void NiDevImageConverter::ConvertBUMP16To32(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits& kDestBits, const unsigned char* pucSrc,
    const PixelBits&)
{
    unsigned int* puiDW = (unsigned int*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucU = *(pucSrc++);
            unsigned char ucV = *(pucSrc++);

            *puiDW = (unsigned int)(
                PackPixel(ucU, kDestBits, R) |
                PackPixel(ucV, kDestBits, G) |
                PackPixel(0xffffffff, kDestBits, A));

            puiDW++;
        }
    }
}

void NiDevImageConverter::ConvertBUMP16To16(unsigned int uiWidth,
    unsigned int uiHeight, unsigned int,
    unsigned char* pucDest, const NiPalette*,
    const PixelBits& kDestBits, const unsigned char* pucSrc,
    const PixelBits&)
{
    unsigned short* puiW = (unsigned short*)pucDest;
    for (unsigned int y = 0; y < uiHeight; y++)
    {
        for (unsigned int x = 0; x < uiWidth; x++)
        {
            unsigned char ucU = *(pucSrc++);
            unsigned char ucV = *(pucSrc++);

            *puiW = (unsigned short)(
                PackPixel(ucU, kDestBits, R) |
                PackPixel(ucV, kDestBits, G) |
                PackPixel(0xffffffff, kDestBits, A));

            puiW++;
        }
    }
}
