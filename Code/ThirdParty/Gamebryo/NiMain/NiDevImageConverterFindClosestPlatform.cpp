#include "NiDevImageConverterRecoveredTypes.h"

const NiPixelFormat* NiDevImageConverter::FindClosestPixelFormatXenon(
    const NiTexture::FormatPrefs& kFmtPrefs,
    const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDesiredFmt) const
{
    bool bSrcAlpha = kSrcFmt.GetPalettized() ? 
        kSrcFmt.GetPaletteHasAlpha() : 
        kSrcFmt.GetBits(NiPixelFormat::COMP_ALPHA) > 0;

    if (kSrcFmt.GetCompressed())
        bSrcAlpha = true;

    // Logic for conversion for Xenon goes as follows.  Consider the format 
    // preferences first.  They override the desired file format since
    // the renderer will convert at load time anyway based off the format
    // preferences.  Once the format preferences are honored, let's try
    // to match the desired format as much as possible.  In the case of 
    // PIX_DEFAULT we honor the desired format.

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::FLOAT_COLOR_128)
    {
        // 128-bit was requested.
        return &NiPixelFormat::RGBA128;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::FLOAT_COLOR_64)
    {
        // 64-bit was requested.
        return &NiPixelFormat::RGBA64;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::TRUE_COLOR_32)
    {
        // 32-bit was requested, and we can convert anything to 32
        return &NiPixelFormat::BGRA8888;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
    {
        // Force 16-bit images to 4444.
        return bSrcAlpha ? &NiPixelFormat::BGRA4444 : &NiPixelFormat::BGR565;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_8 ||
        kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_4)
    {
        // Palettized images are not supported on Xenon. We will go to 
        // compressed since that offers similar space savings as palettized.
        return bSrcAlpha ? &NiPixelFormat::DXT5 : &NiPixelFormat::DXT1;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT1)
            return &NiPixelFormat::DXT1;
        else if(kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT3)
            return &NiPixelFormat::DXT3;
        else if(kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT5)
            return &NiPixelFormat::DXT5;
        
        // It's not a specific compressed type, so we make our best guess.
        return bSrcAlpha ? &NiPixelFormat::DXT5 : &NiPixelFormat::DXT1;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
    {
        // We need 32-bit to handle the bump format.
        return &NiPixelFormat::BUMPLUMA32;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        if (kDesiredFmt.GetPalettized() || kDesiredFmt.GetCompressed())
        {
            if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT1)
                return &NiPixelFormat::DXT1;
            else if(kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT3)
                return &NiPixelFormat::DXT3;
            else if(kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT5)
                return &NiPixelFormat::DXT5;
            
            // It's not a specific compressed type, so we make our best guess.
            return bSrcAlpha ? &NiPixelFormat::DXT5 : &NiPixelFormat::DXT1;
        }

        if (kDesiredFmt.GetBitsPerPixel() == 16)
        {
            return bSrcAlpha ? &NiPixelFormat::BGRA4444 : 
                &NiPixelFormat::BGR565;
        }

        if (kDesiredFmt.GetBitsPerPixel() == 64)
        {
            return &NiPixelFormat::RGBA64;
        }

        if (kDesiredFmt.GetBitsPerPixel() == 128)
        {
            return &NiPixelFormat::RGBA128;
        }

        // Fall through to 32-bit.
    }

    // Xenon cannot use true 24-bit images, so we'd have to go to RGBA32 on the
    // console anyway.  We might as well convert here to save the per-pixel
    // operations at runtime and reduce memory fragmentation.  It will cause
    // longer DVD load times.
    return &NiPixelFormat::BGRA8888;
}

const NiPixelFormat* NiDevImageConverter::FindClosestPixelFormatPS3(
    const NiTexture::FormatPrefs& kFmtPrefs,
    const NiPixelFormat& kSrcFmt, const NiPixelFormat& kDesiredFmt) const
{
    bool bSrcAlpha = kSrcFmt.GetPalettized() ? 
        kSrcFmt.GetPaletteHasAlpha() : 
        kSrcFmt.GetBits(NiPixelFormat::COMP_ALPHA) > 0;

    if (kSrcFmt.GetCompressed())
        bSrcAlpha = true;

    // Examine the FormatPrefs.PixelLayout first.  It overrides the desired
    // file format.  Once the format preferences are honored, try to match the
    // desired format as much as possible.

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::FLOAT_COLOR_128)
        return &NiPixelFormat::RGBA128_BE;
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::FLOAT_COLOR_64)
        return &NiPixelFormat::RGBA64_BE;
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::FLOAT_COLOR_32)
        return &NiPixelFormat::RGBA64_BE;
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::HIGH_COLOR_16)
        return (bSrcAlpha ? &NiPixelFormat::BGRA4444 : &NiPixelFormat::BGR565);
    
    if ((kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_8) ||
        (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PALETTIZED_4))
    {
        if (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH)
            return &NiPixelFormat::DXT5;
        else
            return &NiPixelFormat::DXT1;
    }
    
    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT1)
            return &NiPixelFormat::DXT1;
        else if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT3)
            return &NiPixelFormat::DXT3;
        else if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT5)
            return &NiPixelFormat::DXT5;
        else if (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH)
            return &NiPixelFormat::DXT5;
        else
            return &NiPixelFormat::DXT1;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
    {
        // We need 32-bit to handle the bump format.
        return &NiPixelFormat::BUMPLUMA32;
    }

    if (kFmtPrefs.m_ePixelLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
    {
        if (kDesiredFmt.GetCompressed() || kDesiredFmt.GetPalettized())
        {
            if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT1)
                return &NiPixelFormat::DXT1;
            else if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT3)
                return &NiPixelFormat::DXT3;
            else if (kDesiredFmt.GetFormat() == NiPixelFormat::FORMAT_DXT5)
                return &NiPixelFormat::DXT5;
            else if (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH)
                return &NiPixelFormat::DXT5;
            else
                return &NiPixelFormat::DXT1;
        }
        else if (kDesiredFmt.GetBitsPerPixel() == 16)
        {
            bool bDesiredAlpha = kDesiredFmt.GetPalettized() ? 
                kDesiredFmt.GetPaletteHasAlpha() : 
                kDesiredFmt.GetBits(NiPixelFormat::COMP_ALPHA) > 0;

            if (kDesiredFmt.GetCompressed())
                bDesiredAlpha = true;

            if (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY)
                return &NiPixelFormat::BGRA4444;
            else if (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH)
                return &NiPixelFormat::BGRA4444;
            else if (kFmtPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::NONE)
                return &NiPixelFormat::BGR565;
            else if (bDesiredAlpha) // Desired format has alpha.
                return &NiPixelFormat::BGRA4444;
            else
                return &NiPixelFormat::BGR565;
        }
        else if ((kDesiredFmt == NiPixelFormat::RGBA64) ||
            (kDesiredFmt == NiPixelFormat::RGBA64_BE))
        {
            return &NiPixelFormat::RGBA64_BE;
        }
        else if ((kDesiredFmt == NiPixelFormat::RGBA128) ||
            (kDesiredFmt == NiPixelFormat::RGBA128_BE))
        {
            return &NiPixelFormat::RGBA128_BE;
        }

        // Fall through to optimal default format.
    }

    // If the format hasn't been resolved by this point, resort to ARGB8888,
    // which is an optimal 32-bit format for PS3.  Converting at this point
    // will save the per-pixel operations at runtime and reduce memory
    // fragmentation.  It may or may not cause longer DVD load times.
    return &NiPixelFormat::ARGB8888;
}

