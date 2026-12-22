extern "C" {
typedef unsigned int size_t;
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

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual operator bool() const = 0;
    virtual void Seek(int iNumBytes) = 0;
    virtual unsigned int GetPosition() const;
    virtual void SetEndianSwap(bool bDoSwap) = 0;

    typedef unsigned int (*NIBINARYSTREAM_READFN)(
        NiBinaryStream* pkThis, void* pvBuffer, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);
    typedef unsigned int (*NIBINARYSTREAM_WRITEFN)(
        NiBinaryStream* pkThis, const void* pvBuffer, unsigned int uiBytes,
        unsigned int* puiComponentSizes, unsigned int uiNumComponents);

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

    unsigned int m_uiAbsoluteCurrentPos;
    NIBINARYSTREAM_READFN m_pfnRead;
    NIBINARYSTREAM_WRITEFN m_pfnWrite;
};

inline void NiBinaryStreamLoad(NiBinaryStream& is, void* pvValue,
    unsigned int uiNumEls, unsigned int* puiComponentSizes,
    unsigned int uiNumComponents = 1)
{
    unsigned int uiBytesToRead = 0;
    {
        for (unsigned int uiComp = 0; uiComp < uiNumComponents; uiComp++)
        {
            unsigned int uiElSize = puiComponentSizes[uiComp];
            uiBytesToRead += uiElSize;
        }
    }
    uiBytesToRead *= uiNumEls;
    is.BinaryRead(pvValue, uiBytesToRead, puiComponentSizes, uiNumComponents);
}

inline void NiBinaryStreamSave(NiBinaryStream& os, const void* pvValue,
    unsigned int uiNumEls, unsigned int* puiComponentSizes,
    unsigned int uiNumComponents)
{
    unsigned int uiBytesToWrite = 0;
    for (unsigned int uiComp = 0; uiComp < uiNumComponents; uiComp++)
    {
        unsigned int uiElSize = puiComponentSizes[uiComp];
        uiBytesToWrite += uiElSize;
    }
    uiBytesToWrite *= uiNumEls;
    os.BinaryWrite(pvValue, uiBytesToWrite, puiComponentSizes, uiNumComponents);
}

class NiStream
{
public:
    unsigned char m_pad0[0x488];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    inline NiBinaryStream& Istr() { return *m_pkIstr; }
    inline NiBinaryStream& Ostr() { return *m_pkOstr; }
};

void NiStreamLoadBinary(NiStream& kStream, unsigned int& uiValue);
void NiStreamLoadBinary(NiStream& kStream, unsigned short& usValue);
void NiStreamLoadBinary(NiStream& kStream, unsigned char& ucValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned int& uiValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned short& usValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned char& ucValue);

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& is, T* pValue,
    unsigned int uiNumEls = 1);
template <class T>
void NiBinaryStreamSave(NiBinaryStream& os, const T* pValue,
    unsigned int uiNumEls = 1);

template <class T>
void NiStreamLoadBinary(NiStream& kStream, T* pValue, unsigned int uiNumEls)
{
    NiBinaryStreamLoad(kStream.Istr(), pValue, uiNumEls);
}
template <class T>
void NiStreamSaveBinary(NiStream& kStream, const T* pValue, unsigned int uiNumEls)
{
    NiBinaryStreamSave(kStream.Ostr(), pValue, uiNumEls);
}

template <class T>
void NiStreamLoadBinary(NiStream& kStream, T* pValue, unsigned int uiNumEls,
    unsigned int* pauiComponentSizes, unsigned int uiNumComponents)
{
    NiBinaryStreamLoad(kStream.Istr(), pValue, uiNumEls,
        pauiComponentSizes, uiNumComponents);
}

inline void NiStreamSaveBinary(NiStream& kStream, const void* pValue,
    unsigned int uiNumEls, unsigned int* pauiComponentSizes,
    unsigned int uiNumComponents)
{
    NiBinaryStreamSave(kStream.Ostr(), pValue, uiNumEls, pauiComponentSizes,
        uiNumComponents);
}

struct NiMemHint
{
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* NiMalloc(size_t stSizeInBytes, const NiMemHint& kHint = NiMemHint(0));
void NiFree(void* pvMem);

class NiMemObject
{
public:
    static inline void* operator new(unsigned long, void* pvMem) { return pvMem; }
    static void* operator new(unsigned long stSize, const NiMemHint& kHint);
    static void* operator new[](unsigned long stSize, const NiMemHint& kHint);
    static void operator delete(void* pvMem, unsigned long stElementSize);
    static void operator delete[](void* pvMem, unsigned long stElementSize);
};

template <class T>
class NiTMallocInterface
{
public:
    inline static T* Allocate(unsigned int uiNumElements)
    {
        return (T*)NiMalloc(uiNumElements * sizeof(T));
    }
    inline static void Deallocate(T* pArray) { NiFree(pArray); }
};

template <class T, class TAlloc>
class NiTArray : public NiMemObject
{
public:
    inline NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1)
    {
        m_pBase = 0;
        m_usMaxSize = 0;
        m_usSize = 0;
        m_usESize = 0;
        m_usGrowBy = (unsigned short)(uiGrowBy & 0xFFFF);
        SetSize(uiMaxSize);
    }
    virtual ~NiTArray() { TAlloc::Deallocate(m_pBase); }
    inline unsigned int GetSize() const { return m_usSize; }
    inline T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }
    void RemoveAll();
    inline void SetSize(unsigned int uiMaxSize)
    {
        unsigned short usNewMaxSize = (unsigned short)(uiMaxSize & 0xFFFF);
        if (usNewMaxSize == m_usMaxSize)
        {
            return;
        }

        unsigned short i;
        if (usNewMaxSize < m_usSize)
        {
            for (i = usNewMaxSize; i < m_usSize; i++)
            {
                if (m_pBase[i] != T(0))
                {
                    m_pBase[i] = T(0);
                    m_usESize--;
                }
            }
            m_usSize = usNewMaxSize;
        }

        T* pSaveBase = m_pBase;
        m_usMaxSize = usNewMaxSize;
        if (usNewMaxSize > 0)
        {
            m_pBase = TAlloc::Allocate(m_usMaxSize);
            for (i = 0; i < m_usSize; i++)
            {
                m_pBase[i] = pSaveBase[i];
            }
            for (i = m_usSize; i < m_usMaxSize; i++)
            {
                m_pBase[i] = T(0);
            }
        }
        else
        {
            m_pBase = 0;
        }

        TAlloc::Deallocate(pSaveBase);
    }
    inline void SetAt(unsigned int uiIndex, const T& element)
    {
        unsigned short usIndex = (unsigned short)(uiIndex & 0xFFFF);
        if (usIndex >= m_usSize)
        {
            m_usSize = usIndex + 1;
            if (element != T(0))
            {
                m_usESize++;
            }
        }
        else
        {
            if (element != T(0))
            {
                if (m_pBase[usIndex] == T(0))
                {
                    m_usESize++;
                }
            }
            else
            {
                if (m_pBase[usIndex] != T(0))
                {
                    m_usESize--;
                }
            }
        }
        m_pBase[usIndex] = element;
    }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T, class TAlloc>
void NiTArray<T, TAlloc>::RemoveAll()
{
    for (unsigned short i = 0; i < m_usSize; i++)
    {
        m_pBase[i] = T(0);
    }
    m_usSize = 0;
    m_usESize = 0;
}

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
    virtual ~NiTPrimitiveArray() {}
};

template <class T>
NiTPrimitiveArray<T>::NiTPrimitiveArray(unsigned int uiMaxSize, unsigned int uiGrowBy)
    : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
{
}

class NiRefObject : public NiMemObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    inline void IncRefCount() { NiAtomicIncrement(m_uiRefCount); }
    inline unsigned int GetRefCount() const { return m_uiRefCount; }
};

class NiObject : public NiRefObject
{
public:
    NiObject();
    virtual ~NiObject();
    virtual const void* GetRTTI() const;
    virtual void* _pad01();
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
};

class NiGeometryData
{
public:
    enum Consistency
    {
        MUTABLE = 0x0000,
        STATIC = 0x4000,
        VOLATILE = 0x8000,
        CONSISTENCY_MASK = 0xF000
    };
};

#define MAX_STREAM_COMP_ARRAY_SIZE 25

class NiAdditionalGeometryData : public NiObject
{
public:
    enum
    {
        AGD_NITYPE_INVALID = 0,
        AGD_NITYPE_FLOAT1 = 1,
        AGD_NITYPE_FLOAT2,
        AGD_NITYPE_FLOAT3,
        AGD_NITYPE_FLOAT4,
        AGD_NITYPE_LONG1,
        AGD_NITYPE_LONG2,
        AGD_NITYPE_LONG3,
        AGD_NITYPE_LONG4,
        AGD_NITYPE_ULONG1,
        AGD_NITYPE_ULONG2,
        AGD_NITYPE_ULONG3,
        AGD_NITYPE_ULONG4,
        AGD_NITYPE_SHORT1,
        AGD_NITYPE_SHORT2,
        AGD_NITYPE_SHORT3,
        AGD_NITYPE_SHORT4,
        AGD_NITYPE_USHORT1,
        AGD_NITYPE_USHORT2,
        AGD_NITYPE_USHORT3,
        AGD_NITYPE_USHORT4,
        AGD_NITYPE_BYTE1,
        AGD_NITYPE_BYTE2,
        AGD_NITYPE_BYTE3,
        AGD_NITYPE_BYTE4,
        AGD_NITYPE_UBYTE1,
        AGD_NITYPE_UBYTE2,
        AGD_NITYPE_UBYTE3,
        AGD_NITYPE_UBYTE4,
        AGD_NITYPE_BLEND1,
        AGD_NITYPE_BLEND2,
        AGD_NITYPE_BLEND3,
        AGD_NITYPE_BLEND4,
        AGD_NITYPE_COUNT,
        AGD_NITYPE_CUSTOM
    };

    NiAdditionalGeometryData();
    virtual ~NiAdditionalGeometryData();

    static NiObject* CreateObject(const char** pcArguments = 0,
        unsigned int uiArgCount = 0);

    bool RemoveDataBlock(unsigned int uiIndex,
        bool bRemoveAssociatedStreams = true);
    unsigned int GetDataStreamCount();
    bool GetDataStream(unsigned int uiStreamIndex,
        unsigned char*& pucData, unsigned int& uiType,
        unsigned short& usCount, unsigned int& uiTotalSize,
        unsigned int& uiUnitSize, unsigned int& uiStride);
    bool RemoveDataStream(unsigned int uiStreamIndex);
    bool GetConsistency(unsigned int uiStreamIndex,
        NiGeometryData::Consistency& eConsistency) const;
    bool GetKeep(unsigned int uiStreamIndex, bool& bKeep) const;
    virtual const void* GetRTTI() const;
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);

protected:
    class NiAGDDataStream : public NiMemObject
    {
    private:
        unsigned char m_uFlags;
        bool GetBit(unsigned char uMask) const { return (m_uFlags & uMask) != 0; }

    public:
        NiAGDDataStream();

        unsigned int m_uiType;
        unsigned int m_uiUnitSize;
        unsigned int m_uiTotalSize;
        unsigned int m_uiStride;
        unsigned int m_uiBlockIndex;
        unsigned int m_uiBlockOffset;

        inline void SetConsistency(NiGeometryData::Consistency eConsistency)
        {
            unsigned char ucConsistency = ConvertFromConsistency(eConsistency);
            m_uFlags = static_cast<unsigned char>(
                (m_uFlags & ~AGD_CONSISTENCY_MASK) | ucConsistency);
        }
        inline NiGeometryData::Consistency GetConsistency() const
        {
            return ConvertToConsistency(static_cast<unsigned char>(m_uFlags & AGD_CONSISTENCY_MASK));
        }
        inline bool GetKeep() const { return GetBit(AGD_KEEP_MASK); }

        void LoadBinary(NiStream& kStream);
        void SaveBinary(NiStream& kStream);
        void FillInByteSizeArray(unsigned int* pauiDataArray,
            unsigned int& uiIndex, unsigned int uiArraySize);

    protected:
        enum
        {
            AGD_KEEP_MASK = 0x0001,
            AGD_MUTABLE = 0x0002,
            AGD_STATIC = 0x0003,
            AGD_VOLATILE = 0x0004,
            AGD_CONSISTENCY_MASK = 0x0006
        };

        inline NiGeometryData::Consistency ConvertToConsistency(
            unsigned char ucFlags) const
        {
            switch (ucFlags)
            {
                case AGD_MUTABLE:
                    return NiGeometryData::MUTABLE;
                case AGD_STATIC:
                    return NiGeometryData::STATIC;
                case AGD_VOLATILE:
                    return NiGeometryData::VOLATILE;
            }
            return NiGeometryData::STATIC;
        }
        inline unsigned char ConvertFromConsistency(
            NiGeometryData::Consistency eConsistency) const
        {
            switch (eConsistency)
            {
                case NiGeometryData::MUTABLE:
                    return AGD_MUTABLE;
                case NiGeometryData::STATIC:
                    return AGD_STATIC;
                case NiGeometryData::VOLATILE:
                    return AGD_VOLATILE;
                default:
                    return AGD_STATIC;
            }
        }
    };

    class NiAGDDataBlock : public NiMemObject
    {
    public:
        NiAGDDataBlock() : m_uiDataBlockSize(0), m_pucDataBlock(0) {}
        unsigned int m_uiDataBlockSize;
        unsigned char* m_pucDataBlock;

        void LoadBinary(NiStream& kStream, unsigned int uiBlockIdx,
            NiAGDDataStream* pkDataStreams, unsigned int uiNumStreams,
            unsigned short usVertexCount);
        void SaveBinary(NiStream& kStream, unsigned int uiBlockIdx,
            NiAGDDataStream* pkDataStreams, unsigned int uiNumStreams,
            unsigned short usVertexCount);
    };

    unsigned int m_uiRevID;
    unsigned short m_usVertexCount;
    unsigned int m_uiDataStreamCount;
    NiAGDDataStream* m_pkDataStreamEntries;
    NiTPrimitiveArray<NiAGDDataBlock*> m_aDataBlocks;
};

void NiAdditionalGeometryData::NiAGDDataStream::FillInByteSizeArray(
    unsigned int* pauiDataArray, unsigned int& uiIndex,
    unsigned int uiArraySize)
{
    switch (m_uiType)
    {
        case AGD_NITYPE_FLOAT4:
            pauiDataArray[uiIndex] = sizeof(float);
            uiIndex++;
        case AGD_NITYPE_FLOAT3:
            pauiDataArray[uiIndex] = sizeof(float);
            uiIndex++;
        case AGD_NITYPE_FLOAT2:
            pauiDataArray[uiIndex] = sizeof(float);
            uiIndex++;
        case AGD_NITYPE_FLOAT1:
            pauiDataArray[uiIndex] = sizeof(float);
            uiIndex++;
            break;

        case AGD_NITYPE_ULONG4:
        case AGD_NITYPE_LONG4:
            pauiDataArray[uiIndex] = sizeof(long);
            uiIndex++;
        case AGD_NITYPE_ULONG3:
        case AGD_NITYPE_LONG3:
            pauiDataArray[uiIndex] = sizeof(long);
            uiIndex++;
        case AGD_NITYPE_ULONG2:
        case AGD_NITYPE_LONG2:
            pauiDataArray[uiIndex] = sizeof(long);
            uiIndex++;
        case AGD_NITYPE_ULONG1:
        case AGD_NITYPE_LONG1:
            pauiDataArray[uiIndex] = sizeof(long);
            uiIndex++;
            break;

        case AGD_NITYPE_USHORT4:
        case AGD_NITYPE_SHORT4:
            pauiDataArray[uiIndex] = sizeof(short);
            uiIndex++;
        case AGD_NITYPE_USHORT3:
        case AGD_NITYPE_SHORT3:
            pauiDataArray[uiIndex] = sizeof(short);
            uiIndex++;
        case AGD_NITYPE_USHORT2:
        case AGD_NITYPE_SHORT2:
            pauiDataArray[uiIndex] = sizeof(short);
            uiIndex++;
        case AGD_NITYPE_USHORT1:
        case AGD_NITYPE_SHORT1:
            pauiDataArray[uiIndex] = sizeof(short);
            uiIndex++;
            break;

        case AGD_NITYPE_BLEND4:
        case AGD_NITYPE_UBYTE4:
        case AGD_NITYPE_BYTE4:
            pauiDataArray[uiIndex] = sizeof(char);
            uiIndex++;
        case AGD_NITYPE_BLEND3:
        case AGD_NITYPE_UBYTE3:
        case AGD_NITYPE_BYTE3:
            pauiDataArray[uiIndex] = sizeof(char);
            uiIndex++;
        case AGD_NITYPE_BLEND2:
        case AGD_NITYPE_UBYTE2:
        case AGD_NITYPE_BYTE2:
            pauiDataArray[uiIndex] = sizeof(char);
            uiIndex++;
        case AGD_NITYPE_BLEND1:
        case AGD_NITYPE_UBYTE1:
        case AGD_NITYPE_BYTE1:
            pauiDataArray[uiIndex] = sizeof(char);
            uiIndex++;
            break;
    }
}

void NiAdditionalGeometryData::NiAGDDataStream::LoadBinary(NiStream& kStream)
{
    NiStreamLoadBinary(kStream, m_uiType);
    NiStreamLoadBinary(kStream, m_uiUnitSize);
    NiStreamLoadBinary(kStream, m_uiTotalSize);
    NiStreamLoadBinary(kStream, m_uiStride);
    NiStreamLoadBinary(kStream, m_uiBlockIndex);
    NiStreamLoadBinary(kStream, m_uiBlockOffset);
    NiStreamLoadBinary(kStream, m_uFlags);
}

void NiAdditionalGeometryData::NiAGDDataStream::SaveBinary(NiStream& kStream)
{
    NiStreamSaveBinary(kStream, m_uiType);
    NiStreamSaveBinary(kStream, m_uiUnitSize);
    NiStreamSaveBinary(kStream, m_uiTotalSize);
    NiStreamSaveBinary(kStream, m_uiStride);
    NiStreamSaveBinary(kStream, m_uiBlockIndex);
    NiStreamSaveBinary(kStream, m_uiBlockOffset);
    NiStreamSaveBinary(kStream, m_uFlags);
}

void NiAdditionalGeometryData::NiAGDDataBlock::LoadBinary(NiStream& kStream,
    unsigned int, NiAGDDataStream*,
    unsigned int, unsigned short usVertexCount)
{
    NiStreamLoadBinary(kStream, m_uiDataBlockSize);
    m_pucDataBlock = (unsigned char*)NiMalloc(sizeof(unsigned char) * m_uiDataBlockSize);

    unsigned int auiCompArray[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsets[MAX_STREAM_COMP_ARRAY_SIZE];

    unsigned int uiNumBlocks;
    NiStreamLoadBinary(kStream, uiNumBlocks);

    NiStreamLoadBinary(kStream, auiBlockOffsets, uiNumBlocks);

    for (unsigned int um = 0; um < uiNumBlocks; um++)
    {
        unsigned int uiNumComps;
        NiStreamLoadBinary(kStream, uiNumComps);
        NiStreamLoadBinary(kStream, auiCompArray, uiNumComps);

        unsigned int uiBlockStart = auiBlockOffsets[um];
        void* pvBlockStart = m_pucDataBlock + uiBlockStart;

        NiStreamLoadBinary(kStream, pvBlockStart, usVertexCount,
            auiCompArray, uiNumComps);
    }
}

void NiAdditionalGeometryData::NiAGDDataBlock::SaveBinary(NiStream& kStream,
    unsigned int uiBlockIdx, NiAGDDataStream* pkDataStreams,
    unsigned int uiNumStreams, unsigned short usVertexCount)
{
    NiStreamSaveBinary(kStream, m_uiDataBlockSize);

    unsigned int auiCompArray[MAX_STREAM_COMP_ARRAY_SIZE];
    NiAGDDataStream* apkStreamArray[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsetIndices[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsets[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int uiEndIdx = 0;

    for (unsigned int ui = 0; ui < uiNumStreams; ui++)
    {
        if (pkDataStreams[ui].m_uiBlockIndex == uiBlockIdx)
        {
            apkStreamArray[uiEndIdx] = &pkDataStreams[ui];
            uiEndIdx++;
        }
    }

    for (unsigned int uj = 0; uj < uiEndIdx; uj++)
    {
        NiAGDDataStream* pkCurStream = apkStreamArray[uj];
        NiAGDDataStream* pkNextStream;
        for (unsigned int uk = 0; uk < uj; uk++)
        {
            pkNextStream = apkStreamArray[uk];
            if (pkNextStream->m_uiBlockOffset >
                pkCurStream->m_uiBlockOffset)
            {
                apkStreamArray[uk] = pkCurStream;
                pkCurStream = pkNextStream;
            }
        }
        apkStreamArray[uj] = pkCurStream;
    }

    unsigned int uiNumBlocks = 1;
    auiBlockOffsetIndices[0] = 0;
    auiBlockOffsets[0] = 0;
    NiAGDDataStream* pkLastStreamStart = apkStreamArray[0];
    for (unsigned int ul = 1; ul < uiEndIdx; ul++)
    {
        if (apkStreamArray[ul]->m_uiBlockOffset >
            pkLastStreamStart->m_uiTotalSize +
            pkLastStreamStart->m_uiBlockOffset)
        {
            auiBlockOffsetIndices[uiNumBlocks] = ul;
            auiBlockOffsets[uiNumBlocks] =
                apkStreamArray[ul]->m_uiBlockOffset;
            uiNumBlocks++;
            pkLastStreamStart = apkStreamArray[ul];
        }
    }
    auiBlockOffsetIndices[uiNumBlocks] = uiEndIdx;

    NiStreamSaveBinary(kStream, uiNumBlocks);
    NiStreamSaveBinary(kStream, auiBlockOffsets, uiNumBlocks);

    for (unsigned int um = 0; um < uiNumBlocks; um++)
    {
        unsigned int uiCompIndex = 0;
        unsigned int uiBlockStart = auiBlockOffsetIndices[um];
        unsigned int uiBlockEnd = auiBlockOffsetIndices[um + 1];
        for (unsigned int un = uiBlockStart; un < uiBlockEnd; un++)
        {
            apkStreamArray[un]->FillInByteSizeArray(auiCompArray,
                uiCompIndex, MAX_STREAM_COMP_ARRAY_SIZE);
        }

        unsigned int uiNumComps = uiCompIndex;
        NiStreamSaveBinary(kStream, uiNumComps);
        NiStreamSaveBinary(kStream, auiCompArray, uiNumComps);

        void* pvBlockStart = m_pucDataBlock +
            apkStreamArray[uiBlockStart]->m_uiBlockOffset;

        NiStreamSaveBinary(kStream, pvBlockStart, usVertexCount,
            auiCompArray, uiNumComps);
    }
}

NiAdditionalGeometryData::~NiAdditionalGeometryData()
{
    for (unsigned int i = 0; i < m_aDataBlocks.GetSize(); i++)
        RemoveDataBlock(i);

    if (!m_pkDataStreamEntries)
        return;

    delete[] m_pkDataStreamEntries;
}

bool NiAdditionalGeometryData::RemoveDataBlock(unsigned int uiIndex,
    bool bRemoveAssociatedStreams)
{
    NiAGDDataBlock* pkBlock = 0;
    if (uiIndex < m_aDataBlocks.GetSize())
        pkBlock = m_aDataBlocks.GetAt(uiIndex);

    if (pkBlock == 0)
        return false;

    NiFree(pkBlock->m_pucDataBlock);
    delete pkBlock;

    m_aDataBlocks.SetAt(uiIndex, 0);

    if (bRemoveAssociatedStreams)
    {
        for (unsigned int ui = 0; ui < m_uiDataStreamCount; ui++)
        {
            if (uiIndex == m_pkDataStreamEntries[ui].m_uiBlockIndex)
                RemoveDataStream(ui);
        }
    }
    return true;
}

bool NiAdditionalGeometryData::GetDataStream(unsigned int uiStreamIndex,
    unsigned char*& pucData, unsigned int& uiType, unsigned short& usCount,
    unsigned int& uiTotalSize, unsigned int& uiUnitSize,
    unsigned int& uiStride)
{
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiAGDDataStream* pkDataStream = &m_pkDataStreamEntries[uiStreamIndex];

    uiType = pkDataStream->m_uiType;

    if (uiType == AGD_NITYPE_INVALID)
        return false;

    usCount = this->m_usVertexCount;
    uiTotalSize = pkDataStream->m_uiTotalSize;
    uiUnitSize = pkDataStream->m_uiUnitSize;
    uiStride = pkDataStream->m_uiStride;

    if (pkDataStream->m_uiBlockIndex > m_aDataBlocks.GetSize())
        return false;

    NiAGDDataBlock* pkBlock =
        m_aDataBlocks.GetAt(pkDataStream->m_uiBlockIndex);

    if (pkBlock == 0 ||
        pkBlock->m_uiDataBlockSize < pkDataStream->m_uiBlockOffset)
    {
        return false;
    }

    pucData = pkBlock->m_pucDataBlock + pkDataStream->m_uiBlockOffset;
    return true;
}

bool NiAdditionalGeometryData::RemoveDataStream(unsigned int uiStreamIndex)
{
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiAGDDataStream* pkDataStream = &m_pkDataStreamEntries[uiStreamIndex];

    pkDataStream->m_uiType = AGD_NITYPE_INVALID;
    pkDataStream->m_uiTotalSize = 0;
    pkDataStream->m_uiUnitSize = 0;
    pkDataStream->m_uiStride = 0;
    pkDataStream->m_uiBlockIndex = 0;
    pkDataStream->m_uiBlockOffset = 0;
    return true;
}

NiAdditionalGeometryData::NiAGDDataStream::NiAGDDataStream() :
    m_uiType(AGD_NITYPE_INVALID), m_uiUnitSize(0),
    m_uiTotalSize(0), m_uiStride(0), m_uiBlockIndex(0), m_uiBlockOffset(0)
{
    m_uFlags = 0;
    SetConsistency(NiGeometryData::MUTABLE);
}

unsigned int NiAdditionalGeometryData::GetDataStreamCount()
{
    if (m_pkDataStreamEntries == 0)
        return 0;
    unsigned int uiCount = 0;
    for (unsigned int ui = 0; ui < m_uiDataStreamCount; ++ui)
    {
        if (m_pkDataStreamEntries[ui].m_uiType != AGD_NITYPE_INVALID)
            ++uiCount;
    }
    return uiCount;
}

bool NiAdditionalGeometryData::GetConsistency(unsigned int uiStreamIndex,
    NiGeometryData::Consistency& eConsistency) const
{
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiAGDDataStream* pkDataStream = &m_pkDataStreamEntries[uiStreamIndex];
    eConsistency = pkDataStream->GetConsistency();
    return true;
}

bool NiAdditionalGeometryData::GetKeep(unsigned int uiStreamIndex,
    bool& bKeep) const
{
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiAGDDataStream* pkDataStream = &m_pkDataStreamEntries[uiStreamIndex];
    bKeep = pkDataStream->GetKeep();
    return true;
}

inline NiAdditionalGeometryData::NiAdditionalGeometryData()
    : m_aDataBlocks(0, 1)
{
    m_uiRevID = 0;
    m_uiDataStreamCount = 0;
    m_pkDataStreamEntries = 0;
    m_usVertexCount = 0;
    m_aDataBlocks.RemoveAll();
}

NiObject* NiAdditionalGeometryData::CreateObject(const char** pcArguments,
    unsigned int uiArgCount)
{
    NiAdditionalGeometryData* pkData = 0;

    if (uiArgCount == 2 && pcArguments != 0 && *(const int*)pcArguments[0] == -1)
    {
        pkData = (NiAdditionalGeometryData*)pcArguments[1];
        unsigned int uiRefCount = pkData->GetRefCount();
        pkData->~NiAdditionalGeometryData();
        new (pkData) NiAdditionalGeometryData();
        for (unsigned int i = 0; i < uiRefCount; i++)
        {
            pkData->IncRefCount();
        }
    }

    if (pkData == 0)
    {
        pkData = new (NiMemHint(0)) NiAdditionalGeometryData();
    }

    return pkData;
}

template void NiTArray<NiAdditionalGeometryData::NiAGDDataBlock*, NiTMallocInterface<NiAdditionalGeometryData::NiAGDDataBlock*> >::RemoveAll();
template NiTPrimitiveArray<NiAdditionalGeometryData::NiAGDDataBlock*>::NiTPrimitiveArray(unsigned int, unsigned int);

void NiAdditionalGeometryData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usVertexCount);

    NiStreamLoadBinary(kStream, m_uiDataStreamCount);
    if (m_uiDataStreamCount > 0)
    {
        m_pkDataStreamEntries = new (NiMemHint(0)) NiAGDDataStream[m_uiDataStreamCount];
        for (unsigned int ui = 0; ui < m_uiDataStreamCount; ui++)
        {
            m_pkDataStreamEntries[ui].LoadBinary(kStream);
        }
    }

    unsigned int uiNumBlocks = 0;
    NiStreamLoadBinary(kStream, uiNumBlocks);
    m_aDataBlocks.SetSize(uiNumBlocks);
    for (unsigned int ui = 0; ui < uiNumBlocks; ui++)
    {
        unsigned char ucExists;
        NiStreamLoadBinary(kStream, ucExists);
        if (ucExists)
        {
            NiAGDDataBlock* pkBlock = new (NiMemHint(0)) NiAGDDataBlock();
            pkBlock->LoadBinary(kStream, ui, m_pkDataStreamEntries,
                m_uiDataStreamCount, m_usVertexCount);
            m_aDataBlocks.SetAt(ui, pkBlock);
        }
        else
        {
            m_aDataBlocks.SetAt(ui, 0);
        }
    }
}

void NiAdditionalGeometryData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

bool NiAdditionalGeometryData::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

void NiAdditionalGeometryData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usVertexCount);

    NiStreamSaveBinary(kStream, m_uiDataStreamCount);
    for (unsigned int ui = 0; ui < m_uiDataStreamCount; ui++)
    {
        m_pkDataStreamEntries[ui].SaveBinary(kStream);
    }

    unsigned int uiNumBlocks = m_aDataBlocks.GetSize();
    NiStreamSaveBinary(kStream, uiNumBlocks);
    for (unsigned int ui = 0; ui < m_aDataBlocks.GetSize(); ui++)
    {
        NiAGDDataBlock* pkBlock = m_aDataBlocks.GetAt(ui);
        unsigned char ucExists = pkBlock != 0;
        NiStreamSaveBinary(kStream, ucExists);
        if (ucExists)
        {
            pkBlock->SaveBinary(kStream, ui, m_pkDataStreamEntries,
                m_uiDataStreamCount, m_usVertexCount);
        }
    }
}
