#ifndef NULL
#define NULL 0
#endif

typedef unsigned int NiUInt32;
typedef int NiInt32;
typedef short NiInt16;
typedef signed char NiInt8;
typedef unsigned short NiUInt16;
typedef unsigned char NiUInt8;
typedef unsigned long size_t;

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

extern "C" void* memset(void*, int, size_t);
void* _NiMalloc(size_t stSize, const NiMemHint& kHint);
void _NiFree(void* pvMem);

class NiMemObject {
public:
    static void* operator new(size_t stSize, const NiMemHint& kHint);
    static void operator delete(void* pvMem, size_t stElementSize);
};

class NiDataStreamElement {
public:
    enum Type {
        T_UNKNOWN = 0,
        T_INT8,
        T_UINT8,
        T_INT16,
        T_UINT16,
        T_INT32,
        T_UINT32,
        T_FLOAT16,
        T_FLOAT32
    };
};

template <class TKEY, class TVAL>
class NiTMapItem : public NiMemObject {
public:
    NiTMapItem* m_pkNext;
    TKEY m_key;
    TVAL m_val;
};

template <class TKEY, class TVAL>
class NiTMapBase : public NiMemObject {
public:
    typedef NiTMapItem<TKEY, TVAL> Item;
    inline NiTMapBase(unsigned int uiHashSize = 37)
    {
        m_uiHashSize = uiHashSize;
        m_uiCount = 0;
        m_ppkHashTable = (Item**)_NiMalloc(uiHashSize * sizeof(Item*), NiMemHint(0));
        memset(m_ppkHashTable, 0, uiHashSize * sizeof(Item*));
    }
    virtual ~NiTMapBase()
    {
        RemoveAll();
        _NiFree(m_ppkHashTable);
    }
    unsigned int KeyToHashIndex(TKEY key) const { return ((unsigned int)key) % m_uiHashSize; }
    bool IsKeysEqual(TKEY key1, TKEY key2) const { return key1 == key2; }
    virtual void SetValue(Item* pkItem, TKEY key, TVAL val)
    {
        pkItem->m_key = key;
        pkItem->m_val = val;
    }
    virtual void ClearValue(Item*) {}
    virtual Item* NewItem() = 0;
    virtual void DeleteItem(Item* pkItem) = 0;

    void RemoveAll()
    {
        for (unsigned int ui = 0; ui < m_uiHashSize; ui++)
        {
            while (m_ppkHashTable[ui])
            {
                Item* pkSave = m_ppkHashTable[ui];
                m_ppkHashTable[ui] = m_ppkHashTable[ui]->m_pkNext;
                ClearValue(pkSave);
                DeleteItem(pkSave);
            }
        }
        m_uiCount = 0;
    }

    inline void SetAt(TKEY key, TVAL val)
    {
        unsigned int uiIndex = KeyToHashIndex(key);
        Item* pkItem = m_ppkHashTable[uiIndex];
        while (pkItem)
        {
            if (IsKeysEqual(pkItem->m_key, key))
            {
                pkItem->m_val = val;
                return;
            }
            pkItem = pkItem->m_pkNext;
        }
        pkItem = NewItem();
        SetValue(pkItem, key, val);
        pkItem->m_pkNext = m_ppkHashTable[uiIndex];
        m_ppkHashTable[uiIndex] = pkItem;
        m_uiCount++;
    }

    unsigned int m_uiHashSize;
    Item** m_ppkHashTable;
    unsigned int m_uiCount;
};

template <class TKEY, class TVAL>
class NiTMap : public NiTMapBase<TKEY, TVAL> {
public:
    NiTMap(unsigned int uiHashSize = 37) : NiTMapBase<TKEY, TVAL>(uiHashSize) {}
    virtual ~NiTMap() { this->RemoveAll(); }
    virtual typename NiTMapBase<TKEY, TVAL>::Item* NewItem()
    {
        return new (NiMemHint(0)) NiTMapItem<TKEY, TVAL>;
    }
    virtual void DeleteItem(typename NiTMapBase<TKEY, TVAL>::Item* pkItem)
    {
        delete pkItem;
    }
};

template <typename T>
inline bool DataTypeEquals(void* pvOne, void* pvTwo, NiUInt8 uiCount)
{
    T* pFirstValues = (T*)pvOne;
    T* pSecondValues = (T*)pvTwo;

    for (NiUInt8 ui = 0; ui < uiCount; ui++, pFirstValues++, pSecondValues++)
    {
        if (*pFirstValues != *pSecondValues)
            return false;
    }

    return true;
}

class NiMeshVertexOperators : public NiMemObject {
public:
    typedef bool (*EQUALS_FUNCTION)(void* pvValue1, void* pvValue2, NiUInt8 uiCount);

    template <typename T>
    inline void RegisterEqualsOp(NiDataStreamElement::Type uiDataType)
    {
        EQUALS_FUNCTION pEqualsFunc = &DataTypeEquals<T>;
        m_kEqualsOpMap.SetAt(uiDataType, pEqualsFunc);
    }

    NiMeshVertexOperators();
    ~NiMeshVertexOperators();

protected:
    typedef NiTMap<NiUInt32, EQUALS_FUNCTION> EqualsOperatorMap;
    EqualsOperatorMap m_kEqualsOpMap;
    static NiMeshVertexOperators* ms_pkInstance;
};

NiMeshVertexOperators* NiMeshVertexOperators::ms_pkInstance(NULL);

NiMeshVertexOperators::NiMeshVertexOperators()
{
    RegisterEqualsOp<float>(NiDataStreamElement::T_FLOAT32);
    RegisterEqualsOp<NiInt32>(NiDataStreamElement::T_INT32);
    RegisterEqualsOp<NiInt16>(NiDataStreamElement::T_INT16);
    RegisterEqualsOp<NiInt16>((NiDataStreamElement::Type)9);
    RegisterEqualsOp<NiInt8>(NiDataStreamElement::T_INT8);
    RegisterEqualsOp<NiUInt32>(NiDataStreamElement::T_UINT32);
    RegisterEqualsOp<NiUInt16>(NiDataStreamElement::T_UINT16);
    RegisterEqualsOp<NiUInt8>(NiDataStreamElement::T_UINT8);
}

NiMeshVertexOperators::~NiMeshVertexOperators()
{
}
