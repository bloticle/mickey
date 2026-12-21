extern "C" {
typedef unsigned int size_t;
void* memcpy(void*, const void*, size_t);
}

inline int NiMemcpy(void* pvDest, const void* pvSrc, size_t stCount)
{
    memcpy(pvDest, pvSrc, stCount);
    return 0;
}

class NiTextureCodec
{
public:
protected:
    enum
    {
        DEST_PIXEL_STRIDE = 4
    };

    void DecodeT3AlphaBlock(unsigned char* pucAlphas);
    void DecodeT5AlphaBlock(unsigned char* pucAlphas);
    void DecodeColorBlock(unsigned char* pucColors);
    void DecodeColorAlphaBlock(unsigned char* pucDest);

    void DecodeBlock(unsigned char* pucDest, unsigned int uiCols,
        unsigned int uiRows);

    void (NiTextureCodec::*m_pfnAlphaBlockDecoder)(unsigned char* pucDest);
    void (NiTextureCodec::*m_pfnColorBlockDecoder)(unsigned char* pucDest);

    const unsigned char* m_pucSrcPtr;

    unsigned int m_uiDestRowStride;

    unsigned char m_aaucExplicitAlphaLookup[256][2];
};

void NiTextureCodec::DecodeT3AlphaBlock(unsigned char* pucAlphas)
{
    for (unsigned int i = 0; i < 8; i++)
    {
        *pucAlphas = m_aaucExplicitAlphaLookup[*m_pucSrcPtr][0];
        pucAlphas += DEST_PIXEL_STRIDE;
        *pucAlphas = m_aaucExplicitAlphaLookup[*m_pucSrcPtr][1];
        pucAlphas += DEST_PIXEL_STRIDE;
        m_pucSrcPtr++;
    }
}

void NiTextureCodec::DecodeT5AlphaBlock(unsigned char* pucAlphas)
{
    unsigned char aucAlphaTable[8];

    unsigned int uiA0 = aucAlphaTable[0] = *(m_pucSrcPtr++);
    unsigned int uiA1 = aucAlphaTable[1] = *(m_pucSrcPtr++);

    if (uiA0 > uiA1)
    {
        aucAlphaTable[2] = (unsigned char)((uiA0 * 6 + uiA1) / 7);
        aucAlphaTable[3] = (unsigned char)((uiA0 * 5 + uiA1 * 2) / 7);
        aucAlphaTable[4] = (unsigned char)((uiA0 * 4 + uiA1 * 3) / 7);
        aucAlphaTable[5] = (unsigned char)((uiA0 * 3 + uiA1 * 4) / 7);
        aucAlphaTable[6] = (unsigned char)((uiA0 * 2 + uiA1 * 5) / 7);
        aucAlphaTable[7] = (unsigned char)((uiA0 + uiA1 * 6) / 7);
    }
    else
    {
        aucAlphaTable[2] = (unsigned char)((uiA0 * 4 + uiA1) / 5);
        aucAlphaTable[3] = (unsigned char)((uiA0 * 3 + uiA1 * 2) / 5);
        aucAlphaTable[4] = (unsigned char)((uiA0 * 2 + uiA1 * 3) / 5);
        aucAlphaTable[5] = (unsigned char)((uiA0 + uiA1 * 4) / 5);

        aucAlphaTable[6] = 0;
        aucAlphaTable[7] = 255;
    }

    for (unsigned int i = 0; i < 2; i++)
    {
        *pucAlphas = aucAlphaTable[m_pucSrcPtr[0] & 0x7];
        pucAlphas += DEST_PIXEL_STRIDE;
        *pucAlphas = aucAlphaTable[(m_pucSrcPtr[0] >> 3) & 0x7];
        pucAlphas += DEST_PIXEL_STRIDE;
        *pucAlphas = aucAlphaTable[((m_pucSrcPtr[0] >> 6) & 0x3)
            + ((m_pucSrcPtr[1] << 2) & 0x4)];
        pucAlphas += DEST_PIXEL_STRIDE;
        *pucAlphas = aucAlphaTable[(m_pucSrcPtr[1] >> 1) & 0x7];
        pucAlphas += DEST_PIXEL_STRIDE;
        *pucAlphas = aucAlphaTable[(m_pucSrcPtr[1] >> 4) & 0x7];
        pucAlphas += DEST_PIXEL_STRIDE;
        *pucAlphas = aucAlphaTable[((m_pucSrcPtr[1] >> 7) & 0x1)
            + ((m_pucSrcPtr[2] << 1) & 0x6)];
        pucAlphas += DEST_PIXEL_STRIDE;
        *pucAlphas = aucAlphaTable[(m_pucSrcPtr[2] >> 2) & 0x7];
        pucAlphas += DEST_PIXEL_STRIDE;
        *pucAlphas = aucAlphaTable[(m_pucSrcPtr[2] >> 5) & 0x7];
        pucAlphas += DEST_PIXEL_STRIDE;

        m_pucSrcPtr += 3;
    }
}

void NiTextureCodec::DecodeColorBlock(unsigned char* pucDest)
{
    unsigned short usColor0
        = (((unsigned short)m_pucSrcPtr[1]) << 8) + m_pucSrcPtr[0];
    m_pucSrcPtr += 2;
    unsigned short usColor1
        = (((unsigned short)m_pucSrcPtr[1]) << 8) + m_pucSrcPtr[0];
    m_pucSrcPtr += 2;

    unsigned char aaucColors[4][3];
    aaucColors[0][0] = (unsigned char)((usColor0 & 0xf800) >> 8);
    aaucColors[0][1] = (unsigned char)((usColor0 & 0x07f0) >> 3);
    aaucColors[0][2] = (unsigned char)((usColor0 & 0x001f) << 3);

    aaucColors[1][0] = (unsigned char)((usColor1 & 0xf800) >> 8);
    aaucColors[1][1] = (unsigned char)((usColor1 & 0x07f0) >> 3);
    aaucColors[1][2] = (unsigned char)((usColor1 & 0x001f) << 3);

    aaucColors[2][0] = (unsigned char)(((
        ((unsigned int)aaucColors[0][0]) << 1)
        + ((unsigned int)aaucColors[1][0])) / 3);
    aaucColors[2][1] = (unsigned char)(((
        ((unsigned int)aaucColors[0][1]) << 1)
        + ((unsigned int)aaucColors[1][1])) / 3);
    aaucColors[2][2] = (unsigned char)(((
        ((unsigned int)aaucColors[0][2]) << 1)
        + ((unsigned int)aaucColors[1][2])) / 3);

    aaucColors[3][0] = (unsigned char)(((
        ((unsigned int)aaucColors[1][0]) << 1)
        + ((unsigned int)aaucColors[0][0])) / 3);
    aaucColors[3][1] = (unsigned char)(((
        ((unsigned int)aaucColors[1][1]) << 1)
        + ((unsigned int)aaucColors[0][1])) / 3);
    aaucColors[3][2] = (unsigned char)(((
        ((unsigned int)aaucColors[1][2]) << 1)
        + ((unsigned int)aaucColors[0][2])) / 3);

    unsigned int uiBlockRow;
    for (uiBlockRow = 0; uiBlockRow < 4; uiBlockRow++)
    {
        unsigned char ucPixel = *m_pucSrcPtr;

        for (unsigned int uiBlockCol = 0; uiBlockCol < 4; uiBlockCol++)
        {
            unsigned char* pucFinalPixel = aaucColors[(ucPixel & 0x03)];
            *pucDest = *(pucFinalPixel++);
            *(pucDest + 1) = *(pucFinalPixel++);
            *(pucDest + 2) = *(pucFinalPixel++);

            pucDest += DEST_PIXEL_STRIDE;

            ucPixel >>= 2;
        }

        m_pucSrcPtr++;
    }
}

void NiTextureCodec::DecodeColorAlphaBlock(unsigned char* pucDest)
{
    unsigned short usColor0
        = (((unsigned short)m_pucSrcPtr[1]) << 8) + m_pucSrcPtr[0];
    m_pucSrcPtr += 2;
    unsigned short usColor1
        = (((unsigned short)m_pucSrcPtr[1]) << 8) + m_pucSrcPtr[0];
    m_pucSrcPtr += 2;

    unsigned char aaucColors[4][4];
    aaucColors[0][0] = (unsigned char)((usColor0 & 0xf800) >> 8);
    aaucColors[0][1] = (unsigned char)((usColor0 & 0x07f0) >> 3);
    aaucColors[0][2] = (unsigned char)((usColor0 & 0x001f) << 3);
    aaucColors[0][3] = 255;

    aaucColors[1][0] = (unsigned char)((usColor1 & 0xf800) >> 8);
    aaucColors[1][1] = (unsigned char)((usColor1 & 0x07f0) >> 3);
    aaucColors[1][2] = (unsigned char)((usColor1 & 0x001f) << 3);
    aaucColors[1][3] = 255;

    if (usColor0 > usColor1)
    {
        aaucColors[2][0] = (unsigned char)(((
            ((unsigned int)aaucColors[0][0]) << 1)
            + ((unsigned int)aaucColors[1][0])) / 3);
        aaucColors[2][1] = (unsigned char)(((
            ((unsigned int)aaucColors[0][1]) << 1)
            + ((unsigned int)aaucColors[1][1])) / 3);
        aaucColors[2][2] = (unsigned char)(((
            ((unsigned int)aaucColors[0][2]) << 1)
            + ((unsigned int)aaucColors[1][2])) / 3);
        aaucColors[2][3] = 255;

        aaucColors[3][0] = (unsigned char)(((
            ((unsigned int)aaucColors[1][0]) << 1)
            + ((unsigned int)aaucColors[0][0])) / 3);
        aaucColors[3][1] = (unsigned char)(((
            ((unsigned int)aaucColors[1][1]) << 1)
            + ((unsigned int)aaucColors[0][1])) / 3);
        aaucColors[3][2] = (unsigned char)(((
            ((unsigned int)aaucColors[1][2]) << 1)
            + ((unsigned int)aaucColors[0][2])) / 3);
        aaucColors[3][3] = 255;
    }
    else
    {
        aaucColors[2][0] = (unsigned char)((((unsigned int)aaucColors[0][0])
            + ((unsigned int)aaucColors[1][0])) >> 1);
        aaucColors[2][1] = (unsigned char)((((unsigned int)aaucColors[0][1])
            + ((unsigned int)aaucColors[1][1])) >> 1);
        aaucColors[2][2] = (unsigned char)((((unsigned int)aaucColors[0][2])
            + ((unsigned int)aaucColors[1][2])) >> 1);
        aaucColors[2][3] = 255;

        aaucColors[3][0] = aaucColors[2][0];
        aaucColors[3][1] = aaucColors[2][1];
        aaucColors[3][2] = aaucColors[2][2];
        aaucColors[3][3] = 0;
    }

    unsigned int uiBlockRow;
    for (uiBlockRow = 0; uiBlockRow < 4; uiBlockRow++)
    {
        unsigned char ucPixel = *m_pucSrcPtr;

        unsigned int uiBlockCol;
        for (uiBlockCol = 0; uiBlockCol < 4; uiBlockCol++)
        {
            unsigned char* pucFinalPixel = aaucColors[(ucPixel & 0x03)];
            *pucDest = *(pucFinalPixel++);
            *(pucDest + 1) = *(pucFinalPixel++);
            *(pucDest + 2) = *(pucFinalPixel++);
            *(pucDest + 3) = *(pucFinalPixel++);

            pucDest += DEST_PIXEL_STRIDE;

            ucPixel >>= 2;
        }

        m_pucSrcPtr++;
    }
}

void NiTextureCodec::DecodeBlock(unsigned char* pucDest, unsigned int uiCols,
    unsigned int uiRows)
{
    unsigned char aucColorBlock[DEST_PIXEL_STRIDE * 16];
    unsigned char* pucColor = aucColorBlock;

    if (m_pfnAlphaBlockDecoder)
        (this->*m_pfnAlphaBlockDecoder)(pucColor + 3);

    (this->*m_pfnColorBlockDecoder)(pucColor);

    unsigned int uiDestRowLength = uiCols * DEST_PIXEL_STRIDE;
    for (unsigned int uiBlockRow = 0; uiBlockRow < uiRows; uiBlockRow++)
    {
        NiMemcpy(pucDest, pucColor, uiDestRowLength);
        pucDest += m_uiDestRowStride;
        pucColor += (DEST_PIXEL_STRIDE << 2);
    }
}
