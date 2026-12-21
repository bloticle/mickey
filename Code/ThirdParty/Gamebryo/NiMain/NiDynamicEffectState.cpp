#ifndef NULL
#define NULL 0
#endif

typedef unsigned long size_t;
typedef void* NiDynEffectStateIter;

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

class NiDynamicEffect {
public:
    enum EffectType {
        MAX_LIGHT_TYPE = 7
    };
    unsigned char m_pad0[0xAD];
    unsigned char m_ucEffectType;
    unsigned char m_pad1[2];
    int m_iIndex;

    inline EffectType GetEffectType() const { return (EffectType)m_ucEffectType; }
    inline int GetIndex() const { return m_iIndex; }
};

class NiTextureEffect : public NiDynamicEffect {
public:
    enum TextureType {
        PROJECTED_LIGHT = 0,
        PROJECTED_SHADOW = 1,
        ENVIRONMENT_MAP = 2,
        FOG_MAP = 3
    };
    unsigned char m_pad2[0x14C - 0xB4];
    TextureType m_eTextureType;
    inline TextureType GetTextureType() const { return m_eTextureType; }
};

class NiDynamicEffectState : public NiRefObject {
public:
    virtual ~NiDynamicEffectState();
    void AddEffect(NiDynamicEffect* pEffect);
    void RemoveEffect(NiDynamicEffect* pEffect);

    inline NiDynEffectStateIter GetProjLightHeadPos() const { return m_pProjLightList; }
    inline NiDynEffectStateIter GetProjShadowHeadPos() const { return m_pProjShadowList; }
    inline NiTextureEffect* GetEnvironmentMap() const { return m_pEnvMap; }
    inline NiTextureEffect* GetFogMap() const { return m_pFogMap; }

protected:
    void SetMultiTexture();

    class ListItem : public NiMemObject {
    public:
        ListItem* m_pNext;
        NiDynamicEffect* m_pItem;
    };

    static void ListInsertSorted(ListItem*& pL, NiDynamicEffect* pItem);
    static void ListRemove(ListItem*& pL, NiDynamicEffect* pItem);

    bool m_bMultiTexture;
    ListItem* m_pLightList;
    ListItem* m_pProjLightList;
    ListItem* m_pProjShadowList;
    NiTextureEffect* m_pEnvMap;
    NiTextureEffect* m_pFogMap;
};

void NiDynamicEffectState::AddEffect(NiDynamicEffect* pEffect)
{
    if (!pEffect)
        return;

    if (pEffect->GetEffectType() <= NiDynamicEffect::MAX_LIGHT_TYPE)
        ListInsertSorted(m_pLightList, pEffect);
    else
    {
        const NiTextureEffect::TextureType eTex =
            ((NiTextureEffect*)pEffect)->GetTextureType();

        switch (eTex)
        {
            case NiTextureEffect::PROJECTED_LIGHT:
                ListInsertSorted(m_pProjLightList, pEffect);
                break;
            case NiTextureEffect::PROJECTED_SHADOW:
                ListInsertSorted(m_pProjShadowList, pEffect);
                break;
            case NiTextureEffect::ENVIRONMENT_MAP:
                m_pEnvMap = (NiTextureEffect*)pEffect;
                break;
            case NiTextureEffect::FOG_MAP:
                m_pFogMap = (NiTextureEffect*)pEffect;
                break;
            default:
                break;
        }

        m_bMultiTexture = true;
    }
}

void NiDynamicEffectState::RemoveEffect(NiDynamicEffect* pEffect)
{
    if (!pEffect)
        return;

    if (pEffect->GetEffectType() <= NiDynamicEffect::MAX_LIGHT_TYPE)
        ListRemove(m_pLightList, pEffect);
    else
    {
        const NiTextureEffect::TextureType eTex =
            ((NiTextureEffect*)pEffect)->GetTextureType();

        switch (eTex)
        {
            case NiTextureEffect::PROJECTED_LIGHT:
                ListRemove(m_pProjLightList, pEffect);
                break;
            case NiTextureEffect::PROJECTED_SHADOW:
                ListRemove(m_pProjShadowList, pEffect);
                break;
            case NiTextureEffect::ENVIRONMENT_MAP:
                if (pEffect == m_pEnvMap)
                    m_pEnvMap = 0;
                break;
            case NiTextureEffect::FOG_MAP:
                if (pEffect == m_pFogMap)
                    m_pFogMap = 0;
                break;
            default:
                break;
        }

        SetMultiTexture();
    }
}

void NiDynamicEffectState::SetMultiTexture()
{
    m_bMultiTexture =
        GetProjLightHeadPos() != NULL ||
        GetProjShadowHeadPos() != NULL ||
        GetEnvironmentMap() != NULL ||
        GetFogMap() != NULL;
}

void NiDynamicEffectState::ListInsertSorted(ListItem*& pL,
    NiDynamicEffect* pItem)
{
    int iIndex = pItem->GetIndex();

    if (!pL || (iIndex < pL->m_pItem->GetIndex()))
    {
        ListItem* pNew = new (NiMemHint(0)) ListItem;
        pNew->m_pItem = pItem;
        pNew->m_pNext = pL;
        pL = pNew;
    }
    else if (iIndex == pL->m_pItem->GetIndex())
        return;
    else
    {
        ListItem* pIter = pL;
        ListItem* pNext = pL->m_pNext;

        while (pNext && (iIndex > pNext->m_pItem->GetIndex()))
        {
            pIter = pNext;
            pNext = pIter->m_pNext;
        }

        if (pNext && (iIndex == pNext->m_pItem->GetIndex()))
            return;

        ListItem* pNew = new (NiMemHint(0)) ListItem;
        pNew->m_pItem = pItem;
        pNew->m_pNext = pNext;
        pIter->m_pNext = pNew;
    }
}

void NiDynamicEffectState::ListRemove(ListItem*& pL, NiDynamicEffect* pItem)
{
    int iIndex = pItem->GetIndex();

    if (!pL || (iIndex < pL->m_pItem->GetIndex()))
        return;
    else if (iIndex == pL->m_pItem->GetIndex())
    {
        ListItem* pKill = pL;
        pL = pL->m_pNext;
        delete pKill;
    }
    else
    {
        ListItem* pIter = pL;
        ListItem* pNext = pL->m_pNext;

        while (pNext && (iIndex > pNext->m_pItem->GetIndex()))
        {
            pIter = pNext;
            pNext = pIter->m_pNext;
        }

        if (pNext && (iIndex == pNext->m_pItem->GetIndex()))
        {
            pIter->m_pNext = pNext->m_pNext;
            delete pNext;
        }
    }
}
