#ifndef NULL
#define NULL 0
#endif

extern "C" {
typedef unsigned long size_t;
size_t strlen(const char*);
char* strncpy(char*, const char*, size_t);
int OSDisableInterrupts();
int OSRestoreInterrupts(int level);
}

inline char* NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    size_t stSrcLen = strlen(pcSrc);
    size_t stWrite;
    if (stDestSize <= stSrcLen)
        stWrite = stDestSize;
    else
        stWrite = stSrcLen + 1;

    char* pcResult = strncpy(pcDest, pcSrc, stWrite);
    *(pcResult + stDestSize - 1) = '\0';
    return pcResult;
}

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* _NiMalloc(size_t stSize, const NiMemHint& kHint);
void _NiFree(void* pvMem);

inline unsigned int NiAtomicIncrement(unsigned int& uiValue)
{
    bool bEnabled = OSDisableInterrupts() != 0;
    unsigned int uiRet = ++uiValue;
    OSRestoreInterrupts(bEnabled);
    return uiRet;
}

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

class NiStream {
public:
    virtual ~NiStream();
    void LoadCString(char*& pcString);
    void SaveCString(const char* pcString);
};

class NiCloningProcess;

void NiStreamLoadBinary(NiStream& kStream, unsigned int& uiValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned int& uiValue);

class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual void* CreateClone();
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void ProcessClone();
    virtual void PostLinkObject(NiStream& kStream);
    virtual bool StreamCanSkip();
    virtual const void* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void* GetGroup() const;
    virtual void SetGroup(void* pkGroup);
    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
};

class NiExtraData : public NiObject {
public:
    NiExtraData();
    virtual ~NiExtraData();
    unsigned int m_kName;
    void CopyMembers(NiExtraData* pkDest, NiCloningProcess& kCloning);
    void LoadBinary(NiStream& kStream);
    void LinkObject(NiStream& kStream);
    bool RegisterStreamables(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
};

class NiStringsExtraData : public NiExtraData {
public:
    inline NiStringsExtraData() { m_ppcValue = NULL; m_uiSize = 0; }
    virtual ~NiStringsExtraData();
    virtual const void* GetRTTI() const;
    void CopyMembers(NiStringsExtraData* pDest, NiCloningProcess& kCloning);
    static NiObject* CreateObject(const char** ppkArguments, unsigned int uiArgCount);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);

protected:
    unsigned int m_uiSize;
    char** m_ppcValue;
};

void NiStringsExtraData::CopyMembers(NiStringsExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    if (m_ppcValue && (m_uiSize > 0))
    {
        pDest->m_uiSize = m_uiSize;

        pDest->m_ppcValue = (char**)_NiMalloc(m_uiSize * sizeof(char*), NiMemHint(0));

        for (unsigned int i = 0; i < m_uiSize; i++)
        {
            if (m_ppcValue[i])
            {
                size_t stLen = strlen(m_ppcValue[i]) + 1;
                pDest->m_ppcValue[i] = (char*)_NiMalloc(stLen * sizeof(char), NiMemHint(0));
                NiStrcpy(pDest->m_ppcValue[i], stLen, m_ppcValue[i]);
            }
            else
            {
                pDest->m_ppcValue[i] = NULL;
            }
        }
    }
    else
    {
        pDest->m_ppcValue = NULL;
        pDest->m_uiSize = 0;
    }
}

NiObject* NiStringsExtraData::CreateObject(const char** ppkArguments,
    unsigned int uiArgCount)
{
    NiStringsExtraData* pkObj = 0;
    if (uiArgCount == 2 && ppkArguments)
    {
        int* piID = (int*)ppkArguments[0];
        if (*piID == -1)
        {
            pkObj = (NiStringsExtraData*)ppkArguments[1];
            unsigned int uiRefCount = pkObj->GetRefCount();
            NiRefObject* pkBase = pkObj;
            pkBase->~NiRefObject();
            new (pkObj) NiStringsExtraData();
            for (unsigned int i = 0; i < uiRefCount; i++)
                pkObj->IncRefCount();
        }
    }
    if (!pkObj)
        pkObj = new (NiMemHint(0)) NiStringsExtraData();
    return pkObj;
}

NiStringsExtraData::~NiStringsExtraData()
{
    for (unsigned int i = 0; i < m_uiSize; i++)
    {
        _NiFree(m_ppcValue[i]);
    }
    _NiFree(m_ppcValue);
    m_ppcValue = NULL;
}

void NiStringsExtraData::LoadBinary(NiStream& kStream)
{
    NiExtraData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiSize);

    if (m_uiSize > 0)
    {
        m_ppcValue = (char**)_NiMalloc(m_uiSize * sizeof(char*), NiMemHint(0));
        for (unsigned int i = 0; i < m_uiSize; i++)
        {
            m_ppcValue[i] = 0;
            kStream.LoadCString(m_ppcValue[i]);
        }
    }
    else
    {
        m_ppcValue = NULL;
    }
}

void NiStringsExtraData::LinkObject(NiStream& kStream)
{
    NiExtraData::LinkObject(kStream);
}

bool NiStringsExtraData::RegisterStreamables(NiStream& kStream)
{
    return NiExtraData::RegisterStreamables(kStream);
}

void NiStringsExtraData::SaveBinary(NiStream& kStream)
{
    NiExtraData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiSize);

    for (unsigned int i = 0; i < m_uiSize; i++)
    {
        kStream.SaveCString(m_ppcValue[i]);
    }
}
