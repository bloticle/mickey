#pragma inline_depth(4)

typedef unsigned long size_t;
typedef unsigned int NiUInt32;
typedef unsigned short NiUInt16;

#ifndef NULL
#define NULL 0
#endif

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* NiMalloc(size_t stSizeInBytes, const NiMemHint& kHint = NiMemHint(0));
void NiFree(void* pvMem);
#define NiAlloc(T, count) ((T*)NiMalloc(sizeof(T) * (count)))

class NiMemObject {
public:
    static void* operator new(size_t stSize, NiMemHint kHint);
    static void* operator new[](size_t stSize, NiMemHint kHint);
    static void operator delete(void*, NiMemHint) {}
    static void operator delete[](void*, NiMemHint) {}
    static void operator delete(void* pvMem, size_t stElementSize);
    static void operator delete[](void* pvMem, size_t stElementSize);
    inline static void* operator new(size_t, void* p) { return p; }
    inline static void operator delete(void*, void*) {}
};

#define NiNew new(NiMemHint(0))
#define NiDelete delete

template <class T>
class NiPointer {
public:
    inline operator T*() const { return m_pObject; }
    inline T* operator->() const { return m_pObject; }
protected:
    T* m_pObject;
};

template <class T>
class NiTMallocInterface {
public:
    inline static T* Allocate(unsigned int uiNumElements)
    {
        return NiAlloc(T, uiNumElements);
    }
    inline static void Deallocate(T* pArray)
    {
        NiFree(pArray);
    }
};

template <class T, class TAlloc>
class NiTArray : public NiMemObject {
public:
    NiTArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
    virtual ~NiTArray();

    inline unsigned int GetSize() const { return m_usSize; }
    inline void SetGrowBy(unsigned int uiGrowBy)
    {
        m_usGrowBy = (unsigned short)(uiGrowBy & 0xFFFF);
    }
    inline const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    inline T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }

    inline void SetSize(unsigned int uiMaxSize)
    {
        unsigned short usMaxSize = (unsigned short)(uiMaxSize & 0xFFFF);
        if (usMaxSize == m_usMaxSize)
        {
            return;
        }

        unsigned short i;
        if (usMaxSize < m_usSize)
        {
            for (i = usMaxSize; i < m_usSize; i++)
            {
                if (m_pBase[i] != T(0))
                {
                    m_pBase[i] = T(0);
                    m_usESize--;
                }
            }
            m_usSize = usMaxSize;
        }

        T* pSaveBase = m_pBase;
        m_usMaxSize = usMaxSize;
        if (usMaxSize > 0)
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

    inline unsigned int SetAtGrow(unsigned int uiIndex, const T& element)
    {
        unsigned short usIndex = (unsigned short)(uiIndex & 0xFFFF);
        if (usIndex >= m_usMaxSize)
        {
            SetSize(usIndex + m_usGrowBy);
        }
        SetAt(usIndex, element);
        return usIndex;
    }

    inline unsigned int Add(const T& element)
    {
        return SetAtGrow(m_usSize, element);
    }

    inline unsigned int Find(const T& element, unsigned int uiStartIdx = 0)
    {
        if (element != T(0))
        {
            for (unsigned short i = (unsigned short)uiStartIdx; i < m_usSize; i++)
            {
                if (m_pBase[i] == element)
                {
                    return i;
                }
            }
        }
        return (unsigned int)~0;
    }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T, class TAlloc>
inline NiTArray<T, TAlloc>::NiTArray(unsigned int uiMaxSize, unsigned int uiGrowBy)
    : m_pBase(0), m_usMaxSize(0), m_usSize(0), m_usESize(0),
      m_usGrowBy(static_cast<unsigned short>(uiGrowBy))
{
    SetSize(uiMaxSize);
}

template <class T, class TAlloc>
inline NiTArray<T, TAlloc>::~NiTArray()
{
    TAlloc::Deallocate(m_pBase);
}

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {
public:
    NiTPrimitiveArray(unsigned int uiMaxSize = 0, unsigned int uiGrowBy = 1);
};

template <class T>
NiTPrimitiveArray<T>::NiTPrimitiveArray(unsigned int uiMaxSize, unsigned int uiGrowBy)
    : NiTArray<T, NiTMallocInterface<T> >(uiMaxSize, uiGrowBy)
{
}

template <class TKEY, class TVAL>
class NiTMapItem : public NiMemObject {
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class TKEY, class TVAL>
class NiTPointerMap {
public:
    inline bool GetAt(TKEY key, TVAL& val) const
    {
        NiUInt32 uiIndex = (NiUInt32)(((size_t)key) % m_uiHashSize);
        NiTMapItem<TKEY, TVAL>* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (key == pkItem->m_key)
            {
                val = pkItem->m_val;
                return true;
            }
            pkItem = pkItem->m_pkNext;
        }
        return false;
    }
protected:
    void* m_vptr;
    NiUInt32 m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;
};

class NiObject;

class NiCloningProcess : public NiMemObject {
public:
    NiTPointerMap<NiObject*, NiObject*>* m_pkCloneMap;
    NiTPointerMap<NiObject*, bool>* m_pkProcessMap;
};

class NiStream {
public:
    virtual ~NiStream();
    virtual void _v1();
    virtual void _v2();
    virtual void _v3();
    virtual void _v4();
    virtual void _v5();
    virtual void _v6();
    virtual void _v7();
    virtual void _v8();
    virtual void _v9();
    virtual void _v10();
    virtual void _v11();
    virtual void _v12();
    virtual void SaveLinkID(const NiObject* pkObject);
};

template <class T>
void NiStreamSaveBinary(NiStream& kStream, const T& value);

class NiRTTI;
class NiObjectGroup;

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
    NiUInt32 m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream& kStream);
    virtual bool StreamCanSkip();
    virtual bool GetStreamableRTTIName(char* acName, unsigned int uiMaxSize) const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* pkGroup);
};

class NiFixedString { public: const char* m_kHandle; };
class NiExtraData;

class NiObjectNET : public NiObject {
protected:
    NiFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
    unsigned short m_usExtraDataSize;
    unsigned short m_usMaxSize;
};

class NiAVObject : public NiObjectNET {
public:
    enum {
        APP_CULLED_MASK = 0x0001,
        SELECTIVE_UPDATE_MASK = 0x0002
    };

    inline void SetBit(bool bVal, unsigned short uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    inline void SetAppCulled(bool bAppCulled)
    {
        SetBit(bAppCulled, APP_CULLED_MASK);
    }
    inline void SetSelectiveUpdate(bool bUpdate)
    {
        SetBit(bUpdate, SELECTIVE_UPDATE_MASK);
    }

protected:
    unsigned short m_uFlags;
};

class NiNode : public NiAVObject {};
class NiMesh : public NiAVObject {};

class NiTimeController : public NiObject {
public:
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(float fTime) = 0;
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual bool IsTransformController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual void ResetModifierData();

protected:
    NiTimeController();
    ~NiTimeController();
    void CopyMembers(NiTimeController* pkDest, NiCloningProcess& kCloning);
    virtual bool TargetIsRequiredType() const = 0;

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiSkinningLODController : public NiTimeController {
public:
    inline NiSkinningLODController() : m_uiCurrentLOD(0), m_uiNextLOD(0) {}
    virtual ~NiSkinningLODController();
    virtual void Update(float fTime);
    void SetBoneLOD(NiUInt32 uiLOD);
    void SetBones(NiUInt32 uiNumBones, NiNode** ppkBones);
    void SetMaxBoneLODs(NiUInt32 uiMaxBoneLODs);
    void AddBoneLOD(NiUInt32 uiBoneLOD, NiUInt32 uiNumBones, NiUInt32 uiActiveSkins = 0);
    void AddSkin(NiUInt32 uiBoneLOD, NiMesh* pkSkin);
    void InitializeNewController();
    NiUInt32 GetLODForNode(const NiAVObject* pkObject) const;
    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);

protected:
    void CopyMembers(NiSkinningLODController* pkDest, NiCloningProcess& kCloning);
    virtual bool TargetIsRequiredType() const;

    NiUInt32 m_uiCurrentLOD;
    NiUInt32 m_uiNextLOD;

    class LODInfo : public NiMemObject {
    public:
        inline LODInfo() : m_uiNumBones(0), m_kActiveSkins(0) {}
        inline const LODInfo& operator=(const LODInfo& kRHS)
        {
            m_uiNumBones = kRHS.m_uiNumBones;
            if (kRHS.m_kActiveSkins.GetSize() > 0)
            {
                m_kActiveSkins.SetSize(kRHS.m_kActiveSkins.GetSize());
                for (NiUInt32 i = 0; i < kRHS.m_kActiveSkins.GetSize(); i++)
                {
                    m_kActiveSkins.SetAt(i, kRHS.m_kActiveSkins.GetAt(i));
                }
            }
            return *this;
        }
        NiUInt32 m_uiNumBones;
        NiTPrimitiveArray<NiUInt32> m_kActiveSkins;
    };

    NiTPrimitiveArray<LODInfo*> m_kLODs;
    NiTPrimitiveArray<NiNode*> m_kBones;
    NiTPrimitiveArray<NiMesh*> m_kSkins;
};

NiSkinningLODController::~NiSkinningLODController()
{
    for (NiUInt32 ui = 0; ui < m_kLODs.GetSize(); ui++)
    {
        LODInfo* pkLOD = m_kLODs.GetAt(ui);
        if (pkLOD)
            NiDelete pkLOD;
    }
}

void NiSkinningLODController::Update(float)
{
    if (m_uiNextLOD == m_uiCurrentLOD)
        return;

    if (m_uiNextLOD > m_kLODs.GetSize())
        return;

    m_uiCurrentLOD = m_uiNextLOD;

    const LODInfo* pkLOD = m_kLODs.GetAt(m_uiCurrentLOD);
    NiUInt32 uiNumBonesActive = pkLOD->m_uiNumBones;

    for (NiUInt32 uiS = 0; uiS < m_kSkins.GetSize(); uiS++)
    {
        NiMesh* pkSkin = m_kSkins.GetAt(uiS);
        pkSkin->SetAppCulled(true);
        pkSkin->SetSelectiveUpdate(false);
    }

    for (NiUInt32 uiA = 0; uiA < pkLOD->m_kActiveSkins.GetSize(); uiA++)
    {
        NiMesh* pkSkin = m_kSkins.GetAt(pkLOD->m_kActiveSkins.GetAt(uiA));
        pkSkin->SetAppCulled(false);
        pkSkin->SetSelectiveUpdate(true);
    }

    for (NiUInt32 uiB = 0; uiB < m_kBones.GetSize(); uiB++)
    {
        bool bUpdate = (uiB < uiNumBonesActive);
        m_kBones.GetAt(uiB)->SetSelectiveUpdate(bUpdate);
    }
}

void NiSkinningLODController::SetBoneLOD(NiUInt32 uiLOD)
{
    m_uiNextLOD = uiLOD;
}

void NiSkinningLODController::SetBones(NiUInt32 uiNumBones, NiNode** ppkBones)
{
    m_kBones.SetSize(uiNumBones);
    for (NiUInt32 uiB = 0; uiB < uiNumBones; uiB++)
    {
        m_kBones.SetAt(uiB, ppkBones[uiB]);
    }
}

void NiSkinningLODController::SetMaxBoneLODs(NiUInt32 uiMaxBoneLODs)
{
    m_kLODs.SetGrowBy(uiMaxBoneLODs);
}

void NiSkinningLODController::AddBoneLOD(NiUInt32 uiBoneLOD,
    NiUInt32 uiNumBones, NiUInt32 uiActiveSkins)
{
    LODInfo* pkNewInfo = NiNew LODInfo;
    m_kLODs.SetAtGrow(uiBoneLOD, pkNewInfo);

    pkNewInfo->m_kActiveSkins.SetSize(uiActiveSkins);
    pkNewInfo->m_uiNumBones = uiNumBones;
}

template NiTPrimitiveArray<NiUInt32>::NiTPrimitiveArray(unsigned int, unsigned int);

void NiSkinningLODController::AddSkin(NiUInt32 uiBoneLOD, NiMesh* pkSkin)
{
    NiUInt32 uiIdx = m_kSkins.Find(pkSkin);
    if (uiIdx == NiUInt32(~0))
        uiIdx = m_kSkins.Add(pkSkin);
    m_kLODs.GetAt(uiBoneLOD)->m_kActiveSkins.Add(uiIdx);
}

void NiSkinningLODController::InitializeNewController()
{
    m_uiCurrentLOD = (NiUInt32)~0;
    SetBoneLOD(0);
    NiSkinningLODController::Update(0.0f);
}

NiUInt32 NiSkinningLODController::GetLODForNode(
    const NiAVObject* pkObject) const
{
    NiUInt32 uiNumLODLevels = m_kLODs.GetSize();

    NiUInt32 uiNumBones = m_kBones.GetSize();
    for (NiUInt32 ui = 0; ui < uiNumBones; ui++)
    {
        NiNode* pkNode = m_kBones.GetAt(ui);
        if (pkObject == pkNode)
        {
            NiUInt32 uj = 1;
            while (uj < uiNumLODLevels)
            {
                const LODInfo* pkLOD = m_kLODs.GetAt(uj);
                if (ui >= pkLOD->m_uiNumBones)
                {
                    break;
                }
                uj++;
            }
            return uj - 1;
        }
    }

    if (uiNumLODLevels > 0)
    {
        uiNumLODLevels--;
    }
    return uiNumLODLevels;
}

NiObject* NiSkinningLODController::CreateClone(NiCloningProcess& kCloning)
{
    NiSkinningLODController* pkObject = NiNew NiSkinningLODController;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiSkinningLODController::CopyMembers(NiSkinningLODController* pkDest,
    NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);

    pkDest->m_uiCurrentLOD = m_uiCurrentLOD;
    pkDest->m_uiNextLOD = m_uiNextLOD;

    pkDest->m_kLODs.SetSize(m_kLODs.GetSize());
    for (NiUInt32 ui = 0; ui < m_kLODs.GetSize(); ui++)
    {
        LODInfo* pkNewInfo = NiNew LODInfo;
        *pkNewInfo = *m_kLODs.GetAt(ui);
        pkDest->m_kLODs.SetAt(ui, pkNewInfo);
    }
}

void NiSkinningLODController::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    NiObject* pkDestObj = 0;
    kCloning.m_pkCloneMap->GetAt(this, pkDestObj);
    NiSkinningLODController* pkDest = (NiSkinningLODController*)pkDestObj;

    NiUInt32 ui;
    pkDest->m_kBones.SetSize(m_kBones.GetSize());
    for (ui = 0; ui < m_kBones.GetSize(); ui++)
    {
        NiObject* pkBone = m_kBones.GetAt(ui);
        kCloning.m_pkCloneMap->GetAt(pkBone, pkBone);
        pkDest->m_kBones.SetAt(ui, (NiNode*)pkBone);
    }

    pkDest->m_kSkins.SetSize(m_kSkins.GetSize());
    for (ui = 0; ui < m_kSkins.GetSize(); ui++)
    {
        NiObject* pkSkin = m_kSkins.GetAt(ui);
        kCloning.m_pkCloneMap->GetAt(pkSkin, pkSkin);
        pkDest->m_kSkins.SetAt(ui, (NiMesh*)pkSkin);
    }
}

bool NiSkinningLODController::RegisterStreamables(NiStream& kStream)
{
    if (!NiTimeController::RegisterStreamables(kStream))
    {
        return false;
    }

    for (NiUInt32 uiB = 0; uiB < m_kBones.GetSize(); uiB++)
    {
        m_kBones.GetAt(uiB)->RegisterStreamables(kStream);
    }

    for (NiUInt32 uiS = 0; uiS < m_kSkins.GetSize(); uiS++)
    {
        m_kSkins.GetAt(uiS)->RegisterStreamables(kStream);
    }

    return true;
}

void NiSkinningLODController::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiCurrentLOD);

    NiUInt32 ui;

    NiUInt32 uiNumBones = m_kBones.GetSize();
    NiStreamSaveBinary(kStream, uiNumBones);
    for (ui = 0; ui < uiNumBones; ui++)
    {
        kStream.SaveLinkID(m_kBones.GetAt(ui));
    }

    NiUInt32 uiNumSkins = m_kSkins.GetSize();
    NiStreamSaveBinary(kStream, uiNumSkins);
    for (ui = 0; ui < uiNumSkins; ui++)
    {
        kStream.SaveLinkID(m_kSkins.GetAt(ui));
    }

    NiUInt32 uiNumLODLevels = m_kLODs.GetSize();
    NiStreamSaveBinary(kStream, uiNumLODLevels);
    for (ui = 0; ui < uiNumLODLevels; ui++)
    {
        const LODInfo* pkLOD = m_kLODs.GetAt(ui);
        NiStreamSaveBinary(kStream, pkLOD->m_uiNumBones);
        NiUInt32 uiNumActiveSkins = pkLOD->m_kActiveSkins.GetSize();
        NiStreamSaveBinary(kStream, uiNumActiveSkins);
        for (NiUInt32 j = 0; j < uiNumActiveSkins; j++)
        {
            NiStreamSaveBinary(kStream, pkLOD->m_kActiveSkins.GetAt(j));
        }
    }
}
