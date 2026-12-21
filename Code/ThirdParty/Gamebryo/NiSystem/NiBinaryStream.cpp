#ifndef NULL
#define NULL 0
#endif

extern "C" {
typedef unsigned long size_t;
size_t strlen(const char*);
}

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* _NiMalloc(size_t stSize, const NiMemHint& kHint);

class NiMemObject {
public:
    static void operator delete(void* pvMem, size_t stElementSize);
};

inline void _NiSwap(char* pcA, char* pcB)
{
    char acValue = pcA[0];
    pcA[0] = pcB[0];
    pcB[0] = acValue;
}

class NiEndian {
public:
    static inline void Swap16(char* pcValue, unsigned int uiCount = 1)
    {
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            _NiSwap(&pcValue[0], &pcValue[1]);
            pcValue += 2;
        }
    }
    static inline void Swap32(char* pcValue, unsigned int uiCount = 1)
    {
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            _NiSwap(&pcValue[0], &pcValue[3]);
            _NiSwap(&pcValue[1], &pcValue[2]);
            pcValue += 4;
        }
    }
    static inline void Swap64(char* pcValue, unsigned int uiCount = 1)
    {
        for (unsigned int ui = 0; ui < uiCount; ui++)
        {
            _NiSwap(&pcValue[0], &pcValue[7]);
            _NiSwap(&pcValue[1], &pcValue[6]);
            _NiSwap(&pcValue[2], &pcValue[5]);
            _NiSwap(&pcValue[3], &pcValue[4]);
            pcValue += 8;
        }
    }
};

class NiBinaryStream : public NiMemObject {
public:
    NiBinaryStream();
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned int GetPosition() const;
    virtual void SetEndianSwap(bool bDoSwap) = 0;

    inline unsigned int BinaryRead(void* pvBuffer, unsigned int uiTotalBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents = 1)
    {
        unsigned int uiBytesRead = m_pfnRead(this, pvBuffer, uiTotalBytes,
            puiComponentSizes, uiNumComponents);
        m_uiAbsoluteCurrentPos += uiBytesRead;
        return uiBytesRead;
    }
    inline unsigned int BinaryWrite(const void* pvBuffer,
        unsigned int uiTotalBytes, unsigned int* puiComponentSizes,
        unsigned int uiNumComponents = 1)
    {
        unsigned int uiBytesWritten = m_pfnWrite(this, pvBuffer, uiTotalBytes,
            puiComponentSizes, uiNumComponents);
        m_uiAbsoluteCurrentPos += uiBytesWritten;
        return uiBytesWritten;
    }
    inline unsigned int Read(void* pvBuffer, unsigned int uiBytes)
    {
        unsigned int uiSize = 1;
        return BinaryRead(pvBuffer, uiBytes, &uiSize, 1);
    }
    inline unsigned int Write(const void* pvBuffer, unsigned int uiBytes)
    {
        unsigned int uiSize = 1;
        return BinaryWrite(pvBuffer, uiBytes, &uiSize, 1);
    }

    unsigned int GetLine(char* pvBuffer, unsigned int uiMaxBytes);
    unsigned int PutS(const char* pvBuffer);
    static bool GetEndianMatchHint();
    static void SetEndianMatchHint(bool bForceMatch);
    void WriteCString(const char* pcString);
    char* ReadCString();

protected:
    typedef unsigned int (*NIBINARYSTREAM_READFN)(
        NiBinaryStream* pkThis, void* pvBuffer, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);
    typedef unsigned int (*NIBINARYSTREAM_WRITEFN)(
        NiBinaryStream* pkThis, const void* pvBuffer, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);

    static void DoByteSwap(void* pvData, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);

    static bool ms_bEndianMatchHint;
    unsigned int m_uiAbsoluteCurrentPos;
    NIBINARYSTREAM_READFN m_pfnRead;
    NIBINARYSTREAM_WRITEFN m_pfnWrite;
};

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& is, T* pValue, unsigned int uiNumEls = 1);
template <class T>
void NiBinaryStreamSave(NiBinaryStream& os, const T* pValue, unsigned int uiNumEls = 1);

template <class T>
inline void NiStreamLoadBinary(NiBinaryStream& binstream, T& value)
{
    NiBinaryStreamLoad(binstream, &value, 1);
}

template <class T>
inline void NiStreamSaveBinary(NiBinaryStream& binstream, T& value)
{
    NiBinaryStreamSave(binstream, &value, 1);
}

bool NiBinaryStream::ms_bEndianMatchHint = false;

NiBinaryStream::NiBinaryStream()
{
    m_pfnRead = 0;
    m_pfnWrite = 0;
    m_uiAbsoluteCurrentPos = 0;
}

NiBinaryStream::~NiBinaryStream()
{
}

unsigned int NiBinaryStream::GetLine(char* pBuffer, unsigned int uiMaxBytes)
{
    unsigned int uiBytesRead = 0;
    unsigned int i = 0;

    while (i + 1 < uiMaxBytes)
    {
        char c;
        unsigned int uiRead = Read(&c, 1);
        uiBytesRead += uiRead;

        if (uiRead != 1 || c == '\n')
            break;

        if (c != '\r')
            pBuffer[i++] = c;
    }

    pBuffer[i] = 0;

    return uiBytesRead;
}

unsigned int NiBinaryStream::PutS(const char* pBuffer)
{
    unsigned int i = 0;

    while (*pBuffer != 0)
    {
        if (Write(pBuffer++, 1) == 1)
        {
            i++;
        }
        else
        {
            break;
        }
    }

    return i;
}

bool NiBinaryStream::GetEndianMatchHint()
{
    return ms_bEndianMatchHint;
}

void NiBinaryStream::SetEndianMatchHint(bool bForceMatch)
{
    ms_bEndianMatchHint = bForceMatch;
}

void NiBinaryStream::DoByteSwap(void* pvData,
    unsigned int uiTotalBytes, unsigned int* puiComponentSizes,
    unsigned int uiNumComponents)
{
    if (uiNumComponents == 1 && *puiComponentSizes == 1)
        return;

    char* pDummy = (char*)(pvData);
    unsigned int uiSize = 0;
    while (uiSize < uiTotalBytes)
    {
        for (unsigned int j = 0; j < uiNumComponents; j++)
        {
            unsigned int uiCompSize = puiComponentSizes[j];
            switch (uiCompSize)
            {
            case 2:
                NiEndian::Swap16((char*)pDummy, 1);
                break;
            case 4:
                NiEndian::Swap32((char*)pDummy, 1);
                break;
            case 8:
                NiEndian::Swap64((char*)pDummy, 1);
                break;
            case 1:
                break;
            default:
                break;
            }
            pDummy += uiCompSize;
            uiSize += uiCompSize;
        }
    }
}

unsigned int NiBinaryStream::GetPosition() const
{
    return m_uiAbsoluteCurrentPos;
}

void NiBinaryStream::WriteCString(const char* pcString)
{
    size_t uiLength = (pcString ? strlen(pcString) : 0);
    NiStreamSaveBinary(*this, uiLength);

    if (uiLength)
    {
        Write(pcString, (unsigned int)uiLength);
    }
}

char* NiBinaryStream::ReadCString()
{
    char* pcString = NULL;

    unsigned int uiLength;
    NiStreamLoadBinary(*this, uiLength);
    if (uiLength > 0)
    {
        pcString = (char*)_NiMalloc(uiLength + 1, NiMemHint(0));
        Read(pcString, uiLength);

        pcString[uiLength] = 0;
    }

    return pcString;
}
