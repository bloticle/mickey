#ifndef NULL
#define NULL 0
#endif

typedef unsigned long size_t;
typedef unsigned char NiBool;

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void _NiFree(void* pvMem);
void* _NiMalloc(size_t stSize, const NiMemHint& kHint);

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

inline void* operator new(size_t, void* pvMem) { return pvMem; }

class NiObjectGroup {
public:
    unsigned char m_pad[0x8];
    void* m_pvFree;
    unsigned int m_uiRefCount;
    inline void* Allocate(size_t stSizeInBytes)
    {
        void* pvMem = m_pvFree;
        m_pvFree = (unsigned char*)m_pvFree + stSizeInBytes;
        m_uiRefCount++;
        return pvMem;
    }
    inline void DecRefCount()
    {
        if (--m_uiRefCount == 0)
            delete this;
    }
    static void operator delete(void* pvMem, size_t stElementSize);
    ~NiObjectGroup();
};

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
    inline unsigned int GetRefCount() const { return m_uiRefCount; }
};

class NiStream;

class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual void _pad01();
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual void _pad06();
    virtual void _pad07();
    virtual void _pad08();
    virtual void _pad09();
    virtual void _pad10();
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void _pad16();
    virtual void _pad17();
    virtual void _pad18();
    virtual void _pad19();
    virtual void GetTriangleIndices(unsigned short i, unsigned short& i0,
        unsigned short& i1, unsigned short& i2) const;
    virtual void _pad20();
    virtual void _pad21();
};

class NiGeometryData : public NiObject {
public:
    unsigned char m_pad[0x34];
    unsigned short m_usTriangles;
    unsigned char m_pad2[2];
    unsigned int GetBlockAllocationSize() const;
};

class NiTriBasedGeomData : public NiGeometryData {
public:
    NiTriBasedGeomData();
    virtual ~NiTriBasedGeomData();
    void LoadBinary(NiStream& kStream);
    void LinkObject(NiStream& kStream);
    bool RegisterStreamables(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
    unsigned int GetBlockAllocationSize() const;
};

void NiStreamLoadBinary(NiStream& kStream, unsigned short& usValue);
void NiStreamLoadBinary(NiStream& kStream, unsigned short* pusValue, unsigned int uiCount);
void NiStreamLoadBinary(NiStream& kStream, NiBool& bValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned short& usValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned short* pusValue, unsigned int uiCount);
void NiStreamSaveBinary(NiStream& kStream, const NiBool& bValue);

class NiTriStripsData : public NiTriBasedGeomData {
public:
    NiTriStripsData();
    virtual ~NiTriStripsData();
    virtual const void* GetRTTI() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void _pad17();
    virtual void _pad18();
    virtual void _pad19();
    virtual void GetTriangleIndices(unsigned short i, unsigned short& i0,
        unsigned short& i1, unsigned short& i2) const;
    inline void GetTriangleIndices_Inline(unsigned short i, unsigned short& i0,
        unsigned short& i1, unsigned short& i2) const;
    inline unsigned short GetStripLengthSum() const
    {
        return m_usTriangles + 2 * m_usStrips;
    }
    static NiObject* CreateObject(const char** ppkArguments, unsigned int uiArgCount);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual unsigned int GetBlockAllocationSize() const;

protected:
    unsigned short m_usStrips;
    unsigned short* m_pusStripLengths;
    unsigned short* m_pusStripLists;
};

NiTriStripsData::NiTriStripsData()
{
    m_usStrips = 0;
    m_pusStripLengths = NULL;
    m_pusStripLists = NULL;
}

NiTriStripsData::~NiTriStripsData()
{
    if (GetGroup())
    {
        GetGroup()->DecRefCount();
        GetGroup()->DecRefCount();
    }
    else
    {
        _NiFree(m_pusStripLengths);
        _NiFree(m_pusStripLists);
    }
}

inline void NiTriStripsData::GetTriangleIndices_Inline(unsigned short i,
    unsigned short& i0, unsigned short& i1, unsigned short& i2) const
{
    unsigned short usTriangles;
    unsigned short usStrip = 0;

    unsigned short* pusStripLists = m_pusStripLists;

    while (i >= (usTriangles = m_pusStripLengths[usStrip] - 2))
    {
        i = (unsigned short)(i - usTriangles);
        pusStripLists += m_pusStripLengths[usStrip++];
    }

    if (i & 1)
    {
        i0 = pusStripLists[i + 1];
        i1 = pusStripLists[i];
    }
    else
    {
        i0 = pusStripLists[i];
        i1 = pusStripLists[i + 1];
    }

    i2 = pusStripLists[i + 2];
}

void NiTriStripsData::GetTriangleIndices(unsigned short i,
    unsigned short& i0, unsigned short& i1, unsigned short& i2) const
{
    GetTriangleIndices_Inline(i, i0, i1, i2);
}

NiObject* NiTriStripsData::CreateObject(const char** ppkArguments,
    unsigned int uiArgCount)
{
    NiTriStripsData* pkObj = 0;
    if (uiArgCount == 2 && ppkArguments)
    {
        int* piID = (int*)ppkArguments[0];
        if (*piID == -1)
        {
            pkObj = (NiTriStripsData*)ppkArguments[1];
            unsigned int uiRefCount = pkObj->GetRefCount();
            NiRefObject* pkBase = pkObj;
            pkBase->~NiRefObject();
            new (pkObj) NiTriStripsData();
            for (unsigned int i = 0; i < uiRefCount; i++)
                pkObj->IncRefCount();
        }
    }
    if (!pkObj)
        pkObj = new (NiMemHint(0)) NiTriStripsData();
    return pkObj;
}

void NiTriStripsData::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeomData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usStrips);
    if (m_usStrips > 0)
    {
        if (GetGroup())
        {
            m_pusStripLengths = (unsigned short*)GetGroup()->Allocate(
                m_usStrips * sizeof(unsigned short));
        }
        else
        {
            m_pusStripLengths = (unsigned short*)_NiMalloc(
                m_usStrips * sizeof(unsigned short), NiMemHint(0));
        }

        NiStreamLoadBinary(kStream, m_pusStripLengths, m_usStrips);

        NiBool bHasList;
        NiStreamLoadBinary(kStream, bHasList);

        if (bHasList)
        {
            unsigned int uiStripLengthSum = GetStripLengthSum();

            if (GetGroup())
            {
                m_pusStripLists = (unsigned short*)GetGroup()->Allocate(
                    uiStripLengthSum * sizeof(unsigned short));
            }
            else
            {
                m_pusStripLists = (unsigned short*)_NiMalloc(
                    uiStripLengthSum * sizeof(unsigned short), NiMemHint(0));
            }

            NiStreamLoadBinary(kStream, m_pusStripLists, uiStripLengthSum);
        }
    }
}

void NiTriStripsData::LinkObject(NiStream& kStream)
{
    NiTriBasedGeomData::LinkObject(kStream);
}

bool NiTriStripsData::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeomData::RegisterStreamables(kStream);
}

void NiTriStripsData::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeomData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usStrips);
    if (m_usStrips > 0)
    {
        NiStreamSaveBinary(kStream, m_pusStripLengths, m_usStrips);

        NiBool bHasList = (m_pusStripLists != NULL);
        NiStreamSaveBinary(kStream, bHasList);

        if (bHasList)
        {
            NiStreamSaveBinary(kStream, m_pusStripLists, GetStripLengthSum());
        }
    }
}

unsigned int NiTriStripsData::GetBlockAllocationSize() const
{
    unsigned int uiSize = (m_usStrips + GetStripLengthSum()) *
        sizeof(unsigned short);

    return NiTriBasedGeomData::GetBlockAllocationSize() + uiSize;
}
