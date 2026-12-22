#include "NiDevImageConverterRecoveredTypes.h"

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



