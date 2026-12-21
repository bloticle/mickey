typedef unsigned long size_t;
typedef unsigned char NiUInt8;
typedef unsigned short NiUInt16;
typedef unsigned int NiUInt32;
typedef int NiInt32;

#define NULL 0
#define USHRT_MAX 0xFFFF
#define _MAX_PATH 1024
#define NI_MAX_PATH _MAX_PATH
#define NiOutputDebugString(x) ((void)0)

extern "C" {
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int enable);
void* memcpy(void*, const void*, size_t);
}

inline void NiMemcpy(void* pvDest, const void* pvSrc, size_t stCount) {
    memcpy(pvDest, pvSrc, stCount);
}

inline int NiMax(int a, int b) { return (a > b) ? a : b; }
inline int NiMin(int a, int b) { return (a < b) ? a : b; }

inline NiUInt32 NiAtomicIncrement(NiUInt32& uiValue) {
    bool bOld = OSDisableInterrupts();
    NiUInt32 uiNew = ++uiValue;
    OSRestoreInterrupts(bOld);
    return uiNew;
}

inline NiUInt32 NiAtomicDecrement(NiUInt32& uiValue) {
    bool bOld = OSDisableInterrupts();
    NiUInt32 uiNew = --uiValue;
    OSRestoreInterrupts(bOld);
    return uiNew;
}

struct NiMemHint {
    enum Bits { NONE = 0 };
    unsigned int m_uiRaw;
    inline NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
    NiMemHint(Bits eValue);
};

void* NiMalloc(size_t stSizeInBytes, const NiMemHint& kHint = NiMemHint(0));
void NiFree(void* pvMem);
int NiSprintf(char* pcDest, size_t stDestSize, const char* pcFormat, ...);

class NiMemObject {
public:
    static void* operator new(size_t stSize, NiMemHint kHint);
    static void* operator new[](size_t stSize, NiMemHint kHint);
    static void operator delete(void* pvMem, size_t stElementSize);
    static void operator delete[](void* pvMem, size_t stElementSize);
};

template <class T>
class NiTMallocInterface {
public:
    static inline T* Allocate(unsigned int uiNumElements) {
        return (T*)NiMalloc(sizeof(T) * uiNumElements);
    }
    static inline void Deallocate(T* pArray) {
        NiFree(pArray);
    }
};

template <class T>
class NiTNewInterface {
public:
    static inline T* Allocate(unsigned int uiNumElements) {
        return new(NiMemHint(0)) T[uiNumElements];
    }
    static inline void Deallocate(T* pArray) {
        delete[] pArray;
    }
};

template <class T, class TAlloc>
class NiTSet : public NiMemObject {
public:
    NiTSet(unsigned int uiInitialSize = 0);
    inline ~NiTSet() { TAlloc::Deallocate(m_pBase); }
    inline unsigned int GetSize() const { return m_uiUsed; }
    inline const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    inline T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }
    unsigned int Add(const T& element);
    inline void RemoveAll() { m_uiUsed = 0; }
protected:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

template <class T>
class NiTPrimitiveSet : public NiTSet<T, NiTMallocInterface<T> > {
public:
    inline NiTPrimitiveSet(unsigned int uiInitialSize = 0)
        : NiTSet<T, NiTMallocInterface<T> >(uiInitialSize) {}
};

template <class T>
class NiTObjectSet : public NiTSet<T, NiTNewInterface<T> > {
public:
    inline NiTObjectSet(unsigned int uiInitialSize = 0)
        : NiTSet<T, NiTNewInterface<T> >(uiInitialSize) {}
};

template <class T>
class NiTPrimitiveSetOOL : public NiMemObject {
public:
    unsigned int GetSize() const;
    T& GetAt(unsigned int uiIndex);
    unsigned int Add(const T& element);
    void OrderedRemoveAt(unsigned int uiIndex);
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

class NiRTTI;
class NiGlobalStringTable {
public:
    static void IncRefCount(const char*& pcHandle);
    static void DecRefCount(const char*& pcHandle);
};

class NiFixedString {
public:
    inline NiFixedString(const NiFixedString& kString) {
        NiGlobalStringTable::IncRefCount((const char*&)kString.m_kHandle);
        m_kHandle = kString.m_kHandle;
    }
    inline ~NiFixedString() {
        NiGlobalStringTable::DecRefCount(m_kHandle);
    }
    NiFixedString& operator=(const NiFixedString& kString);
protected:
    const char* m_kHandle;
};

class NiCommonSemantics {
public:
    enum Enumeration {
        E_INDEX = 16,
        E_TRANSFORMS = 27,
        E_INSTANCETRANSFORMS = 28,
        E__EnumerationCount = 30
    };
    static inline const NiFixedString& INDEX() { return ms_kStrings[E_INDEX]; }
    static inline const NiFixedString& TRANSFORMS() { return ms_kStrings[E_TRANSFORMS]; }
    static inline const NiFixedString& INSTANCETRANSFORMS() { return ms_kStrings[E_INSTANCETRANSFORMS]; }
protected:
    static NiFixedString ms_kStrings[E__EnumerationCount];
};

class NiSystemDesc {
public:
    enum RendererID {
        RENDERER_PS3 = 0,
        RENDERER_XENON = 1,
        RENDERER_GENERIC = 5
    };
    static const NiSystemDesc& GetSystemDesc() { return *ms_pkSystemDesc; }
    inline bool GetToolMode() const { return m_bToolMode; }
    inline RendererID GetToolModeRendererID() const { return m_eToolModeRendererID; }
protected:
    unsigned char m_pad[0x10];
    bool m_bToolMode;
    RendererID m_eToolModeRendererID;
    static NiSystemDesc* ms_pkSystemDesc;
};

class NiRenderer {
public:
    enum { CAPS_HARDWAREINSTANCING = 0x20 };
    static NiRenderer* GetRenderer() { return ms_pkRenderer; }
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual unsigned int GetFlags() = 0;
protected:
    static NiRenderer* ms_pkRenderer;
};

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    inline void IncRefCount() { NiAtomicIncrement(m_uiRefCount); }
    inline void DecRefCount() {
        if (NiAtomicDecrement(m_uiRefCount) == 0)
            DeleteThis();
    }
protected:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    inline NiPointer(T* pObject = (T*)0) {
        m_pObject = pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    inline NiPointer(const NiPointer& ptr) {
        m_pObject = ptr.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    inline ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    inline operator T*() const { return m_pObject; }
    inline T* operator->() const { return m_pObject; }
protected:
    T* m_pObject;
};

class NiPrimitiveType {
public:
    enum Type {
        PRIMITIVE_TRIANGLES,
        PRIMITIVE_TRISTRIPS,
        PRIMITIVE_LINES,
        PRIMITIVE_LINESTRIPS,
        PRIMITIVE_QUADS,
        PRIMITIVE_POINTS,
        PRIMITIVE_MAX
    };
};

#define NIENCODE_DSEF(i, count, size) \
    (((count << 16) & 0x00FF0000) | ((size << 8) & 0x0000FF00) | (i & 0x000000FF))

class NiDataStreamElement : public NiMemObject {
public:
    enum Format {
        F_UNKNOWN = NIENCODE_DSEF(0, 0, 0),
        F_UINT16_1 = NIENCODE_DSEF(21, 1, 2),
        F_UINT32_1 = NIENCODE_DSEF(37, 1, 4),
        F_FLOAT32_4 = NIENCODE_DSEF(56, 4, 4)
    };
    NiDataStreamElement();
    inline Format GetFormat() const { return m_eFormat; }
    void SetFormat(Format eFormat);
    void SetOffset(NiUInt32 uiOffset);
    static size_t SizeOfFormat(Format eFormat);
protected:
    unsigned int m_uiOffset;
    Format m_eFormat;
};

class NiDataStreamElementSet : public NiTObjectSet<NiDataStreamElement> {
public:
    inline NiDataStreamElementSet() : NiTObjectSet<NiDataStreamElement>(0), m_uiStride(0) {}
    inline void AddElement(NiDataStreamElement::Format eFormat) {
        NiDataStreamElement kElement;
        kElement.SetFormat(eFormat);
        kElement.SetOffset(m_uiStride);
        m_uiStride = (NiUInt32)(m_uiStride + NiDataStreamElement::SizeOfFormat(eFormat));
        Add(kElement);
    }
    NiUInt32 m_uiStride;
};

class NiDataStream : public NiObject {
public:
    enum Access {
        ACCESS_CPU_READ = 0x01,
        ACCESS_CPU_WRITE_MUTABLE = 0x04,
        ACCESS_CPU_WRITE_VOLATILE = 0x08,
        ACCESS_GPU_READ = 0x10,
        ACCESS_CPU_WRITE_STATIC_INITIALIZED = 0x40
    };
    enum Usage {
        USAGE_VERTEX_INDEX = 0,
        USAGE_VERTEX = 1
    };
    enum LockType {
        LOCK_READ = 0x01,
        LOCK_WRITE = 0x02
    };
    class Region : public NiMemObject {
    public:
        inline Region() : m_uiStartIndex(0), m_uiRange(0) {}
        inline Region(NiUInt32 uiStartIndex, NiUInt32 uiRange)
            : m_uiStartIndex(uiStartIndex), m_uiRange(uiRange) {}
        inline void SetStartIndex(NiUInt32 uiStartIndex) { m_uiStartIndex = uiStartIndex; }
        inline NiUInt32 GetStartIndex() const { return m_uiStartIndex; }
        inline void SetRange(NiUInt32 uiRange) { m_uiRange = uiRange; }
        inline NiUInt32 GetRange() const { return m_uiRange; }
        inline NiUInt32 ComputeSizeInBytes(NiUInt32 uiStride) const { return m_uiRange * uiStride; }
    protected:
        NiUInt32 m_uiStartIndex;
        NiUInt32 m_uiRange;
    };

    static NiDataStream* CreateSingleElementDataStream(
        NiDataStreamElement::Format eFormat,
        NiUInt32 uiCount,
        NiUInt8 uiAccessMask,
        Usage eUsage,
        const void* pvSource = NULL,
        bool bCreateRegion0 = true,
        bool bForceCreateToolDS = false);

    static NiDataStream* CreateDataStream(
        const NiDataStreamElementSet& kElements,
        NiUInt32 uiCount,
        NiUInt8 uiAccessMask,
        Usage eUsage,
        bool bForceCreateToolDS = false);

    inline NiUInt32 GetRegionCount() const { return m_kRegions.GetSize(); }
    inline const Region& GetRegion(NiUInt32 uiRegion) const { return m_kRegions.GetAt(uiRegion); }
    inline Region& GetRegion(NiUInt32 uiRegion) { return m_kRegions.GetAt(uiRegion); }
    inline NiUInt32 AddRegion(const Region& kRegion) { return m_kRegions.Add(kRegion); }
    inline void RemoveAllRegions() { m_kRegions.RemoveAll(); }
    inline NiUInt32 GetElementDescCount() const { return m_kElements.GetSize(); }
    inline const NiDataStreamElement& GetElementDescAt(NiUInt32 ui) const { return m_kElements.GetAt(ui); }
    inline NiUInt32 GetTotalCount() const { return m_uiSize / m_kElements.m_uiStride; }
    inline NiUInt8 GetAccessMask() const { return m_uiAccessMask; }
    inline void SetStreamable(bool bStreamable) { m_bStreamable = bStreamable; }
    inline bool GetLocked() const { return m_bLocked; }

    void* Lock(NiUInt8 uiLockMask);
    void* LockRegion(NiUInt32 uiRegionIdx, NiUInt8 uiLockMask);
    inline void Unlock(NiUInt8 uiLockMask) {
        if (GetLocked())
            UnlockImpl(uiLockMask);
    }

    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26();
    virtual NiUInt32 GetStride() const;
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    virtual void UnlockImpl(NiUInt8 uiLockMask) = 0;

protected:
    unsigned char m_pad0[0x8];
    NiTPrimitiveSet<Region> m_kRegions;
    NiDataStreamElementSet m_kElements;
    NiUInt32 m_uiSize;
    Usage m_eUsage;
    NiUInt8 m_uiAccessMask;
    NiUInt8 m_uiLockFlags;
    bool m_bLocked;
    bool m_bStreamable;
};

class NiDataStreamRef : public NiMemObject {
public:
    NiDataStreamRef();
    ~NiDataStreamRef();
    inline NiDataStream* GetDataStream() { return m_spDataStream; }
    inline const NiDataStream* GetDataStream() const { return m_spDataStream; }
    void SetDataStream(NiDataStream* pkDataStream);
    inline void SetPerInstance(bool bIsPerInstance) { m_bIsPerInstance = bIsPerInstance; }
    inline NiUInt32 GetTotalCount() const { return m_spDataStream->GetTotalCount(); }
    inline NiUInt32 GetElementDescCount() const { return m_spDataStream->GetElementDescCount(); }
    inline const NiDataStreamElement& GetElementDescAt(NiUInt32 ui) const {
        return m_spDataStream->GetElementDescAt(ui);
    }
    inline NiUInt32 RemapSubmeshToRegion(NiUInt32 uiSubmeshIdx) const {
        return m_puiSubmeshToRegionIndexMap[uiSubmeshIdx];
    }
    inline NiDataStream::Region& GetRegionForSubmesh(NiUInt32 uiSubmeshIdx) {
        NiUInt32 uiRegionIdx = RemapSubmeshToRegion(uiSubmeshIdx);
        return m_spDataStream->GetRegion(uiRegionIdx);
    }
    inline const NiDataStream::Region& GetRegionForSubmesh(NiUInt32 uiSubmeshIdx) const {
        NiUInt32 uiRegionIdx = RemapSubmeshToRegion(uiSubmeshIdx);
        return m_spDataStream->GetRegion(uiRegionIdx);
    }
    void SetSubmeshCount(NiUInt32 uiSubmeshCount, NiUInt16 uiDefaultRegionIdx = 0xFFFF);
    void BindRegionToSubmesh(NiUInt32 uiSubmeshIdx, const NiDataStream::Region& kRegion);
    inline void BindSemanticToElementDescAt(NiUInt32 uiElementDescIdx, const NiFixedString& kSemantic,
        NiUInt32 uiSemanticIndex) {
        m_pkSemantics[uiElementDescIdx].m_kName = kSemantic;
        m_pkSemantics[uiElementDescIdx].m_uiIndex = uiSemanticIndex;
    }
protected:
    struct Semantic {
        NiFixedString m_kName;
        NiUInt32 m_uiIndex;
    };
    NiPointer<NiDataStream> m_spDataStream;
    NiUInt16* m_puiSubmeshToRegionIndexMap;
    Semantic* m_pkSemantics;
    bool m_bIsPerInstance;
};

class NiPoint3 {
public:
    inline NiPoint3() {}
    inline NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    float x, y, z;
};

void NiPoint3Scale_Wii(float fScalar, const NiPoint3* pkIn, NiPoint3* pkOut);
void NiPoint3Add_Wii(const NiPoint3* pkA, const NiPoint3* pkB, NiPoint3* pkOut);

inline NiPoint3 operator*(float fScalar, const NiPoint3& kIn) {
    NiPoint3 kOut;
    NiPoint3Scale_Wii(fScalar, &kIn, &kOut);
    return kOut;
}

inline NiPoint3 operator+(const NiPoint3& kA, const NiPoint3& kB) {
    NiPoint3 kOut;
    NiPoint3Add_Wii(&kA, &kB, &kOut);
    return kOut;
}

class NiPoint4 {
public:
    inline float X() const { return m_afPt[0]; }
    inline float Y() const { return m_afPt[1]; }
    inline float Z() const { return m_afPt[2]; }
    inline float W() const { return m_afPt[3]; }
protected:
    float m_afPt[4];
};

class NiMatrix3 {
public:
    inline void SetRow(unsigned int uiRow, const NiPoint3& kRow) {
        m_pEntry[uiRow][0] = kRow.x;
        m_pEntry[uiRow][1] = kRow.y;
        m_pEntry[uiRow][2] = kRow.z;
    }
    inline NiPoint3 operator*(const NiPoint3& pt) const {
        return NiPoint3(
            m_pEntry[0][0] * pt.x + m_pEntry[0][1] * pt.y + m_pEntry[0][2] * pt.z,
            m_pEntry[1][0] * pt.x + m_pEntry[1][1] * pt.y + m_pEntry[1][2] * pt.z,
            m_pEntry[2][0] * pt.x + m_pEntry[2][1] * pt.y + m_pEntry[2][2] * pt.z);
    }
protected:
    float m_pEntry[3][3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound {
public:
    inline void Update(const NiBound& bound, const NiTransform& xform) {
        m_kCenter = xform.m_fScale * (xform.m_Rotate * bound.m_kCenter) + xform.m_Translate;
        m_fRadius = xform.m_fScale * bound.m_fRadius;
    }
    void Merge(const NiBound* pkBound);
protected:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiMeshModifier;
class NiMeshHWInstance;
class NiInstancingMeshModifier {
public:
    static const NiRTTI ms_RTTI;
    void RemoveMeshInstance(NiMeshHWInstance* pkHWInstance);
};

class NiMesh {
public:
    bool FindStreamRefAndElementBySemantic(
        const NiFixedString& kSemantic,
        NiUInt32 uiSemanticIndex,
        NiDataStreamElement::Format eFormat,
        NiDataStreamRef*& pkFound,
        NiDataStreamElement& kElement) const;

    inline NiDataStreamRef* FindStreamRef(
        const NiFixedString& kSemantic,
        NiUInt32 uiSemanticIndex = 0,
        NiDataStreamElement::Format eFormat = NiDataStreamElement::F_UNKNOWN) const {
        NiDataStreamRef* pkFound = NULL;
        NiDataStreamElement kElement;
        if (FindStreamRefAndElementBySemantic(kSemantic, uiSemanticIndex, eFormat,
            pkFound, kElement))
            return pkFound;
        return NULL;
    }

    inline bool GetInstanced() const { return m_bInstanced; }
    inline void SetInstanced(bool bInstanced) {
        if (m_bInstanced == bInstanced)
            return;
        m_bInstanced = bInstanced;
        SetMaterialNeedsUpdate(true);
    }
    inline NiDataStreamRef* GetBaseInstanceStream() { return m_pkBaseInstanceStream; }
    inline const NiDataStreamRef* GetBaseInstanceStream() const { return m_pkBaseInstanceStream; }
    inline NiDataStreamRef* GetVisibleInstanceStream() { return m_pkVisibleInstanceStream; }
    inline const NiDataStreamRef* GetVisibleInstanceStream() const { return m_pkVisibleInstanceStream; }
    inline void SetVisibleInstanceStream(NiDataStreamRef* pkStream) { m_pkVisibleInstanceStream = pkStream; }
    inline NiPrimitiveType::Type GetPrimitiveType() const { return m_ePrimitiveType; }
    inline NiUInt32 GetSubmeshCount() const { return m_usSubmeshCount; }
    inline void SetSubmeshCount(NiUInt32 uiCount, NiUInt32 uiDefaultRegionIdx = 0) {
        m_usSubmeshCount = (NiUInt16)uiCount;
        for (NiUInt32 ui = 0; ui < m_kDataStreams.m_uiUsed; ui++) {
            m_kDataStreams.m_pBase[ui]->SetSubmeshCount(uiCount, uiDefaultRegionIdx);
        }
    }
    inline const NiBound& GetModelBound() const { return m_kBound; }
    inline void SetWorldBound(const NiBound& kWorldBound) { m_kWorldBound = kWorldBound; }

    void SetMaterialNeedsUpdate(bool bNeedsUpdate);
    NiMeshModifier* GetModifierByType(const NiRTTI* pkRTTI) const;
    inline NiDataStreamRef* AddStreamRef() {
        NiDataStreamRef* pkRef = new(NiMemHint(NiMemHint::NONE)) NiDataStreamRef();
        m_kDataStreams.Add(pkRef);
        pkRef->SetSubmeshCount(m_usSubmeshCount);
        return pkRef;
    }
    inline void RemoveStreamRef(const NiDataStreamRef* pkRef) {
        for (NiUInt32 ui = 0; ui < m_kDataStreams.GetSize(); ui++) {
            if (m_kDataStreams.GetAt(ui) == pkRef) {
                delete pkRef;
                m_kDataStreams.OrderedRemoveAt(ui);
                break;
            }
        }
    }
    void DetachModifier(NiMeshModifier* pkModifier);
    void RemoveModifier(NiMeshModifier* pkModifier);

protected:
    unsigned char m_pad0[0x20];
    NiBound m_kWorldBound;
    unsigned char m_pad1[0xB4];
    NiBound m_kBound;
    NiTPrimitiveSetOOL<NiDataStreamRef*> m_kDataStreams;
    unsigned char m_pad2[0x2C];
    NiDataStreamRef* m_pkBaseInstanceStream;
    NiDataStreamRef* m_pkVisibleInstanceStream;
    bool m_bInstanced;
    NiPrimitiveType::Type m_ePrimitiveType;
    unsigned char m_pad3[0x4];
    NiUInt16 m_usSubmeshCount;
};

class NiInstancingUtilities {
public:
    static bool InstancingIndexDuplicationRequired();
    static void ValidateInstancingData(NiMesh* pkMesh);
    static bool RemoveMeshInstance(NiMesh* pkMesh, NiMeshHWInstance* pkHWInstance);
    static NiUInt32 GetTotalIndexCount(NiDataStream* pkIndexDataStream);
    static bool DisableMeshInstancing(NiMesh* pkMesh);
    static bool CreateDuplicateIndexDataStream(
        NiMesh* pkMesh, NiDataStreamRef* pkIndexStreamRef,
        NiUInt32 uiTotalIndexCount, NiUInt32 uiTransformsPerSubmesh,
        NiUInt32 uiMaxTransforms, void* pvIndexData = NULL,
        NiUInt32 uiIndexCount = 0,
        NiDataStreamElement::Format eInIndexFormat = NiDataStreamElement::F_UINT32_1);
    static void SetupTransformStreamRegions(NiMesh* pkMesh,
        NiFixedString kTransformSemantic, NiUInt32 uiSubmeshCount,
        NiUInt32 uiTransformsPerSubmesh, NiUInt32 uiMaxTransforms);
    static void* GetAllIndexData(NiMesh* pkMesh, NiUInt32 uiTotalIndexCount);
    static bool DestroyDuplicatedIndexData(NiMesh* pkMesh, NiDataStreamRef* pkIndexStreamRef);
    static bool DuplicateIndexData(void* pvSourceData, void* pvDestData,
        const NiDataStream* pkSourceDataStream,
        NiDataStreamElement::Format eInFormat,
        NiDataStreamElement::Format eOutFormat,
        NiUInt32 uiFrequency, NiUInt32 uiMaxDuplications,
        NiUInt32 ePrimitiveType);
    static NiDataStreamRef* CreateCollectorDataStream(NiMesh* pkMesh, NiUInt32 uiMaxDuplications);
    static bool ComputeWorldBound(NiMesh* pkMesh);
    static const NiUInt32 GetActiveInstanceCount(const NiMesh* pkMesh);
    static const NiUInt32 GetMaxInstanceCount(const NiMesh* pkMesh);
    static const NiUInt32 GetTransformsPerSubmesh(const NiMesh* pkMesh);
};

bool NiInstancingUtilities::InstancingIndexDuplicationRequired()
{
    if (NiSystemDesc::GetSystemDesc().GetToolMode())
    {
        NiSystemDesc::RendererID eRendererID =
            NiSystemDesc::GetSystemDesc().GetToolModeRendererID();
        if (eRendererID == NiSystemDesc::RENDERER_GENERIC ||
            eRendererID == NiSystemDesc::RENDERER_PS3 ||
            eRendererID == NiSystemDesc::RENDERER_XENON)
        {
            return true;
        }
    }
    return false;
}

void NiInstancingUtilities::ValidateInstancingData(NiMesh* pkMesh)
{
    if (!NiRenderer::GetRenderer() ||
        !(NiRenderer::GetRenderer()->GetFlags() & NiRenderer::CAPS_HARDWAREINSTANCING))
    {
        DisableMeshInstancing(pkMesh);
        return;
    }

    NiDataStreamRef* pkIndexStreamRef = pkMesh->FindStreamRef(NiCommonSemantics::INDEX());
    bool bIndexDuplicationRequired = InstancingIndexDuplicationRequired();
    bool bIsIndexDataDuplicated = pkIndexStreamRef->GetDataStream()->GetRegionCount() == 3;

    if (bIsIndexDataDuplicated != bIndexDuplicationRequired)
    {
        if (bIndexDuplicationRequired)
        {
            NiUInt32 uiTotalIndexCount = GetTotalIndexCount(pkIndexStreamRef->GetDataStream());

            if (pkMesh->GetPrimitiveType() == NiPrimitiveType::PRIMITIVE_TRISTRIPS)
                uiTotalIndexCount += 2;
            else if (pkMesh->GetPrimitiveType() == NiPrimitiveType::PRIMITIVE_LINESTRIPS)
                uiTotalIndexCount += 1;

            NiUInt32 uiMaxTransforms = GetMaxInstanceCount(pkMesh);

            NiUInt32 uiTransformsPerSubmesh =
                NiMax(uiTotalIndexCount, 65536) / uiTotalIndexCount;
            uiTransformsPerSubmesh =
                NiMin((int)uiTransformsPerSubmesh, (int)uiMaxTransforms);

            CreateDuplicateIndexDataStream(pkMesh, pkIndexStreamRef,
                uiTotalIndexCount, uiTransformsPerSubmesh, uiMaxTransforms);

            NiUInt32 uiRequiredSubmeshes = uiMaxTransforms / uiTransformsPerSubmesh;
            if (uiMaxTransforms % uiTransformsPerSubmesh)
                uiRequiredSubmeshes++;

            NiDataStreamRef* pkBaseStreamRef = pkMesh->GetBaseInstanceStream();
            pkBaseStreamRef->GetDataStream()->RemoveAllRegions();

            NiDataStreamRef* pkVisStreamRef = pkMesh->GetVisibleInstanceStream();
            pkVisStreamRef->GetDataStream()->RemoveAllRegions();

            SetupTransformStreamRegions(pkMesh, NiCommonSemantics::TRANSFORMS(),
                uiRequiredSubmeshes, uiTransformsPerSubmesh, uiMaxTransforms);

            SetupTransformStreamRegions(pkMesh, NiCommonSemantics::INSTANCETRANSFORMS(),
                uiRequiredSubmeshes, uiTransformsPerSubmesh, uiMaxTransforms);

            pkMesh->SetSubmeshCount(uiRequiredSubmeshes);
        }
        else
        {
            NiUInt32 uiMaxTransforms = GetMaxInstanceCount(pkMesh);
            DestroyDuplicatedIndexData(pkMesh, pkIndexStreamRef);

            NiDataStreamRef* pkBaseStreamRef = pkMesh->GetBaseInstanceStream();
            pkBaseStreamRef->GetDataStream()->RemoveAllRegions();

            NiDataStreamRef* pkVisStreamRef = pkMesh->GetVisibleInstanceStream();
            pkVisStreamRef->GetDataStream()->RemoveAllRegions();

            SetupTransformStreamRegions(pkMesh, NiCommonSemantics::TRANSFORMS(),
                1, uiMaxTransforms, uiMaxTransforms);

            SetupTransformStreamRegions(pkMesh, NiCommonSemantics::INSTANCETRANSFORMS(),
                1, uiMaxTransforms, uiMaxTransforms);
        }
    }
}

bool NiInstancingUtilities::RemoveMeshInstance(NiMesh* pkMesh,
    NiMeshHWInstance* pkHWInstance)
{
    if (!pkMesh || !pkMesh->GetInstanced())
        return false;

    NiMeshModifier* pkModifier = pkMesh->GetModifierByType(&NiInstancingMeshModifier::ms_RTTI);
    if (pkModifier)
    {
        NiInstancingMeshModifier* pkInstModifier = (NiInstancingMeshModifier*)pkModifier;
        pkInstModifier->RemoveMeshInstance(pkHWInstance);
    }
    return true;
}

NiUInt32 NiInstancingUtilities::GetTotalIndexCount(NiDataStream* pkIndexDataStream)
{
    if (!pkIndexDataStream)
        return 0;

    NiUInt32 uiTotalIndexCount = 0;
    for (NiUInt32 uiRegionIndex = 0;
        uiRegionIndex < pkIndexDataStream->GetRegionCount(); uiRegionIndex++)
    {
        NiDataStream::Region kRegion = pkIndexDataStream->GetRegion(uiRegionIndex);
        uiTotalIndexCount += kRegion.GetRange();
    }
    return uiTotalIndexCount;
}

bool NiInstancingUtilities::DisableMeshInstancing(NiMesh* pkMesh)
{
    if (!pkMesh || !pkMesh->GetInstanced())
        return false;

    NiDataStreamRef* pkIndexStreamRef = pkMesh->FindStreamRef(NiCommonSemantics::INDEX(), 0);
    if (!pkIndexStreamRef)
        return false;

    if (pkIndexStreamRef->GetDataStream()->GetRegionCount() == 3)
        DestroyDuplicatedIndexData(pkMesh, pkIndexStreamRef);

    NiDataStreamRef* pkBaseInstanceStream = pkMesh->GetBaseInstanceStream();
    NiDataStreamRef* pkVisibleInstanceStream = pkMesh->GetVisibleInstanceStream();

    if (pkBaseInstanceStream)
        pkMesh->RemoveStreamRef(pkBaseInstanceStream);

    if (pkVisibleInstanceStream && pkBaseInstanceStream != pkVisibleInstanceStream)
        pkMesh->RemoveStreamRef(pkBaseInstanceStream);

    NiMeshModifier* pkModifier = pkMesh->GetModifierByType(&NiInstancingMeshModifier::ms_RTTI);
    if (pkModifier)
    {
        pkMesh->DetachModifier(pkModifier);
        pkMesh->RemoveModifier(pkModifier);
    }

    pkMesh->SetInstanced(false);
    return true;
}

bool NiInstancingUtilities::CreateDuplicateIndexDataStream(
    NiMesh* pkMesh,
    NiDataStreamRef* pkIndexStreamRef,
    NiUInt32 uiTotalIndexCount,
    NiUInt32 uiTransformsPerSubmesh,
    NiUInt32 uiMaxTransforms,
    void* pvIndexData,
    NiUInt32,
    NiDataStreamElement::Format eInIndexFormat)
{
    const NiPointer<NiDataStream> spDataStream = pkIndexStreamRef->GetDataStream();

    NiDataStreamElement::Format eOutIndexFormat = eInIndexFormat;
    void* pvTempOldIndexData = NULL;

    if (pvIndexData)
    {
        pvTempOldIndexData = pvIndexData;
    }
    else
    {
        pvTempOldIndexData = GetAllIndexData(pkMesh, uiTotalIndexCount);
        eInIndexFormat = pkIndexStreamRef->GetElementDescAt(0).GetFormat();
    }

    if (!pvTempOldIndexData)
        return false;

    if (eInIndexFormat == NiDataStreamElement::F_UINT16_1 &&
        uiTotalIndexCount * uiTransformsPerSubmesh > USHRT_MAX)
    {
        char acBuff[NI_MAX_PATH];
        NiSprintf(acBuff, NI_MAX_PATH, "Warning: NiInstancingUtilities is "
            "unable to use a 16 bit index buffer to store the duplicate "
            "index data. A 16 bit index is not large enough to index into "
            "%d vertices.", uiTotalIndexCount * uiTransformsPerSubmesh);
        eOutIndexFormat = NiDataStreamElement::F_UINT32_1;
    }

    void* pvTempNewIndexData = NULL;
    if (eOutIndexFormat == NiDataStreamElement::F_UINT16_1)
        pvTempNewIndexData = NiMalloc(uiTotalIndexCount * sizeof(NiUInt16) * uiTransformsPerSubmesh);
    else if (eOutIndexFormat == NiDataStreamElement::F_UINT32_1)
        pvTempNewIndexData = NiMalloc(uiTotalIndexCount * sizeof(NiUInt32) * uiTransformsPerSubmesh);

    DuplicateIndexData(pvTempOldIndexData, pvTempNewIndexData,
        spDataStream, eInIndexFormat, eOutIndexFormat, uiTotalIndexCount,
        uiTransformsPerSubmesh, pkMesh->GetPrimitiveType());

    NiDataStream* pkNewDataStream = NiDataStream::CreateSingleElementDataStream(
        eOutIndexFormat,
        uiTotalIndexCount * uiTransformsPerSubmesh,
        (NiUInt8)(~NiDataStream::ACCESS_CPU_WRITE_STATIC_INITIALIZED & spDataStream->GetAccessMask()),
        NiDataStream::USAGE_VERTEX_INDEX,
        pvTempNewIndexData,
        false);

    pkIndexStreamRef->SetDataStream(pkNewDataStream);

    NiUInt32 uiMaxIndicesPerSubmesh = uiTransformsPerSubmesh * uiTotalIndexCount;
    NiUInt32 uiAvaliableIndices = uiMaxTransforms * uiTotalIndexCount;

    NiUInt32 uiRequiredSubmeshes = uiMaxTransforms / uiTransformsPerSubmesh;
    if (uiMaxTransforms % uiTransformsPerSubmesh)
        uiRequiredSubmeshes++;

    for (NiUInt32 uiSubMesh = 0; uiSubMesh < uiRequiredSubmeshes; uiSubMesh++)
    {
        NiUInt32 uiIndicesCount = 0;
        if (uiAvaliableIndices > uiMaxIndicesPerSubmesh)
        {
            uiIndicesCount = uiMaxIndicesPerSubmesh;
            uiAvaliableIndices -= uiMaxIndicesPerSubmesh;
        }
        else
        {
            uiIndicesCount = uiAvaliableIndices;
            uiAvaliableIndices = 0;
        }

        NiDataStream::Region kNewRegion(0, uiIndicesCount);
        pkIndexStreamRef->BindRegionToSubmesh(uiSubMesh, kNewRegion);
    }

    while (pkNewDataStream->GetRegionCount() != 3)
    {
        NiDataStream::Region kPlaceHolderRegion(0, 0);
        pkNewDataStream->AddRegion(kPlaceHolderRegion);
    }

    NiFree(pvTempNewIndexData);
    NiFree(pvTempOldIndexData);
    return true;
}

void NiInstancingUtilities::SetupTransformStreamRegions(NiMesh* pkMesh,
    NiFixedString kTransformSemantic, NiUInt32 uiSubmeshCount,
    NiUInt32 uiTransformsPerSubmesh, NiUInt32 uiMaxTransforms)
{
    for (NiUInt32 uiStreamIdx = 0; uiStreamIdx < 3; uiStreamIdx++)
    {
        NiDataStreamRef* pkStreamRef = pkMesh->FindStreamRef(kTransformSemantic, uiStreamIdx);
        if (pkStreamRef)
        {
            for (NiUInt32 uiSubMesh = 0; uiSubMesh < uiSubmeshCount; uiSubMesh++)
            {
                NiDataStream::Region kNewRegion(
                    uiSubMesh * uiTransformsPerSubmesh,
                    (uiSubMesh + 1) * uiTransformsPerSubmesh);

                if ((uiSubMesh + 1) * uiTransformsPerSubmesh > uiMaxTransforms)
                {
                    NiUInt32 uiDiff = uiMaxTransforms - kNewRegion.GetStartIndex();
                    kNewRegion.SetRange(uiDiff);
                }

                pkStreamRef->BindRegionToSubmesh(uiSubMesh, kNewRegion);
            }
        }
    }
}

void* NiInstancingUtilities::GetAllIndexData(NiMesh* pkMesh, NiUInt32 uiTotalIndexCount)
{
    if (!pkMesh)
        return NULL;

    NiDataStreamRef* pkIndexStreamRef = pkMesh->FindStreamRef(NiCommonSemantics::INDEX(), 0);
    NiDataStream* pkDataStream = pkIndexStreamRef->GetDataStream();

    if (!NiSystemDesc::GetSystemDesc().GetToolMode())
    {
        if (!(pkDataStream->GetAccessMask() & NiDataStream::ACCESS_CPU_READ))
            return NULL;
    }

    NiUInt32 uiTotalIndexSize = uiTotalIndexCount * pkDataStream->GetStride();
    void* pvTempOldIndexData = NiMalloc(uiTotalIndexSize);

    for (NiUInt32 uiRegionIndex = 0;
        uiRegionIndex < pkDataStream->GetRegionCount(); uiRegionIndex++)
    {
        NiDataStream::Region kRegion = pkDataStream->GetRegion(uiRegionIndex);
        NiUInt32 uiSize = kRegion.ComputeSizeInBytes(pkDataStream->GetStride());
        const void* pvData = pkDataStream->LockRegion(uiRegionIndex, NiDataStream::LOCK_READ);
        NiMemcpy((NiUInt8*)pvTempOldIndexData, pvData, uiSize);
        pkDataStream->Unlock(NiDataStream::LOCK_READ);
    }

    return pvTempOldIndexData;
}

bool NiInstancingUtilities::DestroyDuplicatedIndexData(NiMesh* pkMesh,
    NiDataStreamRef* pkIndexStreamRef)
{
    NiDataStream* pkOldDataStream = pkIndexStreamRef->GetDataStream();
    NiUInt32 uiTotalIndexCount = pkIndexStreamRef->GetTotalCount();
    NiUInt32 uiFrequency = uiTotalIndexCount / GetTransformsPerSubmesh(pkMesh);

    void* pvIndexData = GetAllIndexData(pkMesh, uiTotalIndexCount);
    if (pvIndexData)
    {
        NiDataStreamElement::Format eFormat = pkIndexStreamRef->GetElementDescAt(0).GetFormat();
        NiDataStream* pkNewDataStream = NiDataStream::CreateSingleElementDataStream(
            eFormat,
            uiFrequency,
            (NiUInt8)(~NiDataStream::ACCESS_CPU_WRITE_STATIC_INITIALIZED & pkOldDataStream->GetAccessMask()),
            NiDataStream::USAGE_VERTEX_INDEX,
            pvIndexData,
            false);

        pkIndexStreamRef->SetDataStream(pkNewDataStream);
        NiFree(pvIndexData);
    }

    NiDataStream::Region kNewRegion(0, uiFrequency);
    pkIndexStreamRef->BindRegionToSubmesh(0, kNewRegion);
    pkMesh->SetSubmeshCount(1);
    return true;
}

bool NiInstancingUtilities::DuplicateIndexData(void* pvSourceData,
    void* pvDestData, const NiDataStream* pkSourceDataStream,
    NiDataStreamElement::Format eInFormat,
    NiDataStreamElement::Format eOutFormat,
    NiUInt32 uiFrequency, NiUInt32 uiMaxDuplications,
    NiUInt32 ePrimitiveType)
{
    if (!pvSourceData || !pvDestData || !pkSourceDataStream)
        return false;

    NiUInt32 uiDegenerateCount = 0;
    NiUInt32 auiDegenerates[2];
    if (ePrimitiveType == NiPrimitiveType::PRIMITIVE_TRISTRIPS)
        uiDegenerateCount = 2;
    else if (ePrimitiveType == NiPrimitiveType::PRIMITIVE_LINESTRIPS)
        uiDegenerateCount = 1;

    if (uiDegenerateCount)
    {
        uiFrequency -= uiDegenerateCount;
        if (eInFormat == NiDataStreamElement::F_UINT32_1)
        {
            auiDegenerates[0] = ((NiUInt32*)pvSourceData)[uiFrequency - 1];
            auiDegenerates[1] = ((NiUInt32*)pvSourceData)[0] + uiFrequency + uiDegenerateCount;
        }
        else if (eInFormat == NiDataStreamElement::F_UINT16_1)
        {
            auiDegenerates[0] = ((NiUInt16*)pvSourceData)[uiFrequency - 1];
            auiDegenerates[1] = ((NiUInt16*)pvSourceData)[0] + uiFrequency + uiDegenerateCount;
        }
    }

    NiUInt32 uiCurrentIndex = 0;
    for (NiUInt32 uiRegionIndex = 0;
        uiRegionIndex < pkSourceDataStream->GetRegionCount(); uiRegionIndex++)
    {
        NiDataStream::Region kRegion = pkSourceDataStream->GetRegion(uiRegionIndex);
        NiUInt32 uiOffset = 0;
        for (NiUInt32 uiInstance = 0; uiInstance < uiMaxDuplications; uiInstance++)
        {
            if (eInFormat == NiDataStreamElement::F_UINT32_1)
            {
                if (eOutFormat == NiDataStreamElement::F_UINT32_1)
                {
                    for (NiUInt32 uiIndex = 0; uiIndex < uiFrequency; uiIndex++)
                        ((NiUInt32*)pvDestData)[uiCurrentIndex++] = ((NiUInt32*)pvSourceData)[uiIndex] + uiOffset;
                    for (NiUInt32 uiIndex = 0; uiIndex < uiDegenerateCount; uiIndex++)
                        ((NiUInt32*)pvDestData)[uiCurrentIndex++] = auiDegenerates[uiIndex] + uiOffset;
                }
                else if (eOutFormat == NiDataStreamElement::F_UINT16_1)
                {
                    for (NiUInt32 uiIndex = 0; uiIndex < uiFrequency; uiIndex++)
                        ((NiUInt16*)pvDestData)[uiCurrentIndex++] = static_cast<NiUInt16>(((NiUInt32*)pvSourceData)[uiIndex] + uiOffset);
                    for (NiUInt32 uiIndex = 0; uiIndex < uiDegenerateCount; uiIndex++)
                        ((NiUInt16*)pvDestData)[uiCurrentIndex++] = static_cast<NiUInt16>(auiDegenerates[uiIndex] + uiOffset);
                }
                else
                {
                    return false;
                }
            }
            else if (eInFormat == NiDataStreamElement::F_UINT16_1)
            {
                if (eOutFormat == NiDataStreamElement::F_UINT16_1)
                {
                    for (NiUInt32 uiIndex = 0; uiIndex < uiFrequency; uiIndex++)
                        ((NiUInt16*)pvDestData)[uiCurrentIndex++] = static_cast<NiUInt16>(((NiUInt16*)pvSourceData)[uiIndex] + uiOffset);
                    for (NiUInt32 uiIndex = 0; uiIndex < uiDegenerateCount; uiIndex++)
                        ((NiUInt16*)pvDestData)[uiCurrentIndex++] = static_cast<NiUInt16>(auiDegenerates[uiIndex] + uiOffset);
                }
                else if (eOutFormat == NiDataStreamElement::F_UINT32_1)
                {
                    for (NiUInt32 uiIndex = 0; uiIndex < uiFrequency; uiIndex++)
                        ((NiUInt32*)pvDestData)[uiCurrentIndex++] = ((NiUInt16*)pvSourceData)[uiIndex] + uiOffset;
                    for (NiUInt32 uiIndex = 0; uiIndex < uiDegenerateCount; uiIndex++)
                        ((NiUInt32*)pvDestData)[uiCurrentIndex++] = auiDegenerates[uiIndex] + uiOffset;
                }
                else
                {
                    return false;
                }
            }
            else
            {
                return false;
            }
            uiOffset += uiFrequency + uiDegenerateCount;
        }
    }

    for (NiUInt32 uiIndex = uiDegenerateCount; uiIndex > 0; uiIndex--)
    {
        if (eOutFormat == NiDataStreamElement::F_UINT32_1)
        {
            NiUInt32 uiDegenIndex = ((NiUInt32*)pvDestData)[uiCurrentIndex - uiDegenerateCount - 1];
            ((NiUInt32*)pvDestData)[uiCurrentIndex - uiIndex] = uiDegenIndex;
        }
        else
        {
            NiUInt16 uiDegenIndex = ((NiUInt16*)pvDestData)[uiCurrentIndex - uiDegenerateCount - 1];
            ((NiUInt16*)pvDestData)[uiCurrentIndex - uiIndex] = uiDegenIndex;
        }
    }

    return true;
}

NiDataStreamRef* NiInstancingUtilities::CreateCollectorDataStream(
    NiMesh* pkMesh, NiUInt32 uiMaxDuplications)
{
    if (!pkMesh || uiMaxDuplications == 0)
        return NULL;

    NiDataStreamElementSet kElementSet;
    kElementSet.AddElement(NiDataStreamElement::F_FLOAT32_4);
    kElementSet.AddElement(NiDataStreamElement::F_FLOAT32_4);
    kElementSet.AddElement(NiDataStreamElement::F_FLOAT32_4);

    NiDataStream* pkCollectorTransDataStream = NiDataStream::CreateDataStream(
        kElementSet,
        uiMaxDuplications,
        NiDataStream::ACCESS_GPU_READ | NiDataStream::ACCESS_CPU_WRITE_VOLATILE,
        NiDataStream::USAGE_VERTEX,
        false);

    pkCollectorTransDataStream->SetStreamable(false);

    NiDataStreamRef* pkCollectorTransStreamRef = pkMesh->AddStreamRef();
    pkCollectorTransStreamRef->SetDataStream(pkCollectorTransDataStream);
    pkCollectorTransStreamRef->SetPerInstance(true);

    NiUInt32 uiSemanticIndex = 0;
    for (NiUInt32 ui = 0; ui < 3; ui++)
    {
        pkCollectorTransStreamRef->BindSemanticToElementDescAt(ui,
            NiCommonSemantics::INSTANCETRANSFORMS(), uiSemanticIndex++);
    }

    pkMesh->SetVisibleInstanceStream(pkCollectorTransStreamRef);
    return pkCollectorTransStreamRef;
}

bool NiInstancingUtilities::ComputeWorldBound(NiMesh* pkMesh)
{
    const bool bInstanced = pkMesh->GetInstanced();
    if (!bInstanced)
        return false;

    const NiUInt32 uiActiveInstances = GetActiveInstanceCount(pkMesh);
    if (uiActiveInstances == 0)
        return false;

    NiDataStreamRef* pkStreamRef = pkMesh->GetBaseInstanceStream();
    NiDataStream* pkDataStream = pkStreamRef->GetDataStream();

    const NiPoint4* pkData = (const NiPoint4*)pkDataStream->Lock(NiDataStream::LOCK_READ);
    if (!pkData)
        return false;

    NiBound kWorldBound, kLocalBound;
    NiTransform kTransform;
    NiPoint3 kRow0, kRow1, kRow2;

    kRow0 = NiPoint3(pkData[0].X(), pkData[0].Y(), pkData[0].Z());
    kRow1 = NiPoint3(pkData[1].X(), pkData[1].Y(), pkData[1].Z());
    kRow2 = NiPoint3(pkData[2].X(), pkData[2].Y(), pkData[2].Z());

    kTransform.m_Translate.x = pkData[0].W();
    kTransform.m_Translate.y = pkData[1].W();
    kTransform.m_Translate.z = pkData[2].W();
    kTransform.m_fScale = 1.0f;
    kTransform.m_Rotate.SetRow(0, kRow0);
    kTransform.m_Rotate.SetRow(1, kRow1);
    kTransform.m_Rotate.SetRow(2, kRow2);

    kLocalBound = pkMesh->GetModelBound();
    kWorldBound.Update(kLocalBound, kTransform);

    for (NiUInt32 uiInst = 1; uiInst < uiActiveInstances; uiInst++)
    {
        kTransform.m_fScale = 1.0f;
        kRow0 = NiPoint3(pkData[uiInst * 3].X(), pkData[uiInst * 3].Y(), pkData[uiInst * 3].Z());
        kRow1 = NiPoint3(pkData[(uiInst * 3) + 1].X(), pkData[(uiInst * 3) + 1].Y(), pkData[(uiInst * 3) + 1].Z());
        kRow2 = NiPoint3(pkData[(uiInst * 3) + 2].X(), pkData[(uiInst * 3) + 2].Y(), pkData[(uiInst * 3) + 2].Z());

        kTransform.m_Translate.x = pkData[uiInst * 3].W();
        kTransform.m_Translate.y = pkData[(uiInst * 3) + 1].W();
        kTransform.m_Translate.z = pkData[(uiInst * 3) + 2].W();
        kTransform.m_Rotate.SetRow(0, kRow0);
        kTransform.m_Rotate.SetRow(1, kRow1);
        kTransform.m_Rotate.SetRow(2, kRow2);

        NiBound kBound;
        kBound.Update(kLocalBound, kTransform);
        kWorldBound.Merge(&kBound);
    }

    pkMesh->SetWorldBound(kWorldBound);
    pkDataStream->Unlock(NiDataStream::LOCK_READ);
    return true;
}

const NiUInt32 NiInstancingUtilities::GetActiveInstanceCount(const NiMesh* pkMesh)
{
    if (!pkMesh || !pkMesh->GetInstanced())
        return 0;

    const NiDataStreamRef* pkStreamRef = pkMesh->GetBaseInstanceStream();
    NiUInt32 uiActiveCount = 0;
    for (NiUInt32 uiSubMesh = 0; uiSubMesh < pkMesh->GetSubmeshCount(); uiSubMesh++)
    {
        const NiDataStream::Region& kRegion = pkStreamRef->GetRegionForSubmesh(uiSubMesh);
        uiActiveCount += kRegion.GetRange();
    }
    return uiActiveCount;
}

const NiUInt32 NiInstancingUtilities::GetMaxInstanceCount(const NiMesh* pkMesh)
{
    if (!pkMesh || !pkMesh->GetInstanced())
        return 0;

    const NiDataStreamRef* pkStreamRef = pkMesh->GetBaseInstanceStream();
    const NiDataStream* pkDataStream = pkStreamRef->GetDataStream();
    return pkDataStream->GetTotalCount();
}

const NiUInt32 NiInstancingUtilities::GetTransformsPerSubmesh(const NiMesh* pkMesh)
{
    if (!pkMesh || !pkMesh->GetInstanced())
        return 0;

    NiUInt32 uiTransformsPerSubmesh = 0;
    const NiDataStreamRef* pkBaseInstStreamRef = pkMesh->GetBaseInstanceStream();
    if (pkMesh->GetSubmeshCount() == 1)
    {
        uiTransformsPerSubmesh = pkBaseInstStreamRef->GetTotalCount();
    }
    else if (pkMesh->GetSubmeshCount() > 1)
    {
        const NiDataStream::Region& kRegion = pkBaseInstStreamRef->GetRegionForSubmesh(1);
        uiTransformsPerSubmesh = kRegion.GetStartIndex();
    }
    else
    {
        uiTransformsPerSubmesh = 0;
    }
    return uiTransformsPerSubmesh;
}
