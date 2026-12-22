typedef unsigned long size_t;
typedef unsigned short NiUInt16;
typedef unsigned int NiUInt32;
typedef int NiInt32;

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* NiMalloc(size_t stSizeInBytes, const NiMemHint& kHint = NiMemHint(0));
void NiFree(void* pvMem);

class NiMemObject {
public:
    static void operator delete(void* pvMem, size_t stElementSize);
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

template <class T, class TAlloc>
class NiTSet : public NiMemObject {
public:
    inline NiTSet(unsigned int uiInitialSize = 0) {
        if (uiInitialSize > 0) {
            m_pBase = TAlloc::Allocate(uiInitialSize);
        } else {
            m_pBase = 0;
        }
        m_uiAlloced = uiInitialSize;
        m_uiUsed = 0;
    }
    inline ~NiTSet() {
        TAlloc::Deallocate(m_pBase);
    }
    inline unsigned int GetSize() const { return m_uiUsed; }
    inline const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
    inline T& GetAt(unsigned int uiIndex) { return m_pBase[uiIndex]; }
    inline unsigned int Add(const T& element) {
        if (m_uiUsed == m_uiAlloced) {
            Realloc(m_uiAlloced > 0 ? (2 * m_uiAlloced) : 1);
        }
        m_pBase[m_uiUsed++] = element;
        return m_uiUsed - 1;
    }
    inline unsigned int AddUnique(const T& element) {
        int iFind = Find(element);
        if (iFind == -1) {
            return Add(element);
        } else {
            return (unsigned int)iFind;
        }
    }
    inline void RemoveAt(unsigned int uiIndex) {
        m_pBase[uiIndex] = m_pBase[--m_uiUsed];
    }
    inline void RemoveAll() { m_uiUsed = 0; }
    inline int Find(const T& element) const {
        for (unsigned int i = 0; i < m_uiUsed; i++) {
            if (m_pBase[i] == element)
                return (int)i;
        }
        return -1;
    }
    inline void Realloc(unsigned int uiNewSize) {
        if (uiNewSize < m_uiUsed)
            uiNewSize = m_uiUsed;
        if (uiNewSize != m_uiAlloced) {
            T* pNewBase;
            if (uiNewSize > 0) {
                pNewBase = TAlloc::Allocate(uiNewSize);
                for (unsigned int i = 0; i < m_uiUsed; i++) {
                    pNewBase[i] = m_pBase[i];
                }
            } else {
                pNewBase = 0;
            }
            TAlloc::Deallocate(m_pBase);
            m_pBase = pNewBase;
            m_uiAlloced = uiNewSize;
        }
    }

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

class NiSyncArgs : public NiMemObject {
public:
    typedef NiUInt16 SyncPoint;
    enum {
        SYNC_ANY = 0x8000
    };
};

class NiRTTI;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiMesh;
class NiSPWorkflowManager;
class NiFixedString;
class NiMeshRequirements;

void NiStreamLoadBinary(NiStream& kStream, NiUInt32& uiValue);
void NiStreamLoadBinary(NiStream& kStream, NiUInt16& usValue);
void NiStreamSaveBinary(NiStream& kStream, NiUInt32& uiValue);
void NiStreamSaveBinary(NiStream& kStream, NiUInt16& usValue);

class NiSystemDesc {
public:
    enum RendererID {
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
    static NiRenderer* GetRenderer() { return ms_pkRenderer; }
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual NiSystemDesc::RendererID GetRendererID() const = 0;

protected:
    static NiRenderer* ms_pkRenderer;
};

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool _pad06(NiObject* pkObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream& kStream);
    virtual bool StreamCanSkip();
    virtual bool GetStreamableRTTIName(char* acName, unsigned int uiMaxSize) const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* pkGroup);

    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
    void ProcessCloneBase(NiCloningProcess& kCloning);
    bool IsEqualBase(NiObject* pkObject);

protected:
    NiObject();
};

class NiMeshModifier : public NiObject {
public:
    NiMeshModifier();
    virtual ~NiMeshModifier();

    virtual void AddSubmitSyncPoint(const NiSyncArgs::SyncPoint uiSyncPt);
    virtual void RemoveSubmitSyncPoint(const NiSyncArgs::SyncPoint uiSyncPt);
    inline bool SupportsSubmitSyncPoint(const NiSyncArgs::SyncPoint uiSyncPt) const {
        if (uiSyncPt == NiSyncArgs::SYNC_ANY)
            return m_kSubmitPoints.GetSize() > 0;
        return m_kSubmitPoints.Find(uiSyncPt) != -1;
    }
    virtual void AddCompleteSyncPoint(const NiSyncArgs::SyncPoint uiSyncPt);
    virtual void RemoveCompleteSyncPoint(const NiSyncArgs::SyncPoint uiSyncPt);
    inline bool SupportsCompleteSyncPoint(const NiSyncArgs::SyncPoint uiSyncPt) const {
        if (uiSyncPt == NiSyncArgs::SYNC_ANY)
            return m_kCompletePoints.GetSize() > 0;
        return m_kCompletePoints.Find(uiSyncPt) != -1;
    }
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate,
        bool& bSelectiveUpdateTransforms, bool& bRigid);

    virtual bool Attach(NiMesh* pkMesh) = 0;
    virtual bool Detach(NiMesh* pkMesh) = 0;
    virtual bool SubmitTasks(NiMesh* pkMesh, NiSyncArgs* pkArgs,
        NiSPWorkflowManager* pkWFManager) = 0;
    virtual bool CompleteTasks(NiMesh* pkMesh, NiSyncArgs* pkArgs) = 0;

    virtual bool RequiresMaterialOption(const NiFixedString& kMaterialOption,
        bool& bResult) const;
    virtual bool AreRequirementsMet(NiMesh* pkMesh,
        NiSystemDesc::RendererID ePlatform) const;
    bool AreRequirementsMet(NiMesh* pkMesh) const;
    virtual void RetrieveRequirements(NiMeshRequirements& kRequirements) const;

    void CopyMembers(NiMeshModifier* pkDest, NiCloningProcess& kCloning);
    virtual const NiRTTI* GetRTTI() const;
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    bool IsEqual(NiObject* pkObject);
    virtual void PostLinkObject(NiStream& kStream);

protected:
    NiTPrimitiveSet<NiSyncArgs::SyncPoint> m_kSubmitPoints;
    NiTPrimitiveSet<NiSyncArgs::SyncPoint> m_kCompletePoints;
};

NiMeshModifier::NiMeshModifier()
{
}

NiMeshModifier::~NiMeshModifier()
{
}

bool NiMeshModifier::RequiresMaterialOption(
    const NiFixedString&, bool&) const
{
    return false;
}

bool NiMeshModifier::AreRequirementsMet(NiMesh*,
    NiSystemDesc::RendererID) const
{
    return true;
}

bool NiMeshModifier::AreRequirementsMet(NiMesh* pkMesh) const
{
    NiSystemDesc::RendererID eRendererID = NiSystemDesc::RENDERER_GENERIC;
    if (!NiSystemDesc::GetSystemDesc().GetToolMode())
    {
        NiRenderer* pkRenderer = NiRenderer::GetRenderer();
        if (pkRenderer)
            eRendererID = pkRenderer->GetRendererID();
    }
    else
    {
        eRendererID = NiSystemDesc::GetSystemDesc().GetToolModeRendererID();
    }

    return AreRequirementsMet(pkMesh, eRendererID);
}

void NiMeshModifier::RetrieveRequirements(NiMeshRequirements&) const
{
}

void NiMeshModifier::CopyMembers(NiMeshModifier* pkDest,
    NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);

    NiUInt32 uiSyncCount = m_kSubmitPoints.GetSize();
    for (NiUInt32 ui = 0; ui < uiSyncCount; ui++)
    {
        pkDest->m_kSubmitPoints.Add(m_kSubmitPoints.GetAt(ui));
    }

    uiSyncCount = m_kCompletePoints.GetSize();
    for (NiUInt32 ui = 0; ui < uiSyncCount; ui++)
    {
        pkDest->m_kCompletePoints.Add(m_kCompletePoints.GetAt(ui));
    }
}

void NiMeshModifier::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject::ProcessCloneBase(kCloning);
}

void NiMeshModifier::PostLinkObject(NiStream& kStream)
{
    NiObject::PostLinkObject(kStream);
}

void NiMeshModifier::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);

    m_kSubmitPoints.RemoveAll();
    m_kCompletePoints.RemoveAll();

    NiUInt32 uiSyncCount = 0;
    NiStreamLoadBinary(kStream, uiSyncCount);
    for (NiUInt32 ui = 0; ui < uiSyncCount; ui++)
    {
        NiSyncArgs::SyncPoint uiSyncPt;
        NiStreamLoadBinary(kStream, uiSyncPt);
        m_kSubmitPoints.Add(uiSyncPt);
    }

    NiStreamLoadBinary(kStream, uiSyncCount);
    for (NiUInt32 ui = 0; ui < uiSyncCount; ui++)
    {
        NiSyncArgs::SyncPoint uiSyncPt;
        NiStreamLoadBinary(kStream, uiSyncPt);
        m_kCompletePoints.Add(uiSyncPt);
    }
}

void NiMeshModifier::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

bool NiMeshModifier::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    return true;
}

void NiMeshModifier::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    NiUInt32 uiSyncCount = m_kSubmitPoints.GetSize();
    NiStreamSaveBinary(kStream, uiSyncCount);
    for (NiUInt32 ui = 0; ui < uiSyncCount; ui++)
    {
        NiSyncArgs::SyncPoint uiSyncPt = m_kSubmitPoints.GetAt(ui);
        NiStreamSaveBinary(kStream, uiSyncPt);
    }

    uiSyncCount = m_kCompletePoints.GetSize();
    NiStreamSaveBinary(kStream, uiSyncCount);
    for (NiUInt32 ui = 0; ui < uiSyncCount; ui++)
    {
        NiSyncArgs::SyncPoint uiSyncPt = m_kCompletePoints.GetAt(ui);
        NiStreamSaveBinary(kStream, uiSyncPt);
    }
}

bool NiMeshModifier::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqualBase(pkObject))
        return false;

    NiMeshModifier* pkMod = (NiMeshModifier*)pkObject;

    NiUInt32 uiSyncCount = m_kSubmitPoints.GetSize();
    for (NiUInt32 ui = 0; ui < uiSyncCount; ui++)
    {
        if (!pkMod->SupportsSubmitSyncPoint(m_kSubmitPoints.GetAt(ui)))
            return false;
    }

    uiSyncCount = m_kCompletePoints.GetSize();
    for (NiUInt32 ui = 0; ui < uiSyncCount; ui++)
    {
        if (!pkMod->SupportsCompleteSyncPoint(m_kCompletePoints.GetAt(ui)))
            return false;
    }

    return true;
}
