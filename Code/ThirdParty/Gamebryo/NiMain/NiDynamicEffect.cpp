extern "C" {
typedef unsigned int size_t;
typedef unsigned int NiUInt32;
typedef unsigned char NiBool;
}

class NiRTTI;
class NiObject;
class NiAVObject;
class NiDynamicEffect;
class NiNode;
class NiShadowGenerator;
class NiStream;
class NiCloningProcess;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

class NiTDefaultAllocator_Node
{
public:
    void* Allocate();
    void Deallocate(void* p);
};

template <class TheAllocator, class T>
class NiTListBase
{
public:
    inline unsigned int GetSize() const { return m_kAllocator.m_uiCount; }
    inline bool IsEmpty() const { return m_kAllocator.m_uiCount == 0; }
    inline void RemoveAll()
    {
        NiTListItem<T>* pkCurr = m_pkHead;
        while (pkCurr)
        {
            NiTListItem<T>* pkDel = pkCurr;
            pkCurr = pkCurr->m_pkNext;
            DeleteItem(pkDel);
        }
        m_kAllocator.m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
    inline NiTListIterator GetHeadPos() const { return m_pkHead; }
    inline NiTListIterator GetTailPos() const { return m_pkTail; }

protected:
    NiTListBase() : m_pkHead(0), m_pkTail(0) { m_kAllocator.m_uiCount = 0; }
    virtual ~NiTListBase() {}
    virtual NiTListItem<T>* NewItem() = 0;
    virtual void DeleteItem(NiTListItem<T>* pkItem) = 0;

    inline void AddNodeHead(NiTListItem<T>* pkNode)
    {
        pkNode->m_pkPrev = 0;
        pkNode->m_pkNext = m_pkHead;
        if (m_pkHead)
            m_pkHead->m_pkPrev = pkNode;
        else
            m_pkTail = pkNode;
        m_pkHead = pkNode;
        m_kAllocator.m_uiCount++;
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;

    struct AntiBloatAllocator : public TheAllocator
    {
        unsigned int m_uiCount;
    };
    AntiBloatAllocator m_kAllocator;
};

extern "C" void NiTPointerList_DeleteItem(void* pkThis, void* pkItem);

template <class TheAllocator, class T>
class NiTPointerListBase : public NiTListBase<TheAllocator, T>
{
public:
    virtual ~NiTPointerListBase() { this->RemoveAll(); }
    inline const T& GetHead() const { return this->m_pkHead->m_element; }
    inline const T& GetNext(NiTListIterator& kPos) const
    {
        const T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    inline const T& GetPrev(NiTListIterator& kPos) const
    {
        const T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkPrev;
        return element;
    }
    inline T RemoveHead()
    {
        NiTListItem<T>* pkNode = this->m_pkHead;
        this->m_pkHead = this->m_pkHead->m_pkNext;
        if (this->m_pkHead)
            this->m_pkHead->m_pkPrev = 0;
        else
            this->m_pkTail = 0;
        T element = pkNode->m_element;
        this->DeleteItem(pkNode);
        this->m_kAllocator.m_uiCount--;
        return element;
    }
    inline T RemoveTail()
    {
        NiTListItem<T>* pkNode = this->m_pkTail;
        this->m_pkTail = this->m_pkTail->m_pkPrev;
        if (this->m_pkTail)
            this->m_pkTail->m_pkNext = 0;
        else
            this->m_pkHead = 0;
        T element = pkNode->m_element;
        this->DeleteItem(pkNode);
        this->m_kAllocator.m_uiCount--;
        return element;
    }
    inline T RemovePos(NiTListIterator& kPos)
    {
        NiTListItem<T>* pkNode = (NiTListItem<T>*)kPos;
        if (pkNode == this->m_pkHead)
        {
            kPos = pkNode->m_pkNext;
            return RemoveHead();
        }
        if (pkNode == this->m_pkTail)
        {
            kPos = 0;
            return RemoveTail();
        }
        NiTListItem<T>* pkPrev = pkNode->m_pkPrev;
        NiTListItem<T>* pkNext = pkNode->m_pkNext;
        kPos = pkNext;
        if (pkPrev)
            pkPrev->m_pkNext = pkNext;
        if (pkNext)
            pkNext->m_pkPrev = pkPrev;
        T element = pkNode->m_element;
        this->DeleteItem(pkNode);
        this->m_kAllocator.m_uiCount--;
        return element;
    }
    inline void AddHead(const T& element)
    {
        NiTListItem<T>* pkNode = (NiTListItem<T>*)this->NewItem();
        pkNode->m_element = element;
        this->AddNodeHead(pkNode);
    }
    inline T Remove(const T& element)
    {
        NiTListIterator kPos = FindPos(element);
        return kPos ? RemovePos(kPos) : element;
    }
    inline NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = this->GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

protected:
    virtual NiTListItem<T>* NewItem()
    {
        return (NiTListItem<T>*)this->m_kAllocator.Allocate();
    }
    virtual void DeleteItem(NiTListItem<T>* pkItem)
    {
        NiTPointerList_DeleteItem(this, pkItem);
    }
};

template <class T>
class NiTPointerList : public NiTPointerListBase<NiTDefaultAllocator_Node, T>
{
};

typedef NiTPointerList<NiNode*> NiNodeList;

template <class TKEY, class TVAL>
class NiTMapItem
{
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class TKEY, class TVAL>
class NiTPointerMap
{
public:
    virtual ~NiTPointerMap();
    NiUInt32 m_uiHashSize;
    NiTMapItem<TKEY, TVAL>** m_ppkHashTable;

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
};

class NiCloningProcess
{
public:
    enum CloneRelationBehavior
    {
        CLONE_RELATION_NONE,
        CLONE_RELATION_CLONEDONLY,
        CLONE_RELATION_ALL
    };
    NiTPointerMap<NiObject*, NiObject*>* m_pkCloneMap;
    NiTPointerMap<NiObject*, bool>* m_pkProcessMap;
    int m_eCopyType;
    CloneRelationBehavior m_eAffectedNodeRelationBehavior;
    CloneRelationBehavior m_eDynamicEffectRelationBehavior;
    char m_cAppendChar;
};

class NiStream
{
public:
    virtual ~NiStream();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void SaveLinkID(const NiObject* pkObject);
    virtual void vslot14();
    virtual void vslot15();
    virtual NiObject* GetObjectFromLinkID();

    unsigned char m_pad0[0x14];
    unsigned int m_uiFileVersion;
    inline unsigned int GetFileVersion() const { return m_uiFileVersion; }
    static inline unsigned int GetVersion(unsigned int uiMajor, unsigned int uiMinor,
        unsigned int uiPatch, unsigned int uiInternal)
    {
        return (uiMajor << 24) | (uiMinor << 16) | (uiPatch << 8) | uiInternal;
    }

    unsigned int ReadMultipleLinkIDs();
    unsigned int GetNumberOfLinkIDs();
};

void NiStreamLoadBinary(NiStream& kStream, NiBool& bValue);
void NiStreamSaveBinary(NiStream& kStream, const NiBool& bValue);
void NiStreamSaveBinary(NiStream& kStream, const int& iValue);

class NiMemObject
{
public:
    static void* operator new(unsigned long stSize);
    static void operator delete(void* pvMem, unsigned long stElementSize);
};

class NiRefObject : public NiMemObject
{
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual void vobj2();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
};

class NiAVObject : public NiObject
{
public:
    virtual ~NiAVObject();
    void CopyMembers(NiAVObject* pkDest, NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);

    unsigned char m_pad[0xAC - 8];
};

class NiNode : public NiAVObject
{
public:
    void AttachEffect(NiDynamicEffect* pkEffect);
    void DetachEffect(NiDynamicEffect* pkEffect);
};

class NiShadowManager
{
public:
    static NiShadowManager* ms_pkShadowManager;
    static inline NiShadowManager* GetShadowManager() { return ms_pkShadowManager; }
    static bool AddShadowGenerator(NiShadowGenerator* pkGenerator);
    static bool DeleteShadowGenerator(NiShadowGenerator* pkGenerator);
};

class NiShadowGenerator : public NiObject
{
public:
    bool SetActive(bool bActive, bool bForceMaterialUpdate = false,
        bool bRetainShadowMaps = false);
    inline void SetDynamicEffect(NiDynamicEffect* pkEffect);
    virtual void ProcessClone(NiCloningProcess& kCloning);

    unsigned char m_padSG[0x4C - 8];
    NiDynamicEffect* m_pkDynEffect;
};

class NiDynamicEffect : public NiAVObject
{
public:
    enum EffectType
    {
        AMBIENT_LIGHT = 0,
        POINT_LIGHT = 2,
        DIR_LIGHT = 3,
        SPOT_LIGHT = 4,
        SHADOWPOINT_LIGHT = 5,
        SHADOWDIR_LIGHT = 6,
        SHADOWSPOT_LIGHT = 7,
        TEXTURE_EFFECT = 8,
        MAX_TYPES = TEXTURE_EFFECT + 1,
        MAX_LIGHT_TYPE = SHADOWSPOT_LIGHT,
        LIGHT_INDEX = POINT_LIGHT,
        SHADOWLIGHT_INDEX = SHADOWPOINT_LIGHT,
        SHADOW_INDEX_DIFF = SHADOWPOINT_LIGHT - POINT_LIGHT
    };

    virtual ~NiDynamicEffect();
    void AssignShadowGenerator(NiShadowGenerator* pkShadowGenerator);
    inline bool GetSwitch() const { return m_bOn; }
    void AttachAffectedNode(NiNode* pkAffectedNode);
    void DetachAffectedNode(NiNode* pkAffectedNode);
    void DetachAllAffectedNodes();
    void AttachUnaffectedNode(NiNode* pkUnaffectedNode);
    void DetachAllUnaffectedNodes();
    bool IsUnaffectedNode(NiNode* pkPossibleNode);
    void CopyMembers(NiDynamicEffect* pkDest, NiCloningProcess& kCloning);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);

protected:
    bool m_bOn;
    unsigned char m_ucEffectType;
    int m_iIndex;
    unsigned int m_uiPushCount;
    unsigned int m_uiRevID;
    NiShadowGenerator* m_pkShadowGenerator;
    NiNodeList m_kAffectedNodeList;
    NiNodeList m_kUnaffectedNodeList;
};

inline void NiShadowGenerator::SetDynamicEffect(NiDynamicEffect* pkEffect)
{
    m_pkDynEffect = pkEffect;
    if (m_pkDynEffect && !m_pkDynEffect->GetSwitch())
        SetActive(false);
}

NiDynamicEffect::~NiDynamicEffect()
{
    DetachAllAffectedNodes();
    DetachAllUnaffectedNodes();
    if (m_pkShadowGenerator)
    {
        m_pkShadowGenerator->SetDynamicEffect(0);
        if (NiShadowManager::GetShadowManager())
        {
            NiShadowManager::DeleteShadowGenerator(m_pkShadowGenerator);
        }
    }
}

void NiDynamicEffect::AttachAffectedNode(NiNode* pkAffectedNode)
{
    if (m_kAffectedNodeList.FindPos(pkAffectedNode))
        return;

    m_kAffectedNodeList.AddHead(pkAffectedNode);
    pkAffectedNode->AttachEffect(this);
}

void NiDynamicEffect::DetachAffectedNode(NiNode* pkAffectedNode)
{
    NiTListIterator kPos = m_kAffectedNodeList.FindPos(pkAffectedNode);
    if (!kPos)
        return;

    m_kAffectedNodeList.RemovePos(kPos);
    pkAffectedNode->DetachEffect(this);
}

void NiDynamicEffect::DetachAllAffectedNodes()
{
    while (!m_kAffectedNodeList.IsEmpty())
    {
        NiNode* pkNode = m_kAffectedNodeList.GetHead();
        m_kAffectedNodeList.RemoveHead();
        pkNode->DetachEffect(this);
    }
}

void NiDynamicEffect::AttachUnaffectedNode(NiNode* pkUnaffectedNode)
{
    if (m_kUnaffectedNodeList.FindPos(pkUnaffectedNode))
        return;

    m_kUnaffectedNodeList.AddHead(pkUnaffectedNode);
}

void NiDynamicEffect::DetachAllUnaffectedNodes()
{
    while (!m_kUnaffectedNodeList.IsEmpty())
    {
        m_kUnaffectedNodeList.RemoveHead();
    }
}

void NiDynamicEffect::AssignShadowGenerator(
    NiShadowGenerator* pkShadowGenerator)
{
    m_pkShadowGenerator = pkShadowGenerator;

    if (m_pkShadowGenerator && m_ucEffectType < SHADOWLIGHT_INDEX)
        m_ucEffectType += SHADOW_INDEX_DIFF;
    else if (!m_pkShadowGenerator && m_ucEffectType >= SHADOWLIGHT_INDEX)
        m_ucEffectType -= SHADOW_INDEX_DIFF;
}

void NiDynamicEffect::CopyMembers(NiDynamicEffect* pkDest,
    NiCloningProcess& kCloning)
{
    NiAVObject::CopyMembers(pkDest, kCloning);

    pkDest->m_uiPushCount = m_uiPushCount;
    pkDest->m_uiRevID = m_uiRevID;
    pkDest->m_bOn = m_bOn;
    pkDest->m_pkShadowGenerator = 0;

    if (m_pkShadowGenerator)
    {
        NiShadowGenerator* pkShadowGenerator = (NiShadowGenerator*)
            m_pkShadowGenerator->CreateClone(kCloning);
        pkShadowGenerator->SetDynamicEffect(pkDest);

        if (NiShadowManager::GetShadowManager())
        {
            NiShadowManager::AddShadowGenerator(pkShadowGenerator);
        }
        else
        {
            pkDest->m_pkShadowGenerator = pkShadowGenerator;
        }
    }
}

void NiDynamicEffect::ProcessClone(NiCloningProcess& kCloning)
{
    NiObject* pkClone = 0;
    kCloning.m_pkCloneMap->GetAt(this, pkClone);
    NiDynamicEffect* pkDest = (NiDynamicEffect*)pkClone;

    if (m_pkShadowGenerator)
    {
        m_pkShadowGenerator->ProcessClone(kCloning);
    }

    if (kCloning.m_eDynamicEffectRelationBehavior !=
        NiCloningProcess::CLONE_RELATION_NONE)
    {
        NiTListIterator kIter = m_kAffectedNodeList.GetTailPos();
        while (kIter)
        {
            NiNode* pkAffectedNode = m_kAffectedNodeList.GetPrev(kIter);
            if (kCloning.m_pkCloneMap->GetAt(pkAffectedNode, pkClone))
            {
                pkAffectedNode = (NiNode*)pkClone;
            }
            else if (kCloning.m_eDynamicEffectRelationBehavior ==
                NiCloningProcess::CLONE_RELATION_CLONEDONLY)
            {
                pkAffectedNode = 0;
            }

            if (pkAffectedNode)
            {
                pkDest->AttachAffectedNode(pkAffectedNode);
            }
        }

        kIter = m_kUnaffectedNodeList.GetTailPos();
        while (kIter)
        {
            NiNode* pkUnaffectedNode = m_kUnaffectedNodeList.GetPrev(kIter);
            if (kCloning.m_pkCloneMap->GetAt(pkUnaffectedNode, pkClone))
            {
                pkUnaffectedNode = (NiNode*)pkClone;
            }
            else if (kCloning.m_eDynamicEffectRelationBehavior ==
                NiCloningProcess::CLONE_RELATION_CLONEDONLY)
            {
                pkUnaffectedNode = 0;
            }

            if (pkUnaffectedNode)
            {
                pkDest->AttachUnaffectedNode(pkUnaffectedNode);
            }
        }
    }
}

void NiDynamicEffect::LoadBinary(NiStream& kStream)
{
    NiAVObject::LoadBinary(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 102))
    {
        NiBool bValue;
        NiStreamLoadBinary(kStream, bValue);
        m_bOn = (bValue != 0);
    }

    kStream.ReadMultipleLinkIDs();
}

void NiDynamicEffect::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);

    unsigned int uiSize = kStream.GetNumberOfLinkIDs();

    while (uiSize--)
    {
        NiNode* pkNode = (NiNode*)kStream.GetObjectFromLinkID();

        if (pkNode)
        {
            m_kUnaffectedNodeList.AddHead(pkNode);
        }
    }
}

bool NiDynamicEffect::RegisterStreamables(NiStream& kStream)
{
    if (!NiAVObject::RegisterStreamables(kStream))
        return false;

    if (m_pkShadowGenerator)
        return m_pkShadowGenerator->RegisterStreamables(kStream);

    return true;
}

void NiDynamicEffect::SaveBinary(NiStream& kStream)
{
    NiAVObject::SaveBinary(kStream);

    NiBool bValue = m_bOn;
    NiStreamSaveBinary(kStream, bValue);

    int iListSize = m_kUnaffectedNodeList.GetSize();
    NiStreamSaveBinary(kStream, iListSize);
    if (iListSize > 0)
    {
        NiTListIterator kPos = m_kUnaffectedNodeList.GetTailPos();
        while (kPos)
        {
            kStream.SaveLinkID(m_kUnaffectedNodeList.GetPrev(kPos));
        }
    }
}

bool NiDynamicEffect::IsEqual(NiObject* pkObject)
{
    if (!NiAVObject::IsEqual(pkObject))
        return false;

    NiDynamicEffect* pkEffect = (NiDynamicEffect*)pkObject;

    unsigned int uiCount0 = m_kAffectedNodeList.GetSize();
    unsigned int uiCount1 = pkEffect->m_kAffectedNodeList.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    if (uiCount0 > 0)
    {
        NiTListIterator kPos0 = m_kAffectedNodeList.GetHeadPos();
        NiTListIterator kPos1 = pkEffect->m_kAffectedNodeList.GetHeadPos();
        while (kPos0)
        {
            NiNode* pkNode0 = m_kAffectedNodeList.GetNext(kPos0);
            NiNode* pkNode1 = pkEffect->m_kAffectedNodeList.GetNext(kPos1);

            if ((pkNode0 && !pkNode1) || (!pkNode0 && pkNode1))
                return false;
        }
    }

    uiCount0 = m_kUnaffectedNodeList.GetSize();
    uiCount1 = pkEffect->m_kUnaffectedNodeList.GetSize();
    if (uiCount0 != uiCount1)
        return false;

    if (uiCount0 > 0)
    {
        NiTListIterator kPos0 = m_kUnaffectedNodeList.GetHeadPos();
        NiTListIterator kPos1 = pkEffect->m_kUnaffectedNodeList.GetHeadPos();
        while (kPos0)
        {
            NiNode* pkNode0 = m_kUnaffectedNodeList.GetNext(kPos0);
            NiNode* pkNode1 = pkEffect->m_kUnaffectedNodeList.GetNext(kPos1);

            if ((pkNode0 && !pkNode1) || (!pkNode0 && pkNode1))
                return false;
        }
    }
    return true;
}

bool NiDynamicEffect::IsUnaffectedNode(NiNode* pkPossibleNode)
{
    NiTListIterator kPos = m_kUnaffectedNodeList.GetHeadPos();
    while (kPos)
    {
        NiNode* pkNode = m_kUnaffectedNodeList.GetNext(kPos);
        if (pkNode == pkPossibleNode)
            return true;
    }
    return false;
}
