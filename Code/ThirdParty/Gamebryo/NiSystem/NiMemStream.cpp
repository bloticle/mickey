#ifndef NULL
#define NULL 0
#endif

typedef unsigned long size_t;

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* _NiMalloc(size_t stSize, const NiMemHint& kHint);
void _NiFree(void* pvMem);
void NiMemcpy(void* pvDest, const void* pvSrc, size_t stCount);

class NiMemObject {
public:
    static void operator delete(void* pvMem, size_t stElementSize);
};

class NiBinaryStream : public NiMemObject {
public:
    NiBinaryStream();
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned int GetPosition() const;
    virtual void SetEndianSwap(bool bDoSwap) = 0;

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

class NiMemStream : public NiBinaryStream {
protected:
    static unsigned int ReadNoSwap(NiBinaryStream* pkThis,
        void* pvBuffer, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);
    static unsigned int WriteNoSwap(NiBinaryStream* pkThis,
        const void* pvBuffer, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);
    static unsigned int ReadAndSwap(NiBinaryStream* pkThis,
        void* pvBuffer, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);
    static unsigned int WriteAndSwap(NiBinaryStream* pkThis,
        const void* pvBuffer, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);

public:
    NiMemStream(const void* pBuffer, unsigned int uiSize);
    NiMemStream();
    virtual ~NiMemStream();

    virtual operator bool() const;
    virtual void Seek(int iNumBytes);
    virtual void SetEndianSwap(bool bDoSwap);

    void* Str();
    void Freeze(bool bFreeze);

    typedef unsigned int (*STREAMGROWFUNC)(unsigned int uiCurrent,
        unsigned int uiWriteSize, unsigned int uiBytesLeft);
    static unsigned int DefaultGrowFunc(unsigned int uiCurrent,
        unsigned int uiWriteSize, unsigned int uiBytesLeft);

protected:
    char* m_pBuffer;
    unsigned int m_uiPos;
    unsigned int m_uiEnd;
    unsigned int m_uiAllocSize;
    bool m_bUserMemory;
    bool m_bFreeze;

    unsigned int MemRead(void* pvBuffer, unsigned int uiBytes);
    unsigned int MemWrite(const void* pvBuffer, unsigned int uiBytes);

    static STREAMGROWFUNC ms_pfnGrow;
    static unsigned int ms_uiDefaultGrowSizeLimit;
};

NiMemStream::STREAMGROWFUNC NiMemStream::ms_pfnGrow =
    NiMemStream::DefaultGrowFunc;
unsigned int NiMemStream::ms_uiDefaultGrowSizeLimit = 32 * 1024 * 1024;

unsigned int NiMemStream::ReadNoSwap(NiBinaryStream* pkThis,
    void* pvBuffer, unsigned int uiBytes,
    unsigned int*, unsigned int)
{
    return ((NiMemStream*)pkThis)->MemRead(pvBuffer, uiBytes);
}

unsigned int NiMemStream::WriteNoSwap(NiBinaryStream* pkThis,
    const void* pvBuffer, unsigned int uiBytes,
    unsigned int*, unsigned int)
{
    return ((NiMemStream*)pkThis)->MemWrite(pvBuffer, uiBytes);
}

unsigned int NiMemStream::ReadAndSwap(NiBinaryStream* pkThis, void* pvBuffer,
    unsigned int uiBytes, unsigned int* puiComponentSizes,
    unsigned int uiNumComponents)
{
    if (uiBytes <= 0)
        return 0;
    unsigned int uiBytesRead = ((NiMemStream*)pkThis)->MemRead(pvBuffer, uiBytes);
    DoByteSwap(pvBuffer, uiBytes, puiComponentSizes, uiNumComponents);
    return uiBytesRead;
}

unsigned int NiMemStream::WriteAndSwap(NiBinaryStream* pkThis,
    const void* pvBuffer, unsigned int uiBytes,
    unsigned int* puiComponentSizes, unsigned int uiNumComponents)
{
    if (uiBytes <= 0)
        return 0;

    unsigned char* pucTmpArray = (unsigned char*)_NiMalloc(uiBytes, NiMemHint(0));
    NiMemcpy((void*)pucTmpArray, pvBuffer, uiBytes);

    DoByteSwap(pucTmpArray, uiBytes, puiComponentSizes, uiNumComponents);
    unsigned int uiBytesWritten = ((NiMemStream*)pkThis)->MemWrite(pucTmpArray, uiBytes);

    _NiFree(pucTmpArray);
    return uiBytesWritten;
}

void NiMemStream::SetEndianSwap(bool bDoSwap)
{
    if (bDoSwap)
    {
        m_pfnRead = &NiMemStream::ReadAndSwap;
        m_pfnWrite = &NiMemStream::WriteAndSwap;
    }
    else
    {
        m_pfnRead = &NiMemStream::ReadNoSwap;
        m_pfnWrite = &NiMemStream::WriteNoSwap;
    }
}

NiMemStream::NiMemStream(const void* pBuffer, unsigned int uiSize)
{
    m_pBuffer = (char*)pBuffer;
    m_uiPos = 0;
    m_uiAllocSize = uiSize;
    m_uiEnd = uiSize;
    m_bUserMemory = true;
    m_bFreeze = false;
    SetEndianSwap(false);
}

NiMemStream::NiMemStream()
{
    m_uiAllocSize = 1024;
    m_pBuffer = (char*)_NiMalloc(m_uiAllocSize, NiMemHint(0));
    m_uiPos = 0;
    m_uiEnd = 0;
    m_bUserMemory = false;
    m_bFreeze = false;
    SetEndianSwap(false);
}

NiMemStream::~NiMemStream()
{
    if (!m_bUserMemory && !m_bFreeze)
    {
        _NiFree(m_pBuffer);
    }
}

NiMemStream::operator bool() const
{
    return true;
}

unsigned int NiMemStream::MemRead(void* pBuffer, unsigned int uiBytes)
{
    unsigned int uiUnreadBytes;

    uiUnreadBytes = m_uiEnd - m_uiPos;
    if (uiBytes > uiUnreadBytes)
    {
        uiBytes = uiUnreadBytes;
    }

    NiMemcpy(pBuffer, &m_pBuffer[m_uiPos], uiBytes);
    m_uiPos += uiBytes;
    return uiBytes;
}

unsigned int NiMemStream::MemWrite(const void* pBuffer, unsigned int uiBytes)
{
    if (m_bUserMemory)
        return 0;

    unsigned int uiUnwrittenBytes = m_uiAllocSize - m_uiPos;

    if (uiBytes > uiUnwrittenBytes)
    {
        m_uiAllocSize = ms_pfnGrow(m_uiAllocSize, uiBytes, uiUnwrittenBytes);

        char* pNewBuffer = (char*)_NiMalloc(m_uiAllocSize, NiMemHint(0));

        NiMemcpy(pNewBuffer, m_pBuffer, m_uiEnd);
        _NiFree(m_pBuffer);
        m_pBuffer = pNewBuffer;
    }

    NiMemcpy(&m_pBuffer[m_uiPos], pBuffer, uiBytes);
    m_uiPos += uiBytes;
    if (m_uiPos > m_uiEnd)
        m_uiEnd = m_uiPos;

    return uiBytes;
}

void* NiMemStream::Str()
{
    m_bFreeze = true;
    return m_pBuffer;
}

void NiMemStream::Seek(int iNumBytes)
{
    int iValue = (int)m_uiPos + iNumBytes;
    if (iValue >= 0 && (unsigned int)iValue < m_uiAllocSize)
    {
        m_uiPos = iValue;
        m_uiAbsoluteCurrentPos = m_uiPos;
    }
}

unsigned int NiMemStream::DefaultGrowFunc(unsigned int uiCurrent,
    unsigned int uiWriteSize, unsigned int uiBytesLeft)
{
    unsigned int uiNewSize = (uiWriteSize <= uiBytesLeft + uiCurrent) ?
        (2 * uiCurrent) :
        (uiCurrent + uiWriteSize - uiBytesLeft);

    if ((uiNewSize - uiCurrent) > ms_uiDefaultGrowSizeLimit)
    {
        if ((uiWriteSize - uiBytesLeft) < ms_uiDefaultGrowSizeLimit)
        {
            uiNewSize = uiCurrent + ms_uiDefaultGrowSizeLimit;
        }
    }

    return uiNewSize;
}
