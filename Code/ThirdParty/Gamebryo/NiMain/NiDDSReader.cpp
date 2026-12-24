#include "NiPixelFormat.h"
#include "NiBinaryStream.h"
#include "NiDevImageConverter.h"
#include "NiPixelData.h"
#include "NiDDSReader.h"
#include <NiFile.h>

// This Wii build uses the non-template byte-buffer overload.
void NiStreamLoadBinary(NiBinaryStream&, unsigned char*, unsigned int);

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

void NiDDSReader::Read32Bit(NiFile& kIst, NiPixelData* pkDest,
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
        unsigned int* puiSrc = (unsigned int*) pucDest;

        if (!NiSystemDesc::GetSystemDesc().IsLittleEndian())
        {
            NiEndian::Swap32((char*)puiSrc, uiSize / 4);
        }

        if (kSrcFmt.GetBits(NiPixelFormat::COMP_ALPHA) != 0)
        {
            for (unsigned int y = 0; y < uiHeight; y++)
            {
                for (unsigned int x = 0; x < uiWidth; x++)
                {
                    unsigned char R = NiDevImageConverter::UnpackRedChannel(
                        *puiSrc, kSrcBits);
                    unsigned char G = NiDevImageConverter::UnpackGreenChannel(
                        *puiSrc, kSrcBits);
                    unsigned char B = NiDevImageConverter::UnpackBlueChannel(
                        *puiSrc, kSrcBits);
                    unsigned char A = NiDevImageConverter::UnpackAlphaChannel(
                        *puiSrc, kSrcBits);
                    *(pucDest++) = R;
                    *(pucDest++) = G;
                    *(pucDest++) = B;
                    *(pucDest++) = A;

                    puiSrc++;
                }
            }
        }
        else
        {
            for (unsigned int y = 0; y < uiHeight; y++)
            {
                for (unsigned int x = 0; x < uiWidth; x++)
                {
                    unsigned char R = NiDevImageConverter::UnpackRedChannel(
                        *puiSrc, kSrcBits);
                    unsigned char G = NiDevImageConverter::UnpackGreenChannel(
                        *puiSrc, kSrcBits);
                    unsigned char B = NiDevImageConverter::UnpackBlueChannel(
                        *puiSrc, kSrcBits);
                    unsigned char A = 255;
                    *(pucDest++) = R;
                    *(pucDest++) = G;
                    *(pucDest++) = B;
                    *(pucDest++) = A;

                    puiSrc++;
                }
            }
        }
    }
}

void NiDDSReader::Read16Bit(NiFile& kIst, NiPixelData* pkDest,
    NiPixelFormat kSrcFmt, NiPixelFormat kDestFmt, unsigned int uiMipMapIdx,
    unsigned int uiFaceIdx)
{
    unsigned char pucSrc[512];
    unsigned char* pucDest = pkDest->GetPixels(uiMipMapIdx, uiFaceIdx);
    unsigned int uiSize = pkDest->GetWidth(uiMipMapIdx, uiFaceIdx) *
        pkDest->GetHeight(uiMipMapIdx, uiFaceIdx) * 2;

    NiDevImageConverter::PixelBits kSrcBits(kSrcFmt);

    for (unsigned int uiBytesWritten = 0; uiBytesWritten < uiSize; )
    {
        unsigned int uiBuffSize = 512;
        if (uiBuffSize > uiSize - uiBytesWritten)
            uiBuffSize = uiSize - uiBytesWritten;

        NiStreamLoadBinary(kIst, pucSrc, uiBuffSize);

        if (!NiSystemDesc::GetSystemDesc().IsLittleEndian())
        {
            NiEndian::Swap16((char*)pucSrc, uiBuffSize / 2);
        }

        if (kDestFmt == NiPixelFormat::RGBA32)
        {
            const unsigned short* pusSrc = (const unsigned short*)pucSrc;
            for (unsigned int y = 0; y < uiBuffSize/2; y++)
            {
                *(pucDest++) =
                    NiDevImageConverter::UnpackRedChannel(*pusSrc, kSrcBits);
                *(pucDest++) =
                    NiDevImageConverter::UnpackGreenChannel(*pusSrc, kSrcBits);
                *(pucDest++) =
                    NiDevImageConverter::UnpackBlueChannel(*pusSrc, kSrcBits);
                *(pucDest++) =
                    NiDevImageConverter::UnpackAlphaChannel(*pusSrc, kSrcBits);
                pusSrc++;
            }
        }
        else if (kDestFmt == NiPixelFormat::RGB24)
        {
            const unsigned short* pusSrc = (const unsigned short*)pucSrc;
            for (unsigned int y = 0; y < uiBuffSize/2; y++)
            {
                *(pucDest++) =
                    NiDevImageConverter::UnpackRedChannel(*pusSrc, kSrcBits);
                *(pucDest++) =
                    NiDevImageConverter::UnpackGreenChannel(*pusSrc, kSrcBits);
                *(pucDest++) =
                    NiDevImageConverter::UnpackBlueChannel(*pusSrc, kSrcBits);
                pusSrc++;
            }
        }
        else
        {
            NIASSERT(0);
            return;
        }
        uiBytesWritten += uiBuffSize;
    }
}
