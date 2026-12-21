extern "C" {
typedef unsigned int size_t;
}

class NiBinaryStream {};
class NiFile : public NiBinaryStream {};
void NiStreamLoadBinary(NiBinaryStream& kStream, unsigned char* pucValue, unsigned int uiNumEls);

class NiSystemDesc
{
public:
    static NiSystemDesc* ms_pkSystemDesc;
    static inline const NiSystemDesc& GetSystemDesc() { return *ms_pkSystemDesc; }
    inline bool IsLittleEndian() const { return false; }
};

class NiEndian
{
public:
    static inline void Swap32(char* pcValue, unsigned int uiCount = 1)
    {
        for (unsigned int i = 0; i < uiCount; i++, pcValue += 4)
        {
            char cTemp = pcValue[0];
            pcValue[0] = pcValue[3];
            pcValue[3] = cTemp;
            cTemp = pcValue[1];
            pcValue[1] = pcValue[2];
            pcValue[2] = cTemp;
        }
    }
};

class NiPixelFormat
{
public:
    enum Format
    {
        FORMAT_RGB = 0,
        FORMAT_RGBA,
        FORMAT_PAL,
        FORMAT_PALALPHA,
        FORMAT_DXT1,
        FORMAT_DXT3,
        FORMAT_DXT5,
        FORMAT_RGB24NONINTERLEAVED,
        FORMAT_BUMP,
        FORMAT_BUMPLUMA,
        FORMAT_RENDERERSPECIFIC,
        FORMAT_ONE_CHANNEL,
        FORMAT_TWO_CHANNEL,
        FORMAT_THREE_CHANNEL,
        FORMAT_FOUR_CHANNEL,
        FORMAT_DEPTH_STENCIL,
        FORMAT_UNKNOWN,
        FORMAT_BUMPLUMA_WII,
        FORMAT_MAX
    };

    enum Component
    {
        COMP_RED = 0,
        COMP_GREEN,
        COMP_BLUE,
        COMP_ALPHA,
        COMP_COMPRESSED,
        COMP_OFFSET_U,
        COMP_OFFSET_V,
        COMP_OFFSET_W,
        COMP_OFFSET_Q,
        COMP_LUMA,
        COMP_HEIGHT,
        COMP_VECTOR_X,
        COMP_VECTOR_Y,
        COMP_VECTOR_Z,
        COMP_PADDING,
        COMP_INTENSITY,
        COMP_INDEX,
        COMP_DEPTH,
        COMP_STENCIL,
        COMP_EMPTY,
        COMP_MAX,
        NUM_COMPS = 4
    };

    enum Representation
    {
        REP_NORM_INT = 0,
        REP_HALF,
        REP_FLOAT,
        REP_INDEX,
        REP_COMPRESSED,
        REP_UNKNOWN,
        REP_INT,
        REP_MAX
    };

    enum Tiling
    {
        TILE_NONE = 0,
        TILE_XENON = 1,
        TILE_WII = 2,
        TILE_NV_SWIZZLED = 3,
        TILE_MAX
    };

    static const unsigned int INVALID_RENDERER_HINT = 0xFFFFFFFF;

    Format GetFormat() const;
    inline unsigned char GetBitsPerPixel() const { return m_ucBitsPerPixel; }
    inline bool GetLittleEndian() const { return (m_uFlags & ENDIAN_MASK) != 0; }

    inline unsigned int GetMask(Component eComp) const;
    inline unsigned char GetBits(Component eComp) const;
    inline unsigned char GetShift(Component eComp) const;

    inline bool operator!=(const NiPixelFormat& kOther) const
    {
        if (kOther.m_eFormat != m_eFormat ||
            kOther.m_uFlags != m_uFlags ||
            kOther.m_eTiling != m_eTiling ||
            kOther.m_ucBitsPerPixel != m_ucBitsPerPixel)
        {
            return true;
        }

        if (kOther.m_uiRendererHint != m_uiRendererHint &&
            m_uiRendererHint != INVALID_RENDERER_HINT &&
            kOther.m_uiRendererHint != INVALID_RENDERER_HINT)
        {
            return true;
        }

        for (int i = 0; i < NUM_COMPS; i++)
        {
            if (kOther.m_akComponents[i].m_eComponent !=
                m_akComponents[i].m_eComponent ||
                kOther.m_akComponents[i].m_eRepresentation !=
                m_akComponents[i].m_eRepresentation ||
                kOther.m_akComponents[i].m_ucBitsPerComponent !=
                m_akComponents[i].m_ucBitsPerComponent ||
                kOther.m_akComponents[i].m_bSigned !=
                m_akComponents[i].m_bSigned)
            {
                return true;
            }
        }
        return false;
    }

protected:
    enum
    {
        ENDIAN_MASK = 0x01
    };

    unsigned char m_uFlags;
    unsigned char m_ucBitsPerPixel;
    bool m_bSRGBSpace;
    Format m_eFormat;
    Tiling m_eTiling;
    unsigned int m_uiRendererHint;
    unsigned int m_uiExtraData;

    class NiComponentSpec
    {
    public:
        Component m_eComponent;
        Representation m_eRepresentation;
        unsigned char m_ucBitsPerComponent;
        bool m_bSigned;
    };

    NiComponentSpec m_akComponents[NUM_COMPS];
};

inline unsigned int NiPixelFormat::GetMask(Component eComp) const
{
    unsigned int uiShift = 0;
    for (unsigned int ui = 0; ui < NUM_COMPS; ui++)
    {
        if (m_akComponents[ui].m_eComponent == eComp)
        {
            unsigned int uiMask = 0;
            unsigned char ucBPC = m_akComponents[ui].m_ucBitsPerComponent - 1;
            if (m_akComponents[ui].m_ucBitsPerComponent == 0)
                return 0;

            while (ucBPC != 0)
            {
                uiMask += 1 << ucBPC;
                ucBPC--;
            }
            uiMask += 1;
            uiMask = uiMask << uiShift;

            if (GetLittleEndian() !=
                NiSystemDesc::GetSystemDesc().IsLittleEndian())
            {
                NiEndian::Swap32((char*)&uiMask);
                uiMask = uiMask >> (32 - m_ucBitsPerPixel);
            }
            return uiMask;
        }
        else
        {
            uiShift += m_akComponents[ui].m_ucBitsPerComponent;
        }
    }

    return 0;
}

inline unsigned char NiPixelFormat::GetBits(Component eComp) const
{
    for (unsigned int ui = 0; ui < NUM_COMPS; ui++)
    {
        if (m_akComponents[ui].m_eComponent == eComp)
        {
            return m_akComponents[ui].m_ucBitsPerComponent;
        }
    }

    return 0;
}

inline unsigned char NiPixelFormat::GetShift(Component eComp) const
{
    unsigned char ucShift = 0;
    for (unsigned int ui = 0; ui < NUM_COMPS; ui++)
    {
        if (m_akComponents[ui].m_eComponent == eComp)
        {
            if (GetLittleEndian() !=
                NiSystemDesc::GetSystemDesc().IsLittleEndian())
            {
                if (GetBitsPerPixel() == 16)
                {
                    ucShift = ucShift + (ucShift < 8 ? 8 : -8);
                }
                else
                {
                    ucShift = ucShift + m_akComponents[ui].m_ucBitsPerComponent;
                    ucShift = m_ucBitsPerPixel - ucShift;
                }

                return ucShift;
            }
            else
            {
                return ucShift;
            }
        }
        else
        {
            ucShift = ucShift + m_akComponents[ui].m_ucBitsPerComponent;
        }
    }

    return 0;
}

class NiObject
{
public:
    virtual ~NiObject();
    unsigned int m_uiRefCount;
};

class NiPixelData : public NiObject
{
public:
    NiPixelFormat m_kPixelFormat;
    void* m_spPalette;
    unsigned char* m_pucPixels;
    unsigned int* m_puiWidth;
    unsigned int* m_puiHeight;
    unsigned int* m_puiOffsetInBytes;
    unsigned int m_uiMipmapLevels;
    unsigned int m_uiPixelStride;
    unsigned int m_uiRevID;
    unsigned int m_uiFaces;

    inline unsigned int GetWidth(unsigned int uiMipmapLevel = 0,
        unsigned int uiFace = 0) const
    {
        return m_puiWidth[uiMipmapLevel];
    }

    inline unsigned int GetHeight(unsigned int uiMipmapLevel = 0,
        unsigned int uiFace = 0) const
    {
        return m_puiHeight[uiMipmapLevel];
    }

    inline size_t GetSizeInBytes(unsigned int uiMipmapLevel = 0,
        unsigned int uiFace = 0) const
    {
        return m_puiOffsetInBytes[uiMipmapLevel + 1] -
            m_puiOffsetInBytes[uiMipmapLevel];
    }

    inline unsigned char* GetPixels(unsigned int uiMipmapLevel = 0,
        unsigned int uiFace = 0)
    {
        return m_pucPixels + uiFace * m_puiOffsetInBytes[m_uiMipmapLevels] +
            m_puiOffsetInBytes[uiMipmapLevel];
    }
};

class NiDevImageConverter
{
public:
    class PixelBits
    {
    public:
        inline PixelBits() {}
        inline PixelBits(const NiPixelFormat& kFmt)
        {
            if (kFmt.GetFormat() == NiPixelFormat::FORMAT_BUMP ||
                kFmt.GetFormat() == NiPixelFormat::FORMAT_BUMPLUMA)
            {
                m_uiRM = kFmt.GetMask(NiPixelFormat::COMP_OFFSET_U);
                m_ucRS = kFmt.GetShift(NiPixelFormat::COMP_OFFSET_U);
                m_ucRQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_OFFSET_U);
                m_uiGM = kFmt.GetMask(NiPixelFormat::COMP_OFFSET_V);
                m_ucGS = kFmt.GetShift(NiPixelFormat::COMP_OFFSET_V);
                m_ucGQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_OFFSET_V);
                m_uiBM = kFmt.GetMask(NiPixelFormat::COMP_LUMA);
                m_ucBS = kFmt.GetShift(NiPixelFormat::COMP_LUMA);
                m_ucBQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_LUMA);
                m_uiAM = kFmt.GetMask(NiPixelFormat::COMP_HEIGHT);
                m_ucAS = kFmt.GetShift(NiPixelFormat::COMP_HEIGHT);
                m_ucAQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_HEIGHT);
            }
            else
            {
                m_uiRM = kFmt.GetMask(NiPixelFormat::COMP_RED);
                m_ucRS = kFmt.GetShift(NiPixelFormat::COMP_RED);
                m_ucRQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_RED);
                m_uiGM = kFmt.GetMask(NiPixelFormat::COMP_GREEN);
                m_ucGS = kFmt.GetShift(NiPixelFormat::COMP_GREEN);
                m_ucGQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_GREEN);
                m_uiBM = kFmt.GetMask(NiPixelFormat::COMP_BLUE);
                m_ucBS = kFmt.GetShift(NiPixelFormat::COMP_BLUE);
                m_ucBQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_BLUE);
                m_uiAM = kFmt.GetMask(NiPixelFormat::COMP_ALPHA);
                m_ucAS = kFmt.GetShift(NiPixelFormat::COMP_ALPHA);
                m_ucAQ = 8 - kFmt.GetBits(NiPixelFormat::COMP_ALPHA);
            }
        }
        unsigned int m_uiRM, m_uiGM, m_uiBM, m_uiAM;
        unsigned char m_ucRS, m_ucGS, m_ucBS, m_ucAS;
        unsigned char m_ucRQ, m_ucGQ, m_ucBQ, m_ucAQ;
    };
};

class NiDDSReader
{
protected:
    bool ValidateRGBABitmasks(unsigned int uiRedMask,
        unsigned int uiGreenMask, unsigned int uiBlueMask,
        unsigned int uiAlphaMask, unsigned int uiBitsPerPixel);

    static void Read24Bit(NiFile& kIst, NiPixelData* pkDest,
        NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt,
        unsigned int uiMipMapIdx, unsigned int uiFaceIdx);
};

bool NiDDSReader::ValidateRGBABitmasks(unsigned int,
    unsigned int, unsigned int,
    unsigned int, unsigned int uiBitsPerPixel)
{
    switch (uiBitsPerPixel)
    {
        case 32:
        case 24:
        case 16:
            {
                return true;
            }
    };

    return false;
}

void NiDDSReader::Read24Bit(NiFile& kIst, NiPixelData* pkDest,
    NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt, unsigned int uiMipMapIdx,
    unsigned int uiFaceIdx)
{
    unsigned char* pucDest = pkDest->GetPixels(uiMipMapIdx, uiFaceIdx);
    unsigned int uiSize = (unsigned int)(pkDest->GetSizeInBytes(uiMipMapIdx, uiFaceIdx));

    NiStreamLoadBinary(kIst, pucDest, uiSize);

    NiDevImageConverter::PixelBits kSrcBits(kSrcFmt);

    unsigned int uiWidth = pkDest->GetWidth(uiMipMapIdx, uiFaceIdx);
    unsigned int uiHeight = pkDest->GetHeight(uiMipMapIdx, uiFaceIdx);
    if (kSrcFmt != kDestFmt)
    {
        if (kSrcBits.m_uiRM == 0x00ff0000)
        {
            const unsigned char* pucSrc = pucDest;
            for (unsigned int y = 0; y < uiHeight; y++)
            {
                for (unsigned int x = 0; x < uiWidth; x++)
                {
                    unsigned char ucR = *(pucSrc + 2);
                    unsigned char ucG = *(pucSrc + 1);
                    unsigned char ucB = *pucSrc;
                    *(pucDest++) = ucR;
                    *(pucDest++) = ucG;
                    *(pucDest++) = ucB;

                    pucSrc += 3;
                }
            }
        }
    }
}
