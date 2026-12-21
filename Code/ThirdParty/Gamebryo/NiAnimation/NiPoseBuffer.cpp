extern "C" {
typedef unsigned int size_t;
void* memset(void*, int, size_t);
}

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

class NiObject {
public:
    virtual ~NiObject();
    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    inline operator T*() const { return m_pObject; }
};

class NiColorA {
public:
    float r, g, b, a;
};

class NiPoint3 {
public:
    float x, y, z;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
};

class NiControllerSequence;
class NiEvaluator;
class NiEvaluatorSPData;

enum NiPoseBufferChannelType {
    PBCOLORCHANNEL = 1,
    PBBOOLCHANNEL = 2,
    PBFLOATCHANNEL = 4,
    PBPOINT3CHANNEL = 8,
    PBROTCHANNEL = 16,
    PBREFERENCEDCHANNEL = 32,
    PBINVALIDCHANNEL = 0x7fff
};

class NiPoseBufferHandle {
public:
    inline NiPoseBufferHandle(NiPoseBufferChannelType ePBChannelType,
        unsigned short usChannelIndex) :
        m_usPBChannelType((unsigned short)ePBChannelType),
        m_usChannelIndex(usChannelIndex) {}
    inline NiPoseBufferHandle() :
        m_usPBChannelType(PBINVALIDCHANNEL), m_usChannelIndex(0) {}
    inline NiPoseBufferChannelType GetChannelType() const
    {
        return (NiPoseBufferChannelType)m_usPBChannelType;
    }
    inline unsigned short GetChannelIndex() const
    {
        return m_usChannelIndex;
    }
protected:
    unsigned short m_usPBChannelType;
    unsigned short m_usChannelIndex;
};

class NiPoseBinding : public NiObject {
public:
    void* m_kAccumRootName;
    unsigned short m_usNonAccumStartIndex;
    unsigned short m_usNumTotalBindings;
    unsigned short* m_pusBindInfoIndexList;
    void* m_pkBindInfoList;
    unsigned short m_usNumBindInfos;
    unsigned short m_usTableSize;
    unsigned short* m_pusHashTable;
    unsigned short m_usNumColorBindings;
    unsigned short m_usColorStartIndex;
    unsigned short m_usNumBoolBindings;
    unsigned short m_usBoolStartIndex;
    unsigned short m_usNumFloatBindings;
    unsigned short m_usFloatStartIndex;
    unsigned short m_usNumPoint3Bindings;
    unsigned short m_usPoint3StartIndex;
    unsigned short m_usNumRotBindings;
    unsigned short m_usRotStartIndex;
    unsigned short m_usNumReferencedBindings;
    unsigned short m_usReferencedStartIndex;
    unsigned short m_usNumLODs;

    inline unsigned int GetNumTotalBindings() const { return m_usNumTotalBindings; }
    inline unsigned int GetNumColorBindings() const { return m_usNumColorBindings; }
    inline unsigned int GetNumBoolBindings() const { return m_usNumBoolBindings; }
    inline unsigned int GetNumFloatBindings() const { return m_usNumFloatBindings; }
    inline unsigned int GetNumPoint3Bindings() const { return m_usNumPoint3Bindings; }
    inline unsigned int GetNumRotBindings() const { return m_usNumRotBindings; }
    inline unsigned int GetNumReferencedBindings() const { return m_usNumReferencedBindings; }
};

class NiPoseBuffer : public NiObject {
public:
    enum {
        VALIDITEMFLAG = 0x80000000,
        CULLEDVALIDITEMFLAG = 0x40000000,
        FINALIZEDWEIGHTMASK = 0x01ffffff,
        FINALIZEDWEIGHTSCALER = (1 << 24)
    };

    struct ColorItem {
        NiColorA m_kColor;
    };
    struct BoolItem {
        float m_fBool;
    };
    struct FloatItem {
        float m_fFloat;
    };
    struct Point3Item {
        NiPoint3 m_kPoint3;
    };
    struct RotItem {
        NiQuaternion m_kRot;
    };
    struct ReferencedItem {
        NiControllerSequence* m_pkControllerSequence;
        NiEvaluator* m_pkReferencedEvaluator;
        NiEvaluatorSPData* m_apkEvalSPData[3];
    };

    static inline bool IsItemValid(unsigned int uiWeightAndFlags)
    {
        return (uiWeightAndFlags & VALIDITEMFLAG) != 0;
    }

    inline void SetColorValid(NiPoseBufferHandle kPBHandle, bool bValid)
    {
        unsigned short usIndex = kPBHandle.GetChannelIndex();
        unsigned int& uiFlagWeight = m_puiFlagWeightArray[
            m_usColorStartIndex + usIndex];
        if (IsItemValid(uiFlagWeight))
            m_usNumValidItems--;
        if (bValid)
        {
            m_usNumValidItems++;
            uiFlagWeight = (unsigned int)VALIDITEMFLAG;
        }
        else
        {
            uiFlagWeight = 0;
        }
    }

    inline void SetBoolValid(NiPoseBufferHandle kPBHandle, bool bValid)
    {
        unsigned short usIndex = kPBHandle.GetChannelIndex();
        unsigned int& uiFlagWeight = m_puiFlagWeightArray[
            m_usBoolStartIndex + usIndex];
        if (IsItemValid(uiFlagWeight))
            m_usNumValidItems--;
        if (bValid)
        {
            m_usNumValidItems++;
            uiFlagWeight = (unsigned int)VALIDITEMFLAG;
        }
        else
        {
            uiFlagWeight = 0;
        }
    }

    inline void SetFloatValid(NiPoseBufferHandle kPBHandle, bool bValid)
    {
        unsigned short usIndex = kPBHandle.GetChannelIndex();
        unsigned int& uiFlagWeight = m_puiFlagWeightArray[
            m_usFloatStartIndex + usIndex];
        if (IsItemValid(uiFlagWeight))
            m_usNumValidItems--;
        if (bValid)
        {
            m_usNumValidItems++;
            uiFlagWeight = (unsigned int)VALIDITEMFLAG;
        }
        else
        {
            uiFlagWeight = 0;
        }
    }

    inline void SetPoint3Valid(NiPoseBufferHandle kPBHandle, bool bValid)
    {
        unsigned short usIndex = kPBHandle.GetChannelIndex();
        unsigned int& uiFlagWeight = m_puiFlagWeightArray[
            m_usPoint3StartIndex + usIndex];
        if (IsItemValid(uiFlagWeight))
            m_usNumValidItems--;
        if (bValid)
        {
            m_usNumValidItems++;
            uiFlagWeight = (unsigned int)VALIDITEMFLAG;
        }
        else
        {
            uiFlagWeight = 0;
        }
    }

    inline void SetRotValid(NiPoseBufferHandle kPBHandle, bool bValid)
    {
        unsigned short usIndex = kPBHandle.GetChannelIndex();
        unsigned int& uiFlagWeight = m_puiFlagWeightArray[
            m_usRotStartIndex + usIndex];
        if (IsItemValid(uiFlagWeight))
            m_usNumValidItems--;
        if (bValid)
        {
            m_usNumValidItems++;
            uiFlagWeight = (unsigned int)VALIDITEMFLAG;
        }
        else
        {
            uiFlagWeight = 0;
        }
    }

    inline void SetReferencedItemValid(NiPoseBufferHandle kPBHandle, bool bValid)
    {
        unsigned short usIndex = kPBHandle.GetChannelIndex();
        unsigned int& uiFlagWeight = m_puiFlagWeightArray[
            m_usReferencedStartIndex + usIndex];
        if (IsItemValid(uiFlagWeight))
            m_usNumValidItems--;
        if (bValid)
        {
            m_usNumValidItems++;
            uiFlagWeight = (unsigned int)VALIDITEMFLAG;
        }
        else
        {
            uiFlagWeight = 0;
        }
    }

    void SetValid(NiPoseBufferHandle kPBHandle, bool bValid);
    float* GetDataPointer(NiPoseBufferHandle kPBHandle) const;
    void ValidateAccumDeltaItemsFromValidAccumItems();
    bool AddNewItemsFromPoseBinding(bool bCopyFloatWeightArray,
        bool bCopyDataItems);

protected:
    NiPointer<NiPoseBinding> m_spPoseBinding;
    unsigned short m_usNumTotalItems;
    unsigned short m_usNumValidItems;
    unsigned int m_uiNonAccumStartIndex;
    unsigned int* m_puiFlagWeightArray;
    float* m_pkDataBlock;
    unsigned short m_usNumColorItems;
    unsigned short m_usColorStartIndex;
    ColorItem* m_pkColorItems;
    unsigned short m_usNumBoolItems;
    unsigned short m_usBoolStartIndex;
    BoolItem* m_pkBoolItems;
    unsigned short m_usNumFloatItems;
    unsigned short m_usFloatStartIndex;
    FloatItem* m_pkFloatItems;
    unsigned short m_usNumPoint3Items;
    unsigned short m_usPoint3StartIndex;
    Point3Item* m_pkPoint3Items;
    unsigned short m_usNumRotItems;
    unsigned short m_usRotStartIndex;
    RotItem* m_pkRotItems;
    unsigned short m_usNumReferencedItems;
    unsigned short m_usReferencedStartIndex;
    ReferencedItem* m_pkReferencedItems;
};

void NiPoseBuffer::SetValid(NiPoseBufferHandle kPBHandle, bool bValid)
{
    NiPoseBufferChannelType ePBChannelType = kPBHandle.GetChannelType();
    switch (ePBChannelType)
    {
    case PBCOLORCHANNEL:
        SetColorValid(kPBHandle, bValid);
        break;
    case PBBOOLCHANNEL:
        SetBoolValid(kPBHandle, bValid);
        break;
    case PBFLOATCHANNEL:
        SetFloatValid(kPBHandle, bValid);
        break;
    case PBPOINT3CHANNEL:
        SetPoint3Valid(kPBHandle, bValid);
        break;
    case PBROTCHANNEL:
        SetRotValid(kPBHandle, bValid);
        break;
    case PBREFERENCEDCHANNEL:
        SetReferencedItemValid(kPBHandle, bValid);
        break;
    default:
        break;
    }
}

float* NiPoseBuffer::GetDataPointer(NiPoseBufferHandle kPBHandle) const
{
    float* pfDataPointer = NULL;

    unsigned short usIndex = kPBHandle.GetChannelIndex();
    NiPoseBufferChannelType ePBChannelType = kPBHandle.GetChannelType();
    switch (ePBChannelType)
    {
    case PBCOLORCHANNEL:
        if (usIndex < m_usNumColorItems && IsItemValid(
            m_puiFlagWeightArray[m_usColorStartIndex + usIndex]))
        {
            pfDataPointer = (float*)(m_pkColorItems + usIndex);
        }
        break;
    case PBBOOLCHANNEL:
        if (usIndex < m_usNumBoolItems && IsItemValid(
            m_puiFlagWeightArray[m_usBoolStartIndex + usIndex]))
        {
            pfDataPointer = (float*)(m_pkBoolItems + usIndex);
        }
        break;
    case PBFLOATCHANNEL:
        if (usIndex < m_usNumFloatItems && IsItemValid(
            m_puiFlagWeightArray[m_usFloatStartIndex + usIndex]))
        {
            pfDataPointer = (float*)(m_pkFloatItems + usIndex);
        }
        break;
    case PBPOINT3CHANNEL:
        if (usIndex < m_usNumPoint3Items && IsItemValid(
            m_puiFlagWeightArray[m_usPoint3StartIndex + usIndex]))
        {
            pfDataPointer = (float*)(m_pkPoint3Items + usIndex);
        }
        break;
    case PBROTCHANNEL:
        if (usIndex < m_usNumRotItems && IsItemValid(
            m_puiFlagWeightArray[m_usRotStartIndex + usIndex]))
        {
            pfDataPointer = (float*)(m_pkRotItems + usIndex);
        }
        break;
    case PBREFERENCEDCHANNEL:
        if (usIndex < m_usNumReferencedItems && IsItemValid(
            m_puiFlagWeightArray[m_usReferencedStartIndex + usIndex]))
        {
            pfDataPointer = (float*)(m_pkReferencedItems + usIndex);
        }
        break;
    default:
        break;
    }
    return pfDataPointer;
}

void NiPoseBuffer::ValidateAccumDeltaItemsFromValidAccumItems()
{
    if (m_usNumFloatItems > 1 &&
        IsItemValid(m_puiFlagWeightArray[m_usFloatStartIndex]))
    {
        SetFloatValid(NiPoseBufferHandle(PBFLOATCHANNEL, 1), true);
    }

    if (m_usNumPoint3Items > 1 &&
        IsItemValid(m_puiFlagWeightArray[m_usPoint3StartIndex]))
    {
        SetPoint3Valid(NiPoseBufferHandle(PBPOINT3CHANNEL, 1), true);
    }

    if (m_usNumRotItems > 1 &&
        IsItemValid(m_puiFlagWeightArray[m_usRotStartIndex]))
    {
        SetRotValid(NiPoseBufferHandle(PBROTCHANNEL, 1), true);
    }
}

bool NiPoseBuffer::AddNewItemsFromPoseBinding(bool bCopyFloatWeightArray,
    bool bCopyDataItems)
{
    NiPoseBinding* pkPoseBinding = m_spPoseBinding;
    unsigned short usNumTotalItems =
        (unsigned short)pkPoseBinding->GetNumTotalBindings();
    if (m_usNumTotalItems >= usNumTotalItems)
    {
        return false;
    }

    unsigned short usNumColorItems =
        (unsigned short)pkPoseBinding->GetNumColorBindings();
    unsigned short usNumBoolItems =
        (unsigned short)pkPoseBinding->GetNumBoolBindings();
    unsigned short usNumFloatItems =
        (unsigned short)pkPoseBinding->GetNumFloatBindings();
    unsigned short usNumPoint3Items =
        (unsigned short)pkPoseBinding->GetNumPoint3Bindings();
    unsigned short usNumRotItems =
        (unsigned short)pkPoseBinding->GetNumRotBindings();
    unsigned short usNumReferencedItems =
        (unsigned short)pkPoseBinding->GetNumReferencedBindings();

    unsigned int* puiNewFlagWeightArray = NiAlloc(
        unsigned int, usNumTotalItems);

    memset(puiNewFlagWeightArray, 0,
        usNumTotalItems * sizeof(unsigned int));

    if (bCopyFloatWeightArray)
    {
        unsigned int* puiNewFlagWeight = puiNewFlagWeightArray;
        for (unsigned int ui = 0; ui < m_usNumTotalItems; ui++)
        {
            if (ui == m_usBoolStartIndex)
            {
                puiNewFlagWeight += (usNumColorItems - m_usNumColorItems);
            }
            if (ui == m_usFloatStartIndex)
            {
                puiNewFlagWeight += (usNumBoolItems - m_usNumBoolItems);
            }
            if (ui == m_usPoint3StartIndex)
            {
                puiNewFlagWeight += (usNumFloatItems - m_usNumFloatItems);
            }
            if (ui == m_usRotStartIndex)
            {
                puiNewFlagWeight += (usNumPoint3Items - m_usNumPoint3Items);
            }
            if (ui == m_usReferencedStartIndex)
            {
                puiNewFlagWeight += (usNumRotItems - m_usNumRotItems);
            }
            *puiNewFlagWeight = m_puiFlagWeightArray[ui];
            puiNewFlagWeight++;
        }
    }
    else
    {
        m_usNumValidItems = 0;
    }

    NiFree(m_puiFlagWeightArray);
    m_puiFlagWeightArray = puiNewFlagWeightArray;

    unsigned int uiSize = usNumColorItems * sizeof(ColorItem) +
        usNumBoolItems * sizeof(BoolItem) +
        usNumFloatItems * sizeof(FloatItem) +
        usNumPoint3Items * sizeof(Point3Item) +
        usNumRotItems * sizeof(RotItem) +
        usNumReferencedItems * sizeof(ReferencedItem);
    float* pkNewDataBlock = NiAlloc(float, uiSize / 4);

    if (bCopyDataItems)
    {
        float* pkOldData = m_pkDataBlock;
        float* pkNewData = pkNewDataBlock;
        unsigned int uiItemSize = sizeof(ColorItem) / 4;
        for (unsigned int ui = 0; ui < m_usNumTotalItems; ui++)
        {
            if (ui == m_usBoolStartIndex)
            {
                pkNewData += (usNumColorItems - m_usNumColorItems) *
                    uiItemSize;
                uiItemSize = sizeof(BoolItem) / 4;
            }
            if (ui == m_usFloatStartIndex)
            {
                pkNewData += (usNumBoolItems - m_usNumBoolItems) *
                    uiItemSize;
                uiItemSize = sizeof(FloatItem) / 4;
            }
            if (ui == m_usPoint3StartIndex)
            {
                pkNewData += (usNumFloatItems - m_usNumFloatItems) *
                    uiItemSize;
                uiItemSize = sizeof(Point3Item) / 4;
            }
            if (ui == m_usRotStartIndex)
            {
                pkNewData += (usNumPoint3Items - m_usNumPoint3Items) *
                    uiItemSize;
                uiItemSize = sizeof(RotItem) / 4;
            }
            if (ui == m_usReferencedStartIndex)
            {
                pkNewData += (usNumRotItems - m_usNumRotItems) *
                    uiItemSize;
                uiItemSize = sizeof(ReferencedItem) / 4;
            }
            for (unsigned int uj = 0; uj < uiItemSize; uj++)
            {
                *pkNewData = *pkOldData;
                pkOldData++;
                pkNewData++;
            }
        }
    }

    NiFree(m_pkDataBlock);
    m_pkDataBlock = pkNewDataBlock;

    m_usNumTotalItems = usNumTotalItems;
    m_usNumColorItems = usNumColorItems;
    m_usNumBoolItems = usNumBoolItems;
    m_usNumFloatItems = usNumFloatItems;
    m_usNumPoint3Items = usNumPoint3Items;
    m_usNumRotItems = usNumRotItems;
    m_usNumReferencedItems = usNumReferencedItems;
    m_usBoolStartIndex = m_usColorStartIndex + m_usNumColorItems;
    m_usFloatStartIndex = m_usBoolStartIndex + m_usNumBoolItems;
    m_usPoint3StartIndex = m_usFloatStartIndex + m_usNumFloatItems;
    m_usRotStartIndex = m_usPoint3StartIndex + m_usNumPoint3Items;
    m_usReferencedStartIndex = m_usRotStartIndex + m_usNumRotItems;

    m_pkColorItems = (ColorItem*)(m_pkDataBlock);
    m_pkBoolItems = (BoolItem*)(&m_pkColorItems[m_usNumColorItems]);
    m_pkFloatItems = (FloatItem*)(&m_pkBoolItems[m_usNumBoolItems]);
    m_pkPoint3Items = (Point3Item*)(&m_pkFloatItems[m_usNumFloatItems]);
    m_pkRotItems = (RotItem*)(&m_pkPoint3Items[m_usNumPoint3Items]);
    m_pkReferencedItems = (ReferencedItem*)(&m_pkRotItems[m_usNumRotItems]);

    return true;
}
