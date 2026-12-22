#pragma inline_depth(4)

#ifndef NULL
#define NULL 0
#endif

typedef unsigned long size_t;
typedef unsigned char NiBool;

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

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* _NiMalloc(size_t stSize, const NiMemHint& kHint);
void _NiFree(void* pvMem);
#define NiFree(p) _NiFree(p)

class NiMemObject {
public:
    static inline void* operator new(size_t, void* pvMem) { return pvMem; }
    static void* operator new(size_t stSize, const NiMemHint& kHint);
    static void* operator new[](size_t stSize, const NiMemHint& kHint);
    static void operator delete(void* pvMem, size_t stElementSize);
    static void operator delete[](void* pvMem, size_t stElementSize);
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

class NiObjectGroup;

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

void NiStreamLoadBinary(NiStream& kStream, unsigned int& uiValue);
void NiStreamLoadBinary(NiStream& kStream, unsigned short& usValue);
void NiStreamLoadBinary(NiStream& kStream, unsigned short* pusValue, unsigned int uiCount);
void NiStreamLoadBinary(NiStream& kStream, NiBool& bValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned int& uiValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned short& usValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned short* pusValue, unsigned int uiCount);
void NiStreamSaveBinary(NiStream& kStream, const NiBool& bValue);

class NiTriShapeData : public NiTriBasedGeomData {
public:
    NiTriShapeData();
    virtual ~NiTriShapeData();
    virtual const void* GetRTTI() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void _pad17();
    virtual void _pad18();
    virtual void _pad19();
    virtual void GetTriangleIndices(unsigned short i, unsigned short& i0,
        unsigned short& i1, unsigned short& i2) const;
    inline void GetTriangleIndices_Inline(unsigned short i, unsigned short& i0,
        unsigned short& i1, unsigned short& i2) const
    {
        unsigned int j0 = 3 * i;
        unsigned int j1 = j0 + 1;
        unsigned int j2 = j1 + 1;
        i0 = m_pusTriList[j0];
        i1 = m_pusTriList[j1];
        i2 = m_pusTriList[j2];
    }

    static NiObject* CreateObject(const char** ppkArguments, unsigned int uiArgCount);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);

protected:
    unsigned int m_uiTriListLength;
    unsigned short* m_pusTriList;

    class SharedNormalArray : public NiMemObject {
    public:
        SharedNormalArray();
        unsigned short GetCount() { return m_usNumSharedNormals; }
        unsigned short* GetArray() { return m_pusSharedNormalIndexArray; }
        void SetArray(unsigned short usCount, unsigned short* aArray)
        {
            if (!usCount || !aArray)
            {
                m_usNumSharedNormals = 0;
                m_pusSharedNormalIndexArray = NULL;
            }
            else
            {
                m_usNumSharedNormals = usCount;
                m_pusSharedNormalIndexArray = aArray;
            }
        }
    private:
        unsigned short m_usNumSharedNormals;
        unsigned short* m_pusSharedNormalIndexArray;
    };

    SharedNormalArray* m_pkSharedNormals;
    unsigned short m_usSharedNormalsArraySize;

    class SNAMemBlock : public NiMemObject {
    public:
        SNAMemBlock(unsigned int uiSize)
        {
            m_pusBlock = (unsigned short*)_NiMalloc(uiSize * sizeof(unsigned short), NiMemHint(0));
            m_pusFreeBlock = m_pusBlock;
            m_uiBlockSize = uiSize;
            m_uiFreeBlockSize = uiSize;
            m_pkNext = 0;
        }
        inline ~SNAMemBlock()
        {
            _NiFree(m_pusBlock);
            delete m_pkNext;
        }
        unsigned short* m_pusBlock;
        unsigned short* m_pusFreeBlock;
        unsigned int m_uiBlockSize;
        unsigned int m_uiFreeBlockSize;
        SNAMemBlock* m_pkNext;
    };

    SNAMemBlock* m_pkSNAMemoryBlocks;
};

NiTriShapeData::NiTriShapeData()
{
    m_uiTriListLength = 0;
    m_pusTriList = 0;
    m_pkSharedNormals = 0;
    m_usSharedNormalsArraySize = 0;
    m_pkSNAMemoryBlocks = 0;
}

NiTriShapeData::~NiTriShapeData()
{
    _NiFree(m_pusTriList);

    delete m_pkSNAMemoryBlocks;

    delete[] m_pkSharedNormals;
}

void NiTriShapeData::GetTriangleIndices(unsigned short i, unsigned short& i0,
    unsigned short& i1, unsigned short& i2) const
{
    GetTriangleIndices_Inline(i, i0, i1, i2);
}

NiTriShapeData::SharedNormalArray::SharedNormalArray()
{
    m_usNumSharedNormals = 0;
    m_pusSharedNormalIndexArray = 0;
}

NiObject* NiTriShapeData::CreateObject(const char** ppkArguments,
    unsigned int uiArgCount)
{
    NiTriShapeData* pkObj = 0;
    if (uiArgCount == 2 && ppkArguments)
    {
        int* piID = (int*)ppkArguments[0];
        if (*piID == -1)
        {
            pkObj = (NiTriShapeData*)ppkArguments[1];
            unsigned int uiRefCount = pkObj->GetRefCount();
            NiRefObject* pkBase = pkObj;
            pkBase->~NiRefObject();
            new (pkObj) NiTriShapeData();
            for (unsigned int i = 0; i < uiRefCount; i++)
                pkObj->IncRefCount();
        }
    }
    if (!pkObj)
        pkObj = new (NiMemHint(0)) NiTriShapeData();
    return pkObj;
}

void NiTriShapeData::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeomData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiTriListLength);

    NiBool bHasList;
    NiStreamLoadBinary(kStream, bHasList);

    if (bHasList && m_uiTriListLength > 0)
    {
        m_pusTriList = (unsigned short*)_NiMalloc(m_uiTriListLength * sizeof(unsigned short), NiMemHint(0));
        NiStreamLoadBinary(kStream, m_pusTriList, m_uiTriListLength);
    }

    NiStreamLoadBinary(kStream, m_usSharedNormalsArraySize);
    if (m_usSharedNormalsArraySize != 0)
    {
        m_pkSharedNormals =
            new (NiMemHint(0)) SharedNormalArray[m_usSharedNormalsArraySize];

        m_pkSNAMemoryBlocks = new (NiMemHint(0)) SNAMemBlock(m_usSharedNormalsArraySize);

        for (unsigned short usI = 0; usI < m_usSharedNormalsArraySize; usI++)
        {
            unsigned short* pusArray = 0;
            unsigned short usCount;
            NiStreamLoadBinary(kStream, usCount);

            if (usCount != 0)
            {
                SNAMemBlock* pkBlock = m_pkSNAMemoryBlocks;
                while (pkBlock)
                {
                    if (usCount <= pkBlock->m_uiFreeBlockSize)
                        break;

                    pkBlock = pkBlock->m_pkNext;
                }

                if (pkBlock == NULL)
                {
                    pkBlock = new (NiMemHint(0)) SNAMemBlock(
                        m_pkSNAMemoryBlocks->m_uiBlockSize * 2);
                    pkBlock->m_pkNext = m_pkSNAMemoryBlocks;
                    m_pkSNAMemoryBlocks = pkBlock;
                }

                pusArray = pkBlock->m_pusFreeBlock;
                pkBlock->m_uiFreeBlockSize -= usCount;
                pkBlock->m_pusFreeBlock += usCount;

                NiStreamLoadBinary(kStream, pusArray, usCount);
            }

            m_pkSharedNormals[usI].SetArray(usCount, pusArray);
        }
    }
}

void NiTriShapeData::LinkObject(NiStream& kStream)
{
    NiTriBasedGeomData::LinkObject(kStream);
}

bool NiTriShapeData::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeomData::RegisterStreamables(kStream);
}

void NiTriShapeData::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeomData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiTriListLength);

    NiBool bHasList = (m_pusTriList != NULL);
    NiStreamSaveBinary(kStream, bHasList);

    if (bHasList)
    {
        NiStreamSaveBinary(kStream, m_pusTriList, m_uiTriListLength);
    }

    NiStreamSaveBinary(kStream, m_usSharedNormalsArraySize);
    for (unsigned short usI = 0; usI < m_usSharedNormalsArraySize; usI++)
    {
        unsigned short usCount = m_pkSharedNormals[usI].GetCount();
        NiStreamSaveBinary(kStream, usCount);
        if (usCount)
        {
            NiStreamSaveBinary(kStream, m_pkSharedNormals[usI].GetArray(),
                usCount);
        }
    }
}
