// Standalone Gamebryo 2.6 NiMain/NiShadowGenerator.cpp

typedef unsigned long size_t;
typedef void* NiTListIterator;

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

class NiMemObject {
public:
    static void* operator new(size_t stSize, const NiMemHint& kHint);
    static void operator delete(void* pvMem, size_t stElementSize);
};

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
};

class NiRTTI {
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiFixedString {
public:
    const char* m_kHandle;
    NiFixedString();
    ~NiFixedString();
    operator const char*() const { return m_kHandle; }
};

class NiStream {
public:
    static unsigned int GetVersion(unsigned int uiMajor, unsigned int uiMinor,
        unsigned int uiPatch, unsigned int uiInternal);
    unsigned int GetFileVersion() const;
    void LoadFixedString(NiFixedString& kString);
    void SaveFixedString(const NiFixedString& kString);
    bool RegisterFixedString(const NiFixedString& kString);
    void ReadLinkID();
    void ReadMultipleLinkIDs();
    unsigned int GetNumberOfLinkIDs();
    void* GetObjectFromLinkID();
    void SaveLinkID(void* pkObject);
    void* m_pkIstr;
    void* m_pkOstr;
};

template <class T>
void NiStreamLoadBinary(NiStream& kStream, T& kVal);
template <class T>
void NiStreamSaveBinary(NiStream& kStream, const T& kVal);

class NiCloningProcess {
public:
    enum CloneRelationBehavior {
        CLONE_RELATION_NONE,
        CLONE_RELATION_CLONEDONLY,
        CLONE_RELATION_ALL
    };
    unsigned char m_pad[0x18];
    struct {
        bool GetAt(const void* kKey, void*& kVal) const;
    }* m_pkCloneMap;
    CloneRelationBehavior m_eDynamicEffectRelationBehavior;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual ~NiObject();
    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
    void ProcessClone(NiCloningProcess& kCloning);
    void LoadBinary(NiStream& kStream);
    void LinkObject(NiStream& kStream);
    bool RegisterStreamables(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
    bool IsEqual(NiObject* pkObject);
    static const NiRTTI ms_RTTI;
};

template <class T>
class NiTListItem {
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template <class T>
class NiTPointerAllocator {
public:
    void* Allocate();
    void Deallocate(void* pvData);
};

template <class TheAllocator, class T>
class NiTListBase {
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
    TheAllocator m_kAllocator;

    inline NiTListBase() : m_pkHead(0), m_pkTail(0), m_uiCount(0) {}
    inline ~NiTListBase() { RemoveAll(); }
    inline unsigned int GetSize() const { return m_uiCount; }
    inline NiTListIterator GetHeadPos() const { return (NiTListIterator)m_pkHead; }
    inline NiTListIterator GetTailPos() const { return (NiTListIterator)m_pkTail; }
    inline T GetNext(NiTListIterator& kPos) const {
        NiTListItem<T>* pkItem = (NiTListItem<T>*)kPos;
        kPos = (NiTListIterator)pkItem->m_pkNext;
        return pkItem->m_element;
    }
    inline T GetPrev(NiTListIterator& kPos) const {
        NiTListItem<T>* pkItem = (NiTListItem<T>*)kPos;
        kPos = (NiTListIterator)pkItem->m_pkPrev;
        return pkItem->m_element;
    }
    inline void AddNodeTail(NiTListItem<T>* pkNode);
    inline void RemoveAll();
};

template <class TheAllocator, class T>
inline void NiTListBase<TheAllocator, T>::AddNodeTail(NiTListItem<T>* pkNode) {
    pkNode->m_pkNext = 0;
    pkNode->m_pkPrev = m_pkTail;
    if (m_pkTail)
        m_pkTail->m_pkNext = pkNode;
    else
        m_pkHead = pkNode;
    m_pkTail = pkNode;
    m_uiCount++;
}

template <class TheAllocator, class T>
inline void NiTListBase<TheAllocator, T>::RemoveAll() {
    NiTListItem<T>* pkCurr = m_pkHead;
    while (pkCurr) {
        NiTListItem<T>* pkDel = pkCurr;
        pkCurr = pkCurr->m_pkNext;
        m_kAllocator.Deallocate(pkDel);
    }
    m_uiCount = 0;
    m_pkHead = 0;
    m_pkTail = 0;
}

template <class TheAllocator, class T>
class NiTPointerListBase : public NiTListBase<TheAllocator, T> {
public:
    NiTListIterator AddTail(const T& element);
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const;
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);
};

template <class TheAllocator, class T>
NiTListIterator NiTPointerListBase<TheAllocator, T>::AddTail(const T& element) {
    NiTListItem<T>* pkNode = (NiTListItem<T>*)this->m_kAllocator.Allocate();
    pkNode->m_element = element;
    this->AddNodeTail(pkNode);
    return (NiTListIterator)pkNode;
}

template <class TheAllocator, class T>
NiTListIterator NiTPointerListBase<TheAllocator, T>::FindPos(const T& element, NiTListIterator kStart) const {
    NiTListItem<T>* pkNode = kStart ? (NiTListItem<T>*)kStart : this->m_pkHead;
    while (pkNode) {
        if (pkNode->m_element == element)
            return (NiTListIterator)pkNode;
        pkNode = pkNode->m_pkNext;
    }
    return 0;
}

template <class TheAllocator, class T>
T NiTPointerListBase<TheAllocator, T>::Remove(const T& element) {
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : T(0);
}

template <class TheAllocator, class T>
T NiTPointerListBase<TheAllocator, T>::RemovePos(NiTListIterator& kPos) {
    NiTListItem<T>* pkNode = (NiTListItem<T>*)kPos;
    if (pkNode == this->m_pkHead) {
        this->m_pkHead = pkNode->m_pkNext;
        if (this->m_pkHead)
            this->m_pkHead->m_pkPrev = 0;
        else
            this->m_pkTail = 0;
    } else if (pkNode == this->m_pkTail) {
        this->m_pkTail = pkNode->m_pkPrev;
        this->m_pkTail->m_pkNext = 0;
    } else {
        pkNode->m_pkPrev->m_pkNext = pkNode->m_pkNext;
        pkNode->m_pkNext->m_pkPrev = pkNode->m_pkPrev;
    }
    kPos = (NiTListIterator)pkNode->m_pkNext;
    T element = pkNode->m_element;
    this->m_kAllocator.Deallocate(pkNode);
    this->m_uiCount--;
    return element;
}

template <class T>
class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<size_t>, T> {};

class NiNode;
class NiRenderObject;
class NiShadowMap;
class NiShadowCubeMap;
class NiShadowTechnique;
class NiShadowRenderClick;
class NiDynamicEffect;
class NiPropertyState;
class NiDynamicEffectState;
class NiTransform;
class NiBound;
class NiAVObject;

typedef NiTPointerList<NiNode*> NiNodeList;
typedef NiTPointerList<NiRenderObject*> NiRenderObjectList;

class NiShaderConstantMap {
public:
    enum ObjectMappings {
        SCM_OBJ_SHADOWBIAS = 0x56,
        SCM_OBJ_SHADOW_VSM_POWER_EPSILON = 0x57
    };
};

class NiStencilProperty {
public:
    enum DrawMode {
        DRAW_CCW_OR_BOTH = 0,
        DRAW_CCW = 1,
        DRAW_CW = 2,
        DRAW_BOTH = 3
    };
    DrawMode GetDrawMode() const { return (DrawMode)((m_uFlags >> 10) & 3); }
    unsigned char m_pad[0x18];
    unsigned short m_uFlags;
};

class NiPropertyState {
public:
    NiStencilProperty* GetStencil() const;
};

class NiShadowRenderClick {
public:
    void MarkAsDirty();
    bool IsDirty() const;
    void SetGenerator(class NiShadowGenerator* pkGenerator);
};

class NiShadowMap {
public:
    enum TextureType {
        TT_SINGLE = 0,
        TT_CUBE = 1
    };
    TextureType GetTextureType() const { return m_eTextureType; }
    NiShadowRenderClick* GetRenderClick() const { return m_pkRenderClick; }
    unsigned char m_pad[0x10];
    TextureType m_eTextureType;
    NiShadowRenderClick* m_pkRenderClick;
};

class NiShadowCubeMap : public NiShadowMap {
public:
    unsigned int GetNumRenderClicks() const;
    NiShadowRenderClick* GetRenderClick(unsigned char ucIndex) const;
    static const NiRTTI ms_RTTI;
};

class NiShadowTechnique {
public:
    const NiFixedString& GetName() const { return m_kName; }
    float GetDefaultDepthBias(int eLightType, bool bBackfaces) const;
    void* m_vptr;
    NiFixedString m_kName;
};

class NiDynamicEffect : public NiObject {
public:
    enum EffectType {
        SHADOWLIGHT_INDEX = 4,
        SHADOW_INDEX_DIFF = 4
    };
    bool GetSwitch() const { return (m_uFlags & 1) != 0; }
    unsigned char GetEffectType() const { return m_ucEffectType; }
    void SetEffectType(unsigned char ucType) { m_ucEffectType = ucType; }
    void AssignShadowGenerator(class NiShadowGenerator* pkGenerator);
    const NiNodeList& GetAffectedNodeList() const { return m_kAffectedNodeList; }
    const NiNodeList& GetUnaffectedNodeList() const { return m_kUnaffectedNodeList; }
    unsigned char m_pad[0x100];
    unsigned short m_uFlags;
    unsigned char m_ucEffectType;
    NiNodeList m_kAffectedNodeList;
    NiNodeList m_kUnaffectedNodeList;
};

class NiAVObject : public NiObject {
public:
    bool IsNode() const;
    static const NiRTTI ms_RTTI;
};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const;
    NiAVObject* GetAt(unsigned int uiIndex) const;
    static const NiRTTI ms_RTTI;
};

class NiRenderObject : public NiAVObject {
public:
    void SetMaterialNeedsUpdate(bool bUpdate);
    static const NiRTTI ms_RTTI;
};

class NiShadowManager {
public:
    enum { MAX_ACTIVE_SHADOWTECHNIQUES = 16 };
    static NiShadowManager* GetShadowManager();
    static NiShadowTechnique* GetActiveShadowTechnique(unsigned short usIndex);
    static NiShadowTechnique* GetActiveShadowTechnique(const NiFixedString& kName);
    static void MakeShadowMapAvailable(NiShadowMap* pkShadowMap);
    static void MakeShadowCubeMapAvailable(NiShadowCubeMap* pkShadowCubeMap);
    static bool SetShadowGeneratorActiveState(class NiShadowGenerator* pkGenerator, bool bActive);
    static void AddShadowGenerator(class NiShadowGenerator* pkGenerator);
};

static inline bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject) {
    const NiRTTI* pkCurr = pkObject ? pkObject->GetRTTI() : 0;
    while (pkCurr) {
        if (pkCurr == pkRTTI) return true;
        pkCurr = pkCurr->m_pkBaseRTTI;
    }
    return false;
}

static inline void* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject) {
    return IsKindOf(pkRTTI, pkObject) ? (void*)pkObject : 0;
}

static inline int ConvertLightType(unsigned char ucEffectType) {
    return ucEffectType;
}

class NiShadowGenerator : public NiObject {
public:
    enum { AUTO_DETERMINE_SM_INDEX = 0xFF };
    enum {
        DIRTY_SHADOWMAP = 0x0001,
        DIRTY_RENDERVIEWS = 0x0002,
        STATIC = 0x0004,
        ACTIVE = 0x0008,
        RENDER_BACKFACES = 0x0010,
        STRICTLY_OBSERVE_SIZE_HINT = 0x0020,
        AUTO_CALC_NEAR_DIST = 0x0040,
        AUTO_CALC_FAR_DIST = 0x0080,
        AUTO_CALC_DIR_FRUSTUM_WIDTH = 0x0100,
        AUTO_CALC_DIR_FRUSTUM_POSITION = 0x0200
    };

    typedef bool (*AssignSMTextureCallback)(NiShadowGenerator*, NiRenderObject*, NiShadowMap*, unsigned int);
    typedef NiShadowMap* (*RetrieveSMTextureCallback)(NiShadowGenerator*, NiRenderObject*, unsigned int);
    typedef NiShadowMap* (*RetrieveOwnedShadowMap)(NiShadowGenerator*, unsigned int);
    typedef unsigned int (*ShadowMapCountCallback)(NiShadowGenerator*);
    typedef bool (*SetSMConstantCallback)(NiShadowGenerator*, NiRenderObject*, unsigned int, NiShaderConstantMap::ObjectMappings, void*);
    typedef bool (*GetSMConstantCallback)(void*, unsigned int, NiShadowGenerator*, NiRenderObject*, unsigned int, NiShaderConstantMap::ObjectMappings, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&, unsigned int);
    typedef void (*CleanupExtraDataCallback)(NiShadowGenerator*);

    unsigned short m_uFlags;
    NiShadowTechnique* m_pkShadowTechnique;
    NiNodeList m_kUnaffectedCasterList;
    NiNodeList m_kUnaffectedReceiverList;
    RetrieveSMTextureCallback m_pfnSMTextureRetrievalCallback;
    AssignSMTextureCallback m_pfnSMTextureAssignmentCallback;
    RetrieveOwnedShadowMap m_pfnOwnedSMCallback;
    ShadowMapCountCallback m_pfnSMCountCallback;
    SetSMConstantCallback m_pfnSMConstantDataAssignmentCallback;
    GetSMConstantCallback m_pfnSMConstantDataRetrievalCallback;
    CleanupExtraDataCallback m_pfnExtraDataCleanupCallback;
    NiDynamicEffect* m_pkDynEffect;
    void* m_pvExtraData;
    float m_fDepthBias;
    float m_fNearClippingDist;
    float m_fFarClippingDist;
    float m_fDirLightFrustumWidth;
    unsigned short m_usSizeHint;

    inline void SetBit(bool bVal, unsigned short uMask) {
        if (bVal) m_uFlags |= uMask; else m_uFlags &= ~uMask;
    }
    inline bool GetBit(unsigned short uMask) const { return (m_uFlags & uMask) != 0; }
    inline void SetRenderViewsDirty(bool b) { SetBit(b, DIRTY_RENDERVIEWS); }
    inline void SetStatic(bool b) { SetBit(b, STATIC); }
    inline void SetRenderBackfaces(bool b) { SetBit(b, RENDER_BACKFACES); }
    inline bool GetRenderBackfaces() { return GetBit(RENDER_BACKFACES); }
    inline void SetStrictlyObserveSizeHint(bool b) { SetBit(b, STRICTLY_OBSERVE_SIZE_HINT); }
    inline void SetAutoCalcNearClippingDist(bool b) { SetBit(b, AUTO_CALC_NEAR_DIST); }
    inline void SetAutoCalcFarClippingDist(bool b) { SetBit(b, AUTO_CALC_FAR_DIST); }
    inline void SetAutoCalcDirLightFrusturmWidth(bool b) { SetBit(b, AUTO_CALC_DIR_FRUSTUM_WIDTH); }
    inline void SetAutoCalcDirLightFrusturmPosition(bool b) { SetBit(b, AUTO_CALC_DIR_FRUSTUM_POSITION); }
    inline void SetExtraData(void* pv) { m_pvExtraData = pv; }
    inline void* GetExtraData() const { return m_pvExtraData; }
    inline float GetDepthBias() { return m_fDepthBias; }
    inline bool IsDepthBiasDefault() {
        return m_fDepthBias == m_pkShadowTechnique->GetDefaultDepthBias(ConvertLightType(m_pkDynEffect->GetEffectType()), GetRenderBackfaces());
    }
    inline NiShadowTechnique* GetShadowTechnique() const { return m_pkShadowTechnique; }
    inline NiDynamicEffect* GetAssignedDynamicEffect() const { return m_pkDynEffect; }
    inline unsigned int GetShadowMapCount() { return m_pfnSMCountCallback ? m_pfnSMCountCallback(this) : 0; }
    inline NiShadowMap* GetOwnedShadowMap(unsigned int uiIndex) { return m_pfnOwnedSMCallback ? m_pfnOwnedSMCallback(this, uiIndex) : 0; }
    inline void SetShadowMapGenerator(NiShadowMap* pkSM, NiShadowGenerator* pkGen) {
        NiShadowRenderClick* pkClick = pkSM->GetRenderClick();
        if (pkClick) pkClick->SetGenerator(pkGen);
    }
    inline void SetShadowCubeMapGenerator(NiShadowCubeMap* pkSCM, NiShadowGenerator* pkGen) {
        for (unsigned char uc = 0; uc < pkSCM->GetNumRenderClicks(); uc++) {
            NiShadowRenderClick* pkClick = pkSCM->GetRenderClick(uc);
            if (pkClick) pkClick->SetGenerator(pkGen);
        }
    }

    NiShadowGenerator();
    virtual ~NiShadowGenerator();
    void ReleaseAllShadowMaps();
    bool IsUnaffectedCasterNode(const NiNode* pkPossibleNode);
    bool IsUnaffectedCasterNodeHelper(NiNode* pkCurrNode, const NiNode* pkPossibleNode);
    void GetCasterGeometryList(NiRenderObjectList& kCasterList);
    void GetReceiverGeometryList(NiRenderObjectList& kReceiverList);
    void AdditiveListHelper(NiNode* pkNode, NiRenderObjectList* pkGeomList);
    void SubtractiveListHelper(NiNode* pkNode, NiRenderObjectList* pkGeomList);
    bool SetActive(bool bActive, bool bForceMaterialUpdate = false, bool bRetainShadowMaps = false);
    void ForceMaterialNeedsUpdate();
    void MarkShadowMapsDirty();
    bool AreShadowMapsDirty();
    static bool SingleShadowMapAssignmentCallback(NiShadowGenerator*, NiRenderObject*, NiShadowMap*, unsigned int);
    static NiShadowMap* SingleShadowMapRetrievalCallback(NiShadowGenerator*, NiRenderObject*, unsigned int);
    static NiShadowMap* SingleShadowMapGetOwnedCallback(NiShadowGenerator*, unsigned int);
    static unsigned int SingleShadowMapCountCallback(NiShadowGenerator*);
    static void SingleShadowMapCleanupCallback(NiShadowGenerator*);
    static bool DefaultGetShaderConstantCallback(void*, unsigned int, NiShadowGenerator*, NiRenderObject*, unsigned int, NiShaderConstantMap::ObjectMappings, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&, unsigned int);
    void CopyMembers(NiShadowGenerator* pkDest, NiCloningProcess& kCloning);
    bool RegisterStreamables(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
};

#ifndef EM2_SHADOW_CALLBACKS_ONLY
NiShadowGenerator::NiShadowGenerator() :
    m_pkShadowTechnique(0),
    m_pfnSMTextureRetrievalCallback(0),
    m_pfnSMTextureAssignmentCallback(0),
    m_pfnOwnedSMCallback(0),
    m_pfnSMCountCallback(0),
    m_pfnSMConstantDataAssignmentCallback(0),
    m_pfnSMConstantDataRetrievalCallback(0),
    m_pfnExtraDataCleanupCallback(0),
    m_pkDynEffect(0),
    m_pvExtraData(0),
    m_fDepthBias(0.0f),
    m_fNearClippingDist(0.0f),
    m_fFarClippingDist(0.0f),
    m_fDirLightFrustumWidth(0.0f),
    m_usSizeHint(1024)
{
    SetRenderViewsDirty(true);
    SetStatic(false);
    SetAutoCalcNearClippingDist(true);
    SetAutoCalcFarClippingDist(true);
    SetAutoCalcDirLightFrusturmWidth(true);
    SetAutoCalcDirLightFrusturmPosition(true);
    SetBit(true, ACTIVE);
    SetRenderBackfaces(true);
    SetStrictlyObserveSizeHint(false);

    if (NiShadowManager::GetShadowManager() == 0)
        return;
    else
        m_pkShadowTechnique = NiShadowManager::GetActiveShadowTechnique((unsigned short)0);
}

NiShadowGenerator::~NiShadowGenerator()
{
    ReleaseAllShadowMaps();
    if (m_pkDynEffect)
        m_pkDynEffect->AssignShadowGenerator(0);
}

void NiShadowGenerator::ReleaseAllShadowMaps()
{
    SetRenderViewsDirty(true);

    unsigned int uiSMCount = GetShadowMapCount();
    for (unsigned int ui = 0; ui < uiSMCount; ui++) {
        NiShadowMap* pkShadowMap = GetOwnedShadowMap(ui);
        switch (pkShadowMap->GetTextureType()) {
            case NiShadowMap::TT_SINGLE:
                SetShadowMapGenerator(pkShadowMap, 0);
                NiShadowManager::MakeShadowMapAvailable(pkShadowMap);
                break;
            case NiShadowMap::TT_CUBE:
                SetShadowCubeMapGenerator((NiShadowCubeMap*)pkShadowMap, 0);
                NiShadowManager::MakeShadowCubeMapAvailable((NiShadowCubeMap*)pkShadowMap);
                break;
            default:
                break;
        }
    }

    if (m_pfnExtraDataCleanupCallback)
        m_pfnExtraDataCleanupCallback(this);

    ForceMaterialNeedsUpdate();
}

bool NiShadowGenerator::IsUnaffectedCasterNode(const NiNode* pkPossibleNode)
{
    if (!pkPossibleNode)
        return false;

    NiTListIterator kPos = m_kUnaffectedCasterList.GetHeadPos();
    while (kPos) {
        NiNode* pkNode = m_kUnaffectedCasterList.GetNext(kPos);
        if (IsUnaffectedCasterNodeHelper(pkNode, pkPossibleNode))
            return true;
    }
    return false;
}

void NiShadowGenerator::GetCasterGeometryList(NiRenderObjectList& kCasterList)
{
    kCasterList.RemoveAll();
    if (!m_pkDynEffect)
        return;

    const NiNodeList& kAffectedNodeList = m_pkDynEffect->GetAffectedNodeList();
    NiTListIterator kIter = kAffectedNodeList.GetHeadPos();
    while (kIter) {
        NiNode* pkNode = kAffectedNodeList.GetNext(kIter);
        AdditiveListHelper(pkNode, &kCasterList);
    }

    const NiNodeList& kUnaffectedNodeList = m_pkDynEffect->GetUnaffectedNodeList();
    kIter = kUnaffectedNodeList.GetHeadPos();
    while (kIter) {
        NiNode* pkNode = kUnaffectedNodeList.GetNext(kIter);
        SubtractiveListHelper(pkNode, &kCasterList);
    }

    kIter = m_kUnaffectedCasterList.GetHeadPos();
    while (kIter) {
        NiNode* pkNode = m_kUnaffectedCasterList.GetNext(kIter);
        SubtractiveListHelper(pkNode, &kCasterList);
    }
}

void NiShadowGenerator::GetReceiverGeometryList(NiRenderObjectList& kReceiverList)
{
    kReceiverList.RemoveAll();
    if (!m_pkDynEffect)
        return;

    const NiNodeList& kAffectedNodeList = m_pkDynEffect->GetAffectedNodeList();
    NiTListIterator kIter = kAffectedNodeList.GetHeadPos();
    while (kIter) {
        NiNode* pkNode = kAffectedNodeList.GetNext(kIter);
        AdditiveListHelper(pkNode, &kReceiverList);
    }

    const NiNodeList& kUnaffectedNodeList = m_pkDynEffect->GetUnaffectedNodeList();
    kIter = kUnaffectedNodeList.GetHeadPos();
    while (kIter) {
        NiNode* pkNode = kUnaffectedNodeList.GetNext(kIter);
        SubtractiveListHelper(pkNode, &kReceiverList);
    }

    kIter = m_kUnaffectedReceiverList.GetHeadPos();
    while (kIter) {
        NiNode* pkNode = m_kUnaffectedReceiverList.GetNext(kIter);
        SubtractiveListHelper(pkNode, &kReceiverList);
    }
}

void NiShadowGenerator::AdditiveListHelper(NiNode* pkNode, NiRenderObjectList* pkGeomList)
{
    if (!pkNode)
        return;

    unsigned int uiChildCount = pkNode->GetArrayCount();
    for (unsigned int i = 0; i < uiChildCount; i++) {
        NiAVObject* pkChild = pkNode->GetAt(i);
        if (pkChild) {
            if (IsKindOf(&NiRenderObject::ms_RTTI, pkChild))
                pkGeomList->AddTail((NiRenderObject*)pkChild);
            else if (pkChild->IsNode())
                AdditiveListHelper((NiNode*)pkChild, pkGeomList);
        }
    }
}

void NiShadowGenerator::SubtractiveListHelper(NiNode* pkNode, NiRenderObjectList* pkGeomList)
{
    if (!pkNode)
        return;

    unsigned int uiChildCount = pkNode->GetArrayCount();
    for (unsigned int i = 0; i < uiChildCount; i++) {
        NiAVObject* pkChild = pkNode->GetAt(i);
        if (pkChild) {
            if (IsKindOf(&NiRenderObject::ms_RTTI, pkChild))
                pkGeomList->Remove((NiRenderObject*)pkChild);
            else if (pkChild->IsNode())
                SubtractiveListHelper((NiNode*)pkChild, pkGeomList);
        }
    }
}

bool NiShadowGenerator::SetActive(bool bActive, bool bForceMaterialUpdate, bool bRetainShadowMaps)
{
    if (!m_pkDynEffect)
        return false;

    bool bRetVal = true;
    if (bActive != GetBit(ACTIVE)) {
        if (!m_pkDynEffect->GetSwitch() && bActive)
            bRetVal = false;
        if (bRetVal && (!NiShadowManager::GetShadowManager() ||
            !NiShadowManager::SetShadowGeneratorActiveState(this, bActive)))
            bRetVal = false;
        if (bRetVal) {
            SetBit(bActive, ACTIVE);
            if (bActive == false && bRetainShadowMaps == false)
                ReleaseAllShadowMaps();
            if (bForceMaterialUpdate)
                ForceMaterialNeedsUpdate();
        }
    }

    if (GetBit(ACTIVE) && m_pkDynEffect->GetEffectType() < NiDynamicEffect::SHADOWLIGHT_INDEX) {
        m_pkDynEffect->SetEffectType(static_cast<unsigned char>(
            m_pkDynEffect->GetEffectType() + NiDynamicEffect::SHADOW_INDEX_DIFF));
    } else if (!GetBit(ACTIVE) && m_pkDynEffect->GetEffectType() >= NiDynamicEffect::SHADOWLIGHT_INDEX) {
        m_pkDynEffect->SetEffectType(static_cast<unsigned char>(
            m_pkDynEffect->GetEffectType() - NiDynamicEffect::SHADOW_INDEX_DIFF));
    }

    return bRetVal;
}

void NiShadowGenerator::ForceMaterialNeedsUpdate()
{
    NiRenderObjectList kReceiverList;
    GetReceiverGeometryList(kReceiverList);
    NiTListIterator kIter = kReceiverList.GetHeadPos();
    while (kIter) {
        NiRenderObject* pkGeom = kReceiverList.GetNext(kIter);
        pkGeom->SetMaterialNeedsUpdate(true);
    }
}

void NiShadowGenerator::MarkShadowMapsDirty()
{
    SetBit(true, DIRTY_SHADOWMAP);

    unsigned int uiSMCount = GetShadowMapCount();
    for (unsigned int ui = 0; ui < uiSMCount; ui++) {
        NiShadowMap* pkShadowMap = GetOwnedShadowMap(ui);
        if (pkShadowMap->GetTextureType() == NiShadowMap::TT_SINGLE) {
            NiShadowRenderClick* pkRenderClick = pkShadowMap->GetRenderClick();
            if (pkRenderClick)
                pkRenderClick->MarkAsDirty();
        } else {
            NiShadowCubeMap* pkShadowCubeMap = (NiShadowCubeMap*)DynamicCast(&NiShadowCubeMap::ms_RTTI, (const NiObject*)pkShadowMap);
            for (unsigned int uiIdx = 0; uiIdx < pkShadowCubeMap->GetNumRenderClicks(); uiIdx++) {
                NiShadowRenderClick* pkRenderClick = pkShadowCubeMap->GetRenderClick((unsigned char)uiIdx);
                if (pkRenderClick)
                    pkRenderClick->MarkAsDirty();
            }
        }
    }
}

bool NiShadowGenerator::AreShadowMapsDirty()
{
    if (!GetBit(DIRTY_SHADOWMAP))
        return false;

    unsigned int uiSMCount = GetShadowMapCount();
    if (!uiSMCount)
        return true;

    for (unsigned int ui = 0; ui < uiSMCount; ui++) {
        NiShadowMap* pkShadowMap = GetOwnedShadowMap(ui);
        if (pkShadowMap->GetTextureType() == NiShadowMap::TT_SINGLE) {
            NiShadowRenderClick* pkRenderClick = pkShadowMap->GetRenderClick();
            if (pkRenderClick && pkRenderClick->IsDirty())
                return true;
        } else {
            NiShadowCubeMap* pkShadowCubeMap = (NiShadowCubeMap*)DynamicCast(&NiShadowCubeMap::ms_RTTI, (const NiObject*)pkShadowMap);
            for (unsigned int uiIdx = 0; uiIdx < pkShadowCubeMap->GetNumRenderClicks(); uiIdx++) {
                NiShadowRenderClick* pkRenderClick = pkShadowCubeMap->GetRenderClick((unsigned char)uiIdx);
                if (pkRenderClick && pkRenderClick->IsDirty())
                    return true;
            }
        }
    }

    SetBit(false, DIRTY_SHADOWMAP);
    return false;
}

#endif

bool NiShadowGenerator::SingleShadowMapAssignmentCallback(
    NiShadowGenerator* pkGenerator, NiRenderObject*, NiShadowMap* pkShadowMap, unsigned int uiSMIndex)
{
    if (uiSMIndex > 0)
        return false;
    pkGenerator->SetExtraData((void*)pkShadowMap);
    return true;
}

NiShadowMap* NiShadowGenerator::SingleShadowMapRetrievalCallback(
    NiShadowGenerator* pkGenerator, NiRenderObject*, unsigned int uiSMIndex)
{
    if (uiSMIndex != AUTO_DETERMINE_SM_INDEX && uiSMIndex > 0)
        return 0;
    return (NiShadowMap*)pkGenerator->GetExtraData();
}

NiShadowMap* NiShadowGenerator::SingleShadowMapGetOwnedCallback(
    NiShadowGenerator* pkGenerator, unsigned int uiIndex)
{
    if (uiIndex > 0)
        return 0;
    return (NiShadowMap*)pkGenerator->m_pvExtraData;
}

unsigned int NiShadowGenerator::SingleShadowMapCountCallback(
    NiShadowGenerator* pkGenerator)
{
    if (pkGenerator->m_pvExtraData)
        return 1;
    return 0;
}

void NiShadowGenerator::SingleShadowMapCleanupCallback(
    NiShadowGenerator* pkGenerator)
{
    pkGenerator->SetExtraData(0);
}

#ifndef EM2_SHADOW_CALLBACKS_ONLY
bool NiShadowGenerator::DefaultGetShaderConstantCallback(
    void* pvData, unsigned int uiDataSize, NiShadowGenerator* pkGenerator,
    NiRenderObject*, unsigned int, NiShaderConstantMap::ObjectMappings eMapping,
    const NiPropertyState* pkState, const NiDynamicEffectState*,
    const NiTransform&, const NiBound&, unsigned int)
{
    float* pfData = (float*)pvData;
    switch (eMapping) {
        case NiShaderConstantMap::SCM_OBJ_SHADOWBIAS: {
            float fDepthBias = pkGenerator->GetDepthBias();
            if (pkState->GetStencil()->GetDrawMode() == NiStencilProperty::DRAW_BOTH &&
                pkGenerator->GetRenderBackfaces() &&
                pkGenerator->IsDepthBiasDefault())
            {
                fDepthBias = pkGenerator->GetShadowTechnique()->GetDefaultDepthBias(
                    ConvertLightType(pkGenerator->GetAssignedDynamicEffect()->GetEffectType()),
                    false);
            }
            pfData[0] = fDepthBias;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return true;
        }
        case NiShaderConstantMap::SCM_OBJ_SHADOW_VSM_POWER_EPSILON: {
            pfData[0] = 10.0f;
            pfData[1] = 0.001f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return true;
        }
        default:
            return false;
    }
}

void NiShadowGenerator::CopyMembers(NiShadowGenerator* pkDest, NiCloningProcess& kCloning)
{
    NiObject::CopyMembers(pkDest, kCloning);
    pkDest->m_pkShadowTechnique = m_pkShadowTechnique;
    pkDest->m_uFlags = m_uFlags;
    pkDest->m_fDepthBias = m_fDepthBias;
    pkDest->m_fNearClippingDist = m_fNearClippingDist;
    pkDest->m_fFarClippingDist = m_fFarClippingDist;
    pkDest->m_fDirLightFrustumWidth = m_fDirLightFrustumWidth;
    pkDest->m_usSizeHint = m_usSizeHint;
}

bool NiShadowGenerator::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;
    return kStream.RegisterFixedString(m_pkShadowTechnique->GetName());
}

void NiShadowGenerator::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    kStream.SaveFixedString(m_pkShadowTechnique->GetName());
    NiStreamSaveBinary(kStream, m_uFlags);

    unsigned int uiCasterCount = m_kUnaffectedCasterList.GetSize();
    NiStreamSaveBinary(kStream, uiCasterCount);
    NiTListIterator kIter = m_kUnaffectedCasterList.GetHeadPos();
    while (kIter)
        kStream.SaveLinkID(m_kUnaffectedCasterList.GetNext(kIter));

    unsigned int uiUnaffectedCount = m_kUnaffectedReceiverList.GetSize();
    NiStreamSaveBinary(kStream, uiUnaffectedCount);
    kIter = m_kUnaffectedReceiverList.GetHeadPos();
    while (kIter)
        kStream.SaveLinkID(m_kUnaffectedReceiverList.GetNext(kIter));

    kStream.SaveLinkID(m_pkDynEffect);
    NiStreamSaveBinary(kStream, m_fDepthBias);
    NiStreamSaveBinary(kStream, m_usSizeHint);
    NiStreamSaveBinary(kStream, m_fNearClippingDist);
    NiStreamSaveBinary(kStream, m_fFarClippingDist);
    NiStreamSaveBinary(kStream, m_fDirLightFrustumWidth);
}
#endif
