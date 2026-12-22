#ifndef NULL
#define NULL 0
#endif

typedef unsigned long size_t;

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* _NiMalloc(size_t stSize, const NiMemHint& kHint);
void _NiFree(void* pvMem);

class NiMemObject {
public:
    static void* operator new(size_t stSize, const NiMemHint& kHint);
    static void operator delete(void* pvMem, size_t stElementSize);
};

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
};

class NiObjectGroup;
class NiStream;

class NiObject : public NiRefObject {
public:
    virtual ~NiObject();
    virtual const void* GetRTTI() const;
    virtual void* CreateClone();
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
    virtual void SetGroup(NiObjectGroup* pkGroup);
};

class NiPoint3 : public NiMemObject {
public:
    float x, y, z;
    inline NiPoint3() {}
    inline NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float operator*(const NiPoint3& pt) const;
};

class NiBound {
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
    inline const NiPoint3& GetCenter() const { return m_kCenter; }
};

class NiAVObject : public NiObject {
public:
    unsigned char m_pad[0x18];
    NiBound m_kWorldBound;
    inline const NiBound& GetWorldBound() const { return m_kWorldBound; }
};

class NiRenderer;

class NiRenderObject : public NiAVObject {
public:
    virtual void _pad16();
    virtual void _pad17();
    virtual void _pad18();
    virtual void _pad19();
    virtual void _pad20();
    virtual void _pad21();
    virtual void _pad22();
    virtual void _pad23();
    virtual void _pad24();
    virtual void _pad25();
    virtual void _pad26();
    virtual void _pad27();
    virtual void _pad28();
    virtual void _pad29();
    virtual void _pad30();
    virtual void _pad31();
    virtual void RenderImmediate(NiRenderer* pkRenderer);
};

class NiMatrix3 {
public:
    float m_pEntry[3][3];
    inline void GetCol(unsigned int uiCol, NiPoint3& col) const
    {
        col.x = m_pEntry[0][uiCol];
        col.y = m_pEntry[1][uiCol];
        col.z = m_pEntry[2][uiCol];
    }
};

class NiCamera {
public:
    unsigned char m_pad[0x6C];
    NiMatrix3 m_kWorldRotate;
    inline NiPoint3 GetWorldDirection() const
    {
        NiPoint3 kDVector;
        m_kWorldRotate.GetCol(0, kDVector);
        return kDVector;
    }
};

class NiVisibleArray {
public:
    NiRenderObject** m_ppkArray;
    unsigned int m_uiCurrentSize;
    unsigned int m_uiAllocatedSize;
    unsigned int m_uiGrowBy;
    inline unsigned int GetCount() const { return m_uiCurrentSize; }
    inline NiRenderObject& GetAt(unsigned int uiIndex) const { return *m_ppkArray[uiIndex]; }
};

class NiRenderer {
public:
    static NiRenderer* ms_pkRenderer;
    static inline NiRenderer* GetRenderer() { return ms_pkRenderer; }
};

template <class T>
class NiTListItem : public NiMemObject {
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

typedef void* NiTListIterator;

template <class T>
class NiTListBase : public NiMemObject {
public:
    virtual ~NiTListBase() {}
    inline NiTListBase()
    {
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
    inline unsigned int GetSize() const { return m_uiCount; }
    inline NiTListIterator GetHeadPos() const { return m_pkHead; }
    inline void RemoveAll()
    {
        NiTListItem<T>* pkCurr = m_pkHead;
        while (pkCurr)
        {
            NiTListItem<T>* pkDel = pkCurr;
            pkCurr = pkCurr->m_pkNext;
            DeleteItem(pkDel);
        }
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
    inline void AddNodeTail(NiTListItem<T>* pkNode)
    {
        pkNode->m_pkNext = 0;
        pkNode->m_pkPrev = m_pkTail;
        if (m_pkTail)
            m_pkTail->m_pkNext = pkNode;
        else
            m_pkHead = pkNode;
        m_pkTail = pkNode;
        m_uiCount++;
    }
    virtual NiTListItem<T>* NewItem();
    virtual void DeleteItem(NiTListItem<T>* pkItem);

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

template <class T>
class NiTPointerListBase : public NiTListBase<T> {
public:
    virtual ~NiTPointerListBase()
    {
        this->RemoveAll();
    }
    inline const T& GetNext(NiTListIterator& kPos) const
    {
        const T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    inline void AddTail(const T& element)
    {
        NiTListItem<T>* pkNode = this->NewItem();
        pkNode->m_element = element;
        this->AddNodeTail(pkNode);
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
        this->m_uiCount--;
        return element;
    }
};

template <class T>
class NiTPointerList : public NiTPointerListBase<T> {
public:
    virtual ~NiTPointerList() {}
    virtual NiTListItem<T>* NewItem();
    virtual void DeleteItem(NiTListItem<T>* pkItem);
};

extern "C" void NiTPointerList_DeleteItem(void* pkThis, void* pkItem);

template <class T>
void NiTPointerList<T>::DeleteItem(NiTListItem<T>* pkItem)
{
    NiTPointerList_DeleteItem(this, pkItem);
}

class NiAccumulator : public NiObject {
public:
    NiAccumulator();
    virtual ~NiAccumulator() {}
    const NiCamera* m_pkCamera;
    virtual void StartAccumulating();
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray(NiVisibleArray& kArray);
    virtual bool CheckWithinFrustum();
};

class NiBackToFrontAccumulator : public NiAccumulator {
public:
    NiBackToFrontAccumulator();
    virtual ~NiBackToFrontAccumulator();
    virtual const void* GetRTTI() const;
    virtual void* CreateClone();
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual void FinishAccumulating();
    virtual void RegisterObjectArray(NiVisibleArray& kArray);

protected:
    virtual void Sort();
    void SortObjectsByDepth(int l, int r);
    float ChoosePivot(int l, int r) const;

    NiTPointerList<NiRenderObject*> m_kItems;
    int m_iNumItems;
    int m_iMaxItems;
    NiRenderObject** m_ppkItems;
    float* m_pfDepths;
    int m_iCurrItem;
};

NiBackToFrontAccumulator::NiBackToFrontAccumulator() :
    m_iNumItems(0),
    m_iMaxItems(0),
    m_ppkItems(NULL),
    m_pfDepths(NULL)
{
}

NiBackToFrontAccumulator::~NiBackToFrontAccumulator()
{
    _NiFree(m_ppkItems);
    _NiFree(m_pfDepths);

    while (m_kItems.GetSize())
        m_kItems.RemoveHead();
}

template void NiTPointerList<NiRenderObject*>::DeleteItem(NiTListItem<NiRenderObject*>*);

void NiBackToFrontAccumulator::RegisterObjectArray(NiVisibleArray& kArray)
{
    const unsigned int uiQuantity = kArray.GetCount();
    for (unsigned int i = 0; i < uiQuantity; i++)
    {
        NiRenderObject* pkObject = &kArray.GetAt(i);
        m_kItems.AddTail(pkObject);
    }
}

void NiBackToFrontAccumulator::FinishAccumulating()
{
    NiRenderer* pkRenderer = NiRenderer::GetRenderer();
    if (!pkRenderer)
        return;

    Sort();
    m_iCurrItem = m_iNumItems;

    NiAVObject* pkItem = m_iCurrItem ? m_ppkItems[--m_iCurrItem] : 0;

    while (pkItem)
    {
        reinterpret_cast<NiRenderObject*>(pkItem)->RenderImmediate(pkRenderer);
        pkItem = m_iCurrItem ? m_ppkItems[--m_iCurrItem] : 0;
    }

    while (m_kItems.GetSize())
        m_kItems.RemoveHead();

    NiAccumulator::FinishAccumulating();
}

void NiBackToFrontAccumulator::Sort()
{
    m_iNumItems = m_kItems.GetSize();
    if (!m_iNumItems)
        return;

    if (m_iNumItems > m_iMaxItems)
    {
        _NiFree(m_ppkItems);

        m_iMaxItems = m_iNumItems;

        m_ppkItems = (NiRenderObject**)_NiMalloc(m_iMaxItems * sizeof(NiRenderObject*), NiMemHint(0));

        _NiFree(m_pfDepths);
        m_pfDepths = (float*)_NiMalloc(m_iMaxItems * sizeof(float), NiMemHint(0));
    }

    NiTListIterator kPos = m_kItems.GetHeadPos();

    NiPoint3 kViewDir = m_pkCamera->GetWorldDirection();

    for (int i = 0; i < m_iNumItems; i++)
    {
        m_ppkItems[i] = m_kItems.GetNext(kPos);
        m_pfDepths[i] = m_ppkItems[i]->GetWorldBound().GetCenter() * kViewDir;
    }

    SortObjectsByDepth(0, m_iNumItems - 1);
}

void NiBackToFrontAccumulator::SortObjectsByDepth(int l, int r)
{
    if (r > l)
    {
        int i, j;

        i = l - 1;
        j = r + 1;
        float fPivot = ChoosePivot(l, r);

        for (;;)
        {
            do
            {
                j--;
            } while (fPivot < m_pfDepths[j]);

            do
            {
                i++;
            } while (m_pfDepths[i] < fPivot);

            if (i < j)
            {
                NiRenderObject* pkObjTemp = m_ppkItems[i];
                m_ppkItems[i] = m_ppkItems[j];
                m_ppkItems[j] = pkObjTemp;
                float fTemp = m_pfDepths[i];
                m_pfDepths[i] = m_pfDepths[j];
                m_pfDepths[j] = fTemp;
            }
            else
            {
                break;
            }
        }

        if (j == r)
        {
            SortObjectsByDepth(l, j - 1);
        }
        else
        {
            SortObjectsByDepth(l, j);
            SortObjectsByDepth(j + 1, r);
        }
    }
}

float NiBackToFrontAccumulator::ChoosePivot(int l, int r) const
{
    int m = (l + r) >> 1;

    if (m_pfDepths[l] < m_pfDepths[m])
    {
        if (m_pfDepths[m] < m_pfDepths[r])
        {
            return m_pfDepths[m];
        }
        else
        {
            if (m_pfDepths[l] < m_pfDepths[r])
                return m_pfDepths[r];
            else
                return m_pfDepths[l];
        }
    }
    else
    {
        if (m_pfDepths[l] < m_pfDepths[r])
        {
            return m_pfDepths[l];
        }
        else
        {
            if (m_pfDepths[m] < m_pfDepths[r])
                return m_pfDepths[r];
            else
                return m_pfDepths[m];
        }
    }
}
