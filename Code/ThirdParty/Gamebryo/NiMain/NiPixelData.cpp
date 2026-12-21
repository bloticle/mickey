#ifndef NULL
#define NULL 0
#endif

typedef unsigned long size_t;
typedef unsigned int NiUInt32;
typedef unsigned char NiUInt8;

extern "C" {
int OSDisableInterrupts();
int OSRestoreInterrupts(int level);
}

inline unsigned int NiAtomicIncrement(unsigned int& uiValue)
{
    bool bEnabled = OSDisableInterrupts() != 0;
    unsigned int uiRet = ++uiValue;
    OSRestoreInterrupts(bEnabled);
    return uiRet;
}

inline unsigned int NiAtomicDecrement(unsigned int& uiValue)
{
    bool bEnabled = OSDisableInterrupts() != 0;
    unsigned int uiRet = --uiValue;
    OSRestoreInterrupts(bEnabled);
    return uiRet;
}

inline void* operator new(size_t, void* pvMem) { return pvMem; }

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void NiMemcpy(void* pvDest, const void* pvSrc, size_t stCount);

class NiMemObject {
public:
    static inline void* operator new(size_t, void* pvMem) { return pvMem; }
    static void* operator new(size_t stSize, const NiMemHint& kHint);
    static void operator delete(void* pvMem, size_t stElementSize);
};

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    inline void IncRefCount() { NiAtomicIncrement(m_uiRefCount); }
    inline void DecRefCount()
    {
        if (NiAtomicDecrement(m_uiRefCount) == 0)
            DeleteThis();
    }
    inline unsigned int GetRefCount() const { return m_uiRefCount; }
};

class NiStream {
public:
    virtual ~NiStream();
    unsigned char m_pad[0x14];
    NiUInt32 m_uiFileVersion;
    inline NiUInt32 GetFileVersion() const { return m_uiFileVersion; }
    static inline NiUInt32 GetVersion(NiUInt32 uiMajor, NiUInt32 uiMinor,
        NiUInt32 uiPatch, NiUInt32 uiInternal)
    {
        return (uiMajor << 24) | (uiMinor << 16) | (uiPatch << 8) | uiInternal;
    }
    virtual void _pad01();
    virtual void _pad02();
    virtual void _pad03();
    virtual void _pad04();
    virtual void _pad05();
    virtual void _pad06();
    virtual void _pad07();
    virtual void _pad08();
    virtual void _pad09();
    virtual void _pad10();
    virtual void _pad11();
    virtual void _pad12();
    virtual void SaveLinkID(const NiRefObject* pkObject); // 0x3C
    virtual void _pad13();
    virtual void ReadLinkID(); // 0x44
    virtual NiRefObject* GetObjectFromLinkID(); // 0x48
};

void NiStreamLoadBinary(NiStream& kStream, unsigned int& uiValue);
void NiStreamLoadBinary(NiStream& kStream, unsigned char* pucValue, unsigned int uiCount);
void NiStreamSaveBinary(NiStream& kStream, const unsigned int& uiValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned char* pucValue, unsigned int uiCount);

class NiObject : public NiRefObject {
public:
    void LoadBinary(NiStream& kStream);
    void LinkObject(NiStream& kStream);
    bool RegisterStreamables(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
};

class NiPalette : public NiObject {
public:
    virtual void _pad01();
    virtual void _pad02();
    virtual void _pad03();
    virtual void _pad04();
    virtual bool RegisterStreamables(NiStream& kStream);
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    inline operator T*() const { return m_pObject; }
    inline T* operator->() const { return m_pObject; }
    inline NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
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

class NiPixelFormat {
public:
    enum Component {
        COMP_EMPTY = 19,
        NUM_COMPS = 4
    };
    enum Representation {
        REP_NORM_INT = 0
    };
    struct NiComponentSpec {
        Component m_eComponent;
        Representation m_eRepresentation;
        unsigned char m_ucBitsPerComponent;
        bool m_bSigned;
    };

    unsigned char m_uFlags;
    unsigned char m_ucBitsPerPixel;
    bool m_bSRGBSpace;
    unsigned int m_eFormat;
    unsigned int m_eTiling;
    unsigned int m_uiRendererHint;
    unsigned int m_uiExtraData;
    NiComponentSpec m_akComponents[NUM_COMPS];

    inline unsigned char GetBitsPerPixel() const { return m_ucBitsPerPixel; }
    inline bool GetLittleEndian() const { return (m_uFlags & 1) != 0; }
    inline void SetLittleEndian(bool bLittleEndian)
    {
        if (bLittleEndian)
            m_uFlags |= 1;
        else
            m_uFlags &= ~1;
    }
    inline unsigned int GetNumComponents() const
    {
        for (unsigned int i = 0; i < NUM_COMPS; i++)
        {
            if (m_akComponents[i].m_eComponent == COMP_EMPTY)
                return i;
        }
        return NUM_COMPS;
    }
    inline bool GetComponent(unsigned int uiWhichComponent,
        Component& eComponent, Representation& eRep,
        unsigned char& ucBPC, bool& bSigned) const
    {
        bSigned = m_akComponents[uiWhichComponent].m_bSigned;
        ucBPC = m_akComponents[uiWhichComponent].m_ucBitsPerComponent;
        eRep = m_akComponents[uiWhichComponent].m_eRepresentation;
        eComponent = m_akComponents[uiWhichComponent].m_eComponent;

        if (eComponent != COMP_EMPTY)
            return true;
        else
            return false;
    }
    void LoadBinary(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
};

class NiPixelData : public NiObject {
public:
    NiPixelData();
    virtual ~NiPixelData();
    static NiObject* CreateObject(const char** ppkArguments, unsigned int uiArgCount);
    static unsigned int ComputeMipmapLevels(unsigned int uiWidth,
        unsigned int uiHeight);
    void LoadBinary(NiStream& kStream);
    void LinkObject(NiStream& kStream);
    bool RegisterStreamables(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
    bool ConvertToOppositeEndian();

    inline unsigned int GetNumMipmapLevels() const { return m_uiMipmapLevels; }
    inline unsigned int GetNumFaces() const { return m_uiFaces; }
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

protected:
    void AllocateData(unsigned int uiLevels, unsigned int uiFaces,
        unsigned int uiBytes, const NiMemHint& kHint = NiMemHint(0x11));

    NiPixelFormat m_kPixelFormat;
    NiPointer<NiPalette> m_spPalette;
    unsigned char* m_pucPixels;
    unsigned int* m_puiWidth;
    unsigned int* m_puiHeight;
    unsigned int* m_puiOffsetInBytes;
    unsigned int m_uiMipmapLevels;
    unsigned int m_uiPixelStride;
    unsigned int m_uiRevID;
    unsigned int m_uiFaces;
};

unsigned int NiPixelData::ComputeMipmapLevels(unsigned int uiWidth,
    unsigned int uiHeight)
{
    if (!uiWidth || !uiHeight)
        return 0;

    unsigned int uiWidthMipmapLevels = 1;
    while (uiWidth >> 1)
    {
        uiWidth >>= 1;
        uiWidthMipmapLevels++;
    }
    unsigned int uiHeightMipmapLevels = 1;
    while (uiHeight >> 1)
    {
        uiHeight >>= 1;
        uiHeightMipmapLevels++;
    }

    return (uiHeightMipmapLevels < uiWidthMipmapLevels) ?
        uiWidthMipmapLevels : uiHeightMipmapLevels;
}

NiObject* NiPixelData::CreateObject(const char** ppkArguments,
    unsigned int uiArgCount)
{
    NiPixelData* pkObj = 0;
    if (uiArgCount == 2 && ppkArguments)
    {
        int* piID = (int*)ppkArguments[0];
        if (*piID == -1)
        {
            pkObj = (NiPixelData*)ppkArguments[1];
            unsigned int uiRefCount = pkObj->GetRefCount();
            NiRefObject* pkBase = pkObj;
            pkBase->~NiRefObject();
            new (pkObj) NiPixelData();
            for (unsigned int i = 0; i < uiRefCount; i++)
                pkObj->IncRefCount();
        }
    }
    if (!pkObj)
        pkObj = new (NiMemHint(0)) NiPixelData();
    return pkObj;
}

void NiPixelData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    m_kPixelFormat.LoadBinary(kStream);

    kStream.ReadLinkID();
    NiStreamLoadBinary(kStream, m_uiMipmapLevels);
    NiStreamLoadBinary(kStream, m_uiPixelStride);

    unsigned int auiWidth[16], auiHeight[16], auiOffsetInBytes[16];

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        NiStreamLoadBinary(kStream, auiWidth[i]);
        NiStreamLoadBinary(kStream, auiHeight[i]);
        NiStreamLoadBinary(kStream, auiOffsetInBytes[i]);
    }

    NiStreamLoadBinary(kStream, auiOffsetInBytes[m_uiMipmapLevels]);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 3, 0, 6))
    {
        m_uiFaces = 1;
    }
    else
    {
        NiStreamLoadBinary(kStream, m_uiFaces);
    }

    AllocateData(m_uiMipmapLevels, m_uiFaces,
        auiOffsetInBytes[m_uiMipmapLevels]);

    unsigned int uiDestSize = m_uiMipmapLevels << 2;
    NiMemcpy(m_puiWidth, &auiWidth, uiDestSize);
    NiMemcpy(m_puiHeight, &auiHeight, uiDestSize);

    uiDestSize = (m_uiMipmapLevels + 1) << 2;
    NiMemcpy(m_puiOffsetInBytes, &auiOffsetInBytes, uiDestSize);

    NiStreamLoadBinary(kStream, m_pucPixels,
        m_puiOffsetInBytes[m_uiMipmapLevels] * m_uiFaces);
}

void NiPixelData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);

    m_spPalette = (NiPalette*)kStream.GetObjectFromLinkID();
}

bool NiPixelData::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    if (m_spPalette)
        m_spPalette->RegisterStreamables(kStream);

    return true;
}

void NiPixelData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    m_kPixelFormat.SaveBinary(kStream);

    kStream.SaveLinkID(m_spPalette);
    NiStreamSaveBinary(kStream, m_uiMipmapLevels);
    NiStreamSaveBinary(kStream, m_uiPixelStride);

    for (unsigned int i = 0; i < m_uiMipmapLevels; i++)
    {
        NiStreamSaveBinary(kStream, m_puiWidth[i]);
        NiStreamSaveBinary(kStream, m_puiHeight[i]);
        NiStreamSaveBinary(kStream, m_puiOffsetInBytes[i]);
    }

    NiStreamSaveBinary(kStream, m_puiOffsetInBytes[m_uiMipmapLevels]);
    NiStreamSaveBinary(kStream, m_uiFaces);

    NiStreamSaveBinary(kStream, m_pucPixels,
        m_puiOffsetInBytes[m_uiMipmapLevels] * m_uiFaces);
}

bool NiPixelData::ConvertToOppositeEndian(void)
{
    unsigned int uiComponentSize = 0;
    bool bCanConvert = true;
    for (unsigned int ui = 0; ui < m_kPixelFormat.GetNumComponents(); ++ui)
    {
        NiPixelFormat::Component eSrcComponent;
        NiPixelFormat::Representation eSrcRep;
        unsigned char ucSrcBPC;
        bool bSrcSigned;

        m_kPixelFormat.GetComponent(ui, eSrcComponent, eSrcRep, ucSrcBPC,
            bSrcSigned);

        if (eSrcComponent != NiPixelFormat::COMP_EMPTY)
        {
            if (uiComponentSize == 0)
                uiComponentSize = ucSrcBPC;

            if (uiComponentSize != ucSrcBPC)
                bCanConvert = false;
        }
    }

    if (m_kPixelFormat.GetBitsPerPixel() == 16)
    {
        bCanConvert = true;
        uiComponentSize = 16;
    }

    if (!bCanConvert)
    {
        return false;
    }

    switch (uiComponentSize)
    {
    case 16:
    case 32:
    case 64:
        break;
    default:
        return false;
    }

    for (unsigned int uiFace = 0; uiFace < GetNumFaces(); ++uiFace)
    {
        for (unsigned int uiLevel = 0; uiLevel < GetNumMipmapLevels();
            ++uiLevel)
        {
            unsigned int uiSize = static_cast<unsigned int>(
                (GetSizeInBytes(uiLevel, uiFace) * 8) / uiComponentSize);
            char* pcData = (char*)GetPixels(uiLevel, uiFace);

            switch (uiComponentSize)
            {
            case 16:
                NiEndian::Swap16(pcData, uiSize);
                break;
            case 32:
                NiEndian::Swap32(pcData, uiSize);
                break;
            case 64:
                NiEndian::Swap64(pcData, uiSize);
                break;
            }
        }
    }

    m_kPixelFormat.SetLittleEndian(!m_kPixelFormat.GetLittleEndian());
    return true;
}
