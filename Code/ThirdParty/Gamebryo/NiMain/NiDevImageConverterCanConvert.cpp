class NiStream;
class NiPixelFormat
{
private:
    unsigned char m_uFlags;
    void SetBit(bool bVal, unsigned char uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    bool GetBit(unsigned char uMask) const
    {
        return (m_uFlags & uMask) != 0;
    }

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

    NiPixelFormat();
    NiPixelFormat(Format eFormat,
        Component eComp, Representation eRep, unsigned char ucBPP);
    NiPixelFormat(Format eFormat,
        Component eComp0, Representation eRep0, unsigned char ucBPC0,
        Component eComp1, Representation eRep1, unsigned char ucBPC1);
    NiPixelFormat(Format eFormat,
        Component eComp0, Representation eRep0, unsigned char ucBPC0,
        Component eComp1, Representation eRep1, unsigned char ucBPC1,
        Component eComp2, Representation eRep2, unsigned char ucBPC2);
    NiPixelFormat(Format eFormat,
        Component eComp0, Representation eRep0, unsigned char ucBPC0,
        Component eComp1, Representation eRep1, unsigned char ucBPC1,
        Component eComp2, Representation eRep2, unsigned char ucBPC2,
        Component eComp3, Representation eRep3, unsigned char ucBPC3);
    NiPixelFormat(Format eFormat, unsigned char ucBPP, Tiling eTiled,
        bool bLittleEndian, unsigned int uiRendererHint,
        Component eComp0, Representation eRep0, unsigned char ucBPC0,
        bool bSigned0, Component eComp1, Representation eRep1,
        unsigned char ucBPC1, bool bSigned1, Component eComp2,
        Representation eRep2, unsigned char ucBPC2, bool bSigned2,
        Component eComp3, Representation eRep3, unsigned char ucBPC3,
        bool bSigned3);

    static NiPixelFormat CreateFromRGBAMasks(unsigned char ucBitsPerPixel,
        unsigned int uiRedMask, unsigned int uiGreenMask,
        unsigned int uiBlueMask, unsigned int uiAlphaMask);
    Format GetFormat() const;
    unsigned char GetBitsPerPixel() const;
    Tiling GetTiling() const;
    bool GetLittleEndian() const;
    bool GetCompressed() const;
    unsigned int GetMask(Component) const;
    unsigned char GetBits(Component) const;
    unsigned char GetShift(Component) const;
    inline bool operator==(const NiPixelFormat&) const;
    inline bool operator!=(const NiPixelFormat&) const;

    inline void SetFormat(Format eFormat) { m_eFormat = eFormat; }
    inline void SetBitsPerPixel(unsigned char ucBPP) { m_ucBitsPerPixel = ucBPP; }
    inline void SetRendererHint(unsigned int uiRendererHint) { m_uiRendererHint = uiRendererHint; }
    inline void SetTiling(Tiling eTiling) { m_eTiling = eTiling; }
    inline void SetLittleEndian(bool bLittleEndian) { SetBit(bLittleEndian, ENDIAN_MASK); }
    inline void SetComponent(unsigned int uiWhichComponent,
        Component eComponent, Representation eRep,
        unsigned char ucBPC, bool bSigned)
    {
        m_akComponents[uiWhichComponent].m_bSigned = bSigned;
        m_akComponents[uiWhichComponent].m_ucBitsPerComponent = ucBPC;
        m_akComponents[uiWhichComponent].m_eRepresentation = eRep;
        m_akComponents[uiWhichComponent].m_eComponent = eComponent;
    }

    const static NiPixelFormat PAL4;
    const static NiPixelFormat PALA4;
    const static NiPixelFormat PAL8;
    const static NiPixelFormat PALA8;
    const static NiPixelFormat RGB24;
    const static NiPixelFormat RGBA32;
    const static NiPixelFormat BUMP16;
    const static NiPixelFormat BUMPLUMA32;
    const static NiPixelFormat BUMPLUMA32_WII;
    const static NiPixelFormat RGBA16;
    const static NiPixelFormat BGRA16;
    const static NiPixelFormat BGRA4443;
    const static NiPixelFormat DXT1;
    const static NiPixelFormat DXT3;
    const static NiPixelFormat DXT5;
    const static NiPixelFormat R16;
    const static NiPixelFormat R32;
    const static NiPixelFormat RG32;
    const static NiPixelFormat RG64;
    const static NiPixelFormat RGBA64;
    const static NiPixelFormat RGBA128;

    const static NiPixelFormat R16_BE;
    const static NiPixelFormat R32_BE;
    const static NiPixelFormat RG32_BE;
    const static NiPixelFormat RG64_BE;
    const static NiPixelFormat RGBA64_BE;
    const static NiPixelFormat RGBA128_BE;
    const static NiPixelFormat RGBA5551_BE;
    const static NiPixelFormat BGRA5551_BE;
    const static NiPixelFormat RGBA32_BE;
    const static NiPixelFormat RGBA16_BE;
    const static NiPixelFormat BGR565_BE;
    const static NiPixelFormat BGRA4444_BE;
    const static NiPixelFormat BGRA4443_BE;

    const static NiPixelFormat I8;
    const static NiPixelFormat A8;
    const static NiPixelFormat IA88;
    const static NiPixelFormat I4;
    const static NiPixelFormat IA44;
    const static NiPixelFormat BGR233;
    const static NiPixelFormat BGRA2338;
    const static NiPixelFormat RGB555;
    const static NiPixelFormat BGR555;
    const static NiPixelFormat BGR565;
    const static NiPixelFormat RGBA5551;
    const static NiPixelFormat BGRA5551;
    const static NiPixelFormat BGRX5551;
    const static NiPixelFormat BGRA4444;
    const static NiPixelFormat BGRX4444;
    const static NiPixelFormat RGBA1010102;
    const static NiPixelFormat BGRA1010102;
    const static NiPixelFormat RGBA1010102F;
    const static NiPixelFormat GR1616;
    const static NiPixelFormat BGR888;
    const static NiPixelFormat BGRA8888;
    const static NiPixelFormat BGRX8888;
    const static NiPixelFormat RGBX8888;
    const static NiPixelFormat ARGB8888;
    const static NiPixelFormat BUMPLUMA556;
    const static NiPixelFormat PA88;
    const static NiPixelFormat L8;
    const static NiPixelFormat L16;
    const static NiPixelFormat LA88;
    const static NiPixelFormat LA44;
    const static NiPixelFormat BUMPWQ8888;
    const static NiPixelFormat BUMP1616;
    const static NiPixelFormat BUMPW101111;
    const static NiPixelFormat BUMPLUMAX8888;
    const static NiPixelFormat BUMPWA1010102;
    const static NiPixelFormat RENDERERSPECIFICCOMPRESSED;
    const static NiPixelFormat RENDERERSPECIFIC16;
    const static NiPixelFormat RENDERERSPECIFIC32;
    const static NiPixelFormat RENDERERSPECIFIC64;

    const static NiPixelFormat DEPTH8;
    const static NiPixelFormat DEPTH16;
    const static NiPixelFormat DEPTH32;
    const static NiPixelFormat STENCILDEPTH115;
    const static NiPixelFormat STENCILDEPTH824;
    const static NiPixelFormat STENCILDEPTH824FLOAT;
    const static NiPixelFormat XDEPTH824;
    const static NiPixelFormat STENCILXDEPTH4424;

    void LoadBinary(NiStream& kStream);
    void SaveBinary(NiStream& kStream);

    enum EComparisonAxes
    {
        CMP_BASIC = (1 << 0),
        CMP_SRGB = (1 << 1),
        CMP_ENDIAN = (1 << 2),
        CMP_TILING = (1 << 3),
        CMP_RENDERER_HINT = (1 << 4),
        CMP_FORMAT = (1 << 5),
        CMP_DONTCARE_ENDIAN = ~CMP_ENDIAN,
        CMP_DONTCARE_TILING = ~CMP_TILING
    };

    bool FunctionallyIdentical(const NiPixelFormat& kOther,
        unsigned int uiComparisonMode) const;

protected:
    enum
    {
        ENDIAN_MASK = 0x01
    };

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

    void InitPixelFormat(Format eFormat, unsigned char ucBPP, Tiling eTiled,
        bool bLittleEndian, unsigned int uiRendererHint, bool bSRGBSpace,
        Component eComp0, Representation eRep0, unsigned char ucBPC0,
        bool bSigned0, Component eComp1, Representation eRep1,
        unsigned char ucBPC1, bool bSigned1, Component eComp2,
        Representation eRep2, unsigned char ucBPC2, bool bSigned2,
        Component eComp3, Representation eRep3, unsigned char ucBPC3,
        bool bSigned3);

    void ConvertOldPixelFormat(Format eFormat, unsigned char ucBPP,
        unsigned int auiColorMasks[4]);

    static unsigned int CalcMaskSize(unsigned int uiMask);
};

inline NiPixelFormat::Format NiPixelFormat::GetFormat() const { return m_eFormat; }
inline unsigned char NiPixelFormat::GetBitsPerPixel() const { return m_ucBitsPerPixel; }
inline NiPixelFormat::Tiling NiPixelFormat::GetTiling() const { return m_eTiling; }
inline bool NiPixelFormat::GetLittleEndian() const { return GetBit(ENDIAN_MASK); }
inline bool NiPixelFormat::GetCompressed() const { return ((m_eFormat >= FORMAT_DXT1) && (m_eFormat <= FORMAT_DXT5)); }
inline unsigned int NiPixelFormat::GetMask(Component eComp) const {
    unsigned int shift=0;
    for (unsigned int ui=0; ui<NUM_COMPS; ui++) { if (m_akComponents[ui].m_eComponent == eComp) { unsigned int mask=0; unsigned char bits=m_akComponents[ui].m_ucBitsPerComponent-1; if (m_akComponents[ui].m_ucBitsPerComponent==0) return 0; while(bits != 0) { mask += 1 << bits; bits--; } mask += 1; return mask << shift; } else shift += m_akComponents[ui].m_ucBitsPerComponent; } return 0;
}
inline unsigned char NiPixelFormat::GetBits(Component eComp) const { for (unsigned int ui=0; ui<NUM_COMPS; ui++) if (m_akComponents[ui].m_eComponent == eComp) return m_akComponents[ui].m_ucBitsPerComponent; return 0; }
inline unsigned char NiPixelFormat::GetShift(Component eComp) const { unsigned char shift=0; for (unsigned int ui=0; ui<NUM_COMPS; ui++) { if (m_akComponents[ui].m_eComponent == eComp) return shift; shift += m_akComponents[ui].m_ucBitsPerComponent; } return 0; }
inline bool NiPixelFormat::operator==(const NiPixelFormat& kOther) const { if (kOther.m_eFormat != m_eFormat || kOther.m_uFlags != m_uFlags || kOther.m_eTiling != m_eTiling || kOther.m_ucBitsPerPixel != m_ucBitsPerPixel) return false; if (kOther.m_uiRendererHint != m_uiRendererHint && m_uiRendererHint != INVALID_RENDERER_HINT && kOther.m_uiRendererHint != INVALID_RENDERER_HINT) return false; for (int i=0;i<NUM_COMPS;i++) if (kOther.m_akComponents[i].m_eComponent != m_akComponents[i].m_eComponent || kOther.m_akComponents[i].m_eRepresentation != m_akComponents[i].m_eRepresentation || kOther.m_akComponents[i].m_ucBitsPerComponent != m_akComponents[i].m_ucBitsPerComponent || kOther.m_akComponents[i].m_bSigned != m_akComponents[i].m_bSigned) return false; return true; }
inline bool NiPixelFormat::operator!=(const NiPixelFormat& kOther) const {
    if (kOther.m_eFormat != m_eFormat ||
        kOther.m_uFlags != m_uFlags ||
        kOther.m_eTiling != m_eTiling ||
        kOther.m_ucBitsPerPixel != m_ucBitsPerPixel)
        return true;
    if (kOther.m_uiRendererHint != m_uiRendererHint &&
        m_uiRendererHint != INVALID_RENDERER_HINT &&
        kOther.m_uiRendererHint != INVALID_RENDERER_HINT)
        return true;
    for (int i = 0; i < NUM_COMPS; i++) {
        if (kOther.m_akComponents[i].m_eComponent != m_akComponents[i].m_eComponent ||
            kOther.m_akComponents[i].m_eRepresentation != m_akComponents[i].m_eRepresentation ||
            kOther.m_akComponents[i].m_ucBitsPerComponent != m_akComponents[i].m_ucBitsPerComponent ||
            kOther.m_akComponents[i].m_bSigned != m_akComponents[i].m_bSigned)
            return true;
    }
    return false;
}
class NiDevImageConverter { public:
 class PixelBits { public:
  inline PixelBits() {}
  inline PixelBits(const NiPixelFormat& kFmt) { if (kFmt.GetFormat() == NiPixelFormat::FORMAT_BUMP || kFmt.GetFormat() == NiPixelFormat::FORMAT_BUMPLUMA) { m_uiRM=kFmt.GetMask(NiPixelFormat::COMP_OFFSET_U); m_ucRS=kFmt.GetShift(NiPixelFormat::COMP_OFFSET_U); m_ucRQ=8-kFmt.GetBits(NiPixelFormat::COMP_OFFSET_U); m_uiGM=kFmt.GetMask(NiPixelFormat::COMP_OFFSET_V); m_ucGS=kFmt.GetShift(NiPixelFormat::COMP_OFFSET_V); m_ucGQ=8-kFmt.GetBits(NiPixelFormat::COMP_OFFSET_V); m_uiBM=kFmt.GetMask(NiPixelFormat::COMP_LUMA); m_ucBS=kFmt.GetShift(NiPixelFormat::COMP_LUMA); m_ucBQ=8-kFmt.GetBits(NiPixelFormat::COMP_LUMA); m_uiAM=kFmt.GetMask(NiPixelFormat::COMP_HEIGHT); m_ucAS=kFmt.GetShift(NiPixelFormat::COMP_HEIGHT); m_ucAQ=8-kFmt.GetBits(NiPixelFormat::COMP_HEIGHT); } else { m_uiRM=kFmt.GetMask(NiPixelFormat::COMP_RED); m_ucRS=kFmt.GetShift(NiPixelFormat::COMP_RED); m_ucRQ=8-kFmt.GetBits(NiPixelFormat::COMP_RED); m_uiGM=kFmt.GetMask(NiPixelFormat::COMP_GREEN); m_ucGS=kFmt.GetShift(NiPixelFormat::COMP_GREEN); m_ucGQ=8-kFmt.GetBits(NiPixelFormat::COMP_GREEN); m_uiBM=kFmt.GetMask(NiPixelFormat::COMP_BLUE); m_ucBS=kFmt.GetShift(NiPixelFormat::COMP_BLUE); m_ucBQ=8-kFmt.GetBits(NiPixelFormat::COMP_BLUE); m_uiAM=kFmt.GetMask(NiPixelFormat::COMP_ALPHA); m_ucAS=kFmt.GetShift(NiPixelFormat::COMP_ALPHA); m_ucAQ=8-kFmt.GetBits(NiPixelFormat::COMP_ALPHA); } }
  unsigned int m_uiRM,m_uiGM,m_uiBM,m_uiAM; unsigned char m_ucRS,m_ucGS,m_ucBS,m_ucAS; unsigned char m_ucRQ,m_ucGQ,m_ucBQ,m_ucAQ; };
 bool CanConvertPixelData(const NiPixelFormat&, const NiPixelFormat&) const;
};
bool NiDevImageConverter::CanConvertPixelData(const NiPixelFormat& kSrcFmt, 
    const NiPixelFormat& kDestFmt) const
{
    NiPixelFormat::Format eDestFmt = kDestFmt.GetFormat();
    unsigned int uiDestBPP = kDestFmt.GetBitsPerPixel();
    PixelBits kDestBits(kDestFmt);

    if (kSrcFmt == kDestFmt)
        return true;

    // cannot convert from any format into compressed format
    if (kDestFmt.GetCompressed())
        return false;

    // Explicit convert functions exist to convert to big endian Wii-specific
    // BGRA4443 or BGR565 formats, which do not require the source to be
    // endian swapped. This logic is duplicated in ConvertPixelData().
    if((kSrcFmt == NiPixelFormat::RGB24
        && kDestFmt == NiPixelFormat::BGR565_BE) ||
        
        ((kSrcFmt.GetBitsPerPixel() == 16 || kSrcFmt.GetBitsPerPixel() == 32)
        && kSrcFmt.GetFormat() == NiPixelFormat::FORMAT_RGBA 
        && kDestFmt == NiPixelFormat::BGRA4443_BE))
    {
        return true;
    }

    // Check for 'trivial' reorganizations we can try (endian-mismatch,
    // swizzling)
    if (kSrcFmt.FunctionallyIdentical(kDestFmt,
            (unsigned int)(NiPixelFormat::CMP_DONTCARE_ENDIAN & 
            NiPixelFormat::CMP_DONTCARE_TILING)))
    {
        // cases:
        //    need swap                         => succeed
        //               swizzle                => succeed
        //               swizzle   cant swizzle => fail
        //    need swap, swizzle                => succeed
        //    need swap, swizzle   cant swizzle => fail
        //    don't need anything               => continue to more tests
        if (kSrcFmt.GetLittleEndian() != kDestFmt.GetLittleEndian())
        {
            // Only an endian swap?
            if (kSrcFmt.GetTiling() == kDestFmt.GetTiling())
                return true;
        }

        if (((kSrcFmt.GetTiling() == NiPixelFormat::TILE_NONE) &&
            (kDestFmt.GetTiling() == NiPixelFormat::TILE_NV_SWIZZLED)) ||
            (((kSrcFmt.GetTiling() == NiPixelFormat::TILE_NV_SWIZZLED) &&
            (kDestFmt.GetTiling() == NiPixelFormat::TILE_NONE))))
        {
            // a type of swap we can succeed at
            return true;
        }
        else
        {
            // varies by tiling but not in a way we can handle
            if (kSrcFmt.GetTiling() != kDestFmt.GetTiling())
                return false;
        }
    }

    // Remaining image conversion methods are only done between the same
    // endian type, except for the few supported methods
    if (kSrcFmt.GetLittleEndian() != kDestFmt.GetLittleEndian())
    {
        return false;
    }

    // When dealing with 24-bit data, only support B8G8R8 and R8G8B8
    if ((uiDestBPP == 24) && ((kDestBits.m_uiGM != 0x00ff00) || 
        ((kDestBits.m_uiRM != 0x0000ff) && (kDestBits.m_uiRM != 0xff0000))))
    {
        return false;
    }

    if ((kSrcFmt == NiPixelFormat::PAL4) ||
        (kSrcFmt == NiPixelFormat::PALA4))
    {
        // Currently, we only support convertion to 24,32 bit
        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA))
        {
            if (uiDestBPP != 24 && uiDestBPP != 32)
                return false;
        }
        else if ((kDestFmt != NiPixelFormat::PAL4) &&
            (kDestFmt != NiPixelFormat::PALA4))
        {
            return false;
        }
    }
    else if ((kSrcFmt == NiPixelFormat::PAL8) || 
        (kSrcFmt == NiPixelFormat::PALA8))
    {
        // Destination formats are PALA8, 16 bit RGB(A), 24 bit RGB
        // and 32 bit RGB(A)
        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA))
        {
            if ((uiDestBPP != 16) && (uiDestBPP != 24) && (uiDestBPP != 32))
                return false;
        }
        else if ((kDestFmt != NiPixelFormat::PAL8) && 
            (kDestFmt != NiPixelFormat::PALA8)) 
        {
            // We cannot convert to any formats other than PAL8 or PALA8
            return false;
        }
    }
    else if ((kSrcFmt == NiPixelFormat::RGB24) || 
        (kSrcFmt == NiPixelFormat::RGBA32) || kSrcFmt.GetCompressed())
    {
        // Note the term above allowing compressed formats - if a compressed
        // format it given, then it can be pre-converted into RGBA32
        if ((eDestFmt == NiPixelFormat::FORMAT_RGB) || 
            (eDestFmt == NiPixelFormat::FORMAT_RGBA) ||
            (eDestFmt == NiPixelFormat::FORMAT_BUMP) || 
            (eDestFmt == NiPixelFormat::FORMAT_BUMPLUMA) ||
            (eDestFmt == NiPixelFormat::FORMAT_BUMPLUMA_WII))
        {
            if ((uiDestBPP != 16) && (uiDestBPP != 24) && (uiDestBPP != 32))
                return false;
        }
        else
        {
            return false;
        }
    }
    else if ((kSrcFmt == NiPixelFormat::BUMP16) || 
        (kSrcFmt == NiPixelFormat::BUMPLUMA32) ||
        (kSrcFmt == NiPixelFormat::BUMPLUMA32_WII))
    {
        // Note the term above allowing compressed formats - if a compressed
        // format it given, then it can be pre-converted into RGBA32
        if ((eDestFmt == NiPixelFormat::FORMAT_BUMP) || 
            (eDestFmt == NiPixelFormat::FORMAT_BUMPLUMA) ||
            (eDestFmt == NiPixelFormat::FORMAT_BUMPLUMA_WII))
        {
            if ((uiDestBPP != 16) && (uiDestBPP != 24) && (uiDestBPP != 32))
                return false;
        }
        else
        {
            return false;
        }
    }
    else if ((kSrcFmt == NiPixelFormat::RGBA16 ||
        (kSrcFmt == NiPixelFormat::BGRA16)))
    {
        if (uiDestBPP != 16)
            return false;
        
        // We only support RGBA5551 or BGRA5551
        // in any case, alpha and green should have the same mask.
        if (kDestBits.m_uiAM != 0x00008000 ||
            kDestBits.m_uiGM != 0x000003e0)
            return false;

        if (((kDestBits.m_uiRM != 0x0000001f) ||
             (kDestBits.m_uiBM != 0x00007c00)) &&
            ((kDestBits.m_uiRM != 0x00007c00) ||
             (kDestBits.m_uiBM != 0x0000001f)))
             return false;
    }
    else if (((kDestFmt == NiPixelFormat::BGRA8888) ||
         (kDestFmt == NiPixelFormat::ARGB8888) ||
         (kDestFmt == NiPixelFormat::RGBA32)) &&
        ((kSrcFmt == NiPixelFormat::BGRA8888) ||
         (kSrcFmt == NiPixelFormat::ARGB8888) ||
         (kSrcFmt == NiPixelFormat::RGBA32)))
    {
        return true;
    }
    else
    {
        return false;
    }

    return true;
}



