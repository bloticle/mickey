class NiColorA {
public:
    float r, g, b, a;
    inline NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f)
        : r(fR), g(fG), b(fB), a(fA) {}
    void SaveBinary(class NiStream& kStream);
};

class NiStream {
public:
    virtual ~NiStream();
    virtual void _pad01();
    virtual void _pad02();
    virtual void _pad03();
    virtual void _pad04();
    virtual void _pad05();
    virtual void _pad06();
    virtual void _pad07();
    virtual void _pad08();
    virtual void _pad09();
    virtual void _pad10();
    virtual void _pad11();
    virtual void _pad12();
    virtual void SaveLinkID(const class NiObject* pkObject);
};

void NiStreamSaveBinary(NiStream& kStream, const unsigned int& uiValue);
void NiStreamSaveBinary(NiStream& kStream, const short& sValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned short& usValue);

class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    virtual ~NiObject();
    virtual void _pad01();
    virtual void _pad02();
    virtual void _pad03();
    virtual void _pad04();
    virtual void _pad05();
    virtual bool RegisterStreamables(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
};

class NiTexturingProperty : public NiObject {
public:
    virtual void _pad07();
    virtual void _pad08();
    virtual void _pad09();
    virtual void _pad10();
    virtual void _pad11();
    virtual void _pad12();
    virtual bool RegisterStreamables(NiStream& kStream);
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    inline operator T*() const { return m_pObject; }
    inline T* operator->() const { return m_pObject; }
};

template <class T>
class NiTPrimitiveSet {
public:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
    inline unsigned int GetSize() const { return m_uiUsed; }
    inline const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};

class NiScreenTexture : public NiObject {
public:
    class ScreenRect {
    public:
        short m_sPixTop;
        short m_sPixLeft;
        unsigned short m_usPixWidth;
        unsigned short m_usPixHeight;
        unsigned short m_usTexTop;
        unsigned short m_usTexLeft;
        NiColorA m_kColor;
    };

    virtual ~NiScreenTexture();
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);

    NiTPrimitiveSet<ScreenRect> m_kScreenRects;
    NiPointer<NiTexturingProperty> m_spTexProp;
};

bool NiScreenTexture::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    m_spTexProp->RegisterStreamables(kStream);

    return true;
}

void NiScreenTexture::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    unsigned int uiNumRects = m_kScreenRects.GetSize();
    NiStreamSaveBinary(kStream, uiNumRects);

    for (unsigned int i = 0; i < uiNumRects; i++)
    {
        const ScreenRect& kRect = m_kScreenRects.GetAt(i);
        NiStreamSaveBinary(kStream, kRect.m_sPixTop);
        NiStreamSaveBinary(kStream, kRect.m_sPixLeft);
        NiStreamSaveBinary(kStream, kRect.m_usPixWidth);
        NiStreamSaveBinary(kStream, kRect.m_usPixHeight);
        NiStreamSaveBinary(kStream, kRect.m_usTexTop);
        NiStreamSaveBinary(kStream, kRect.m_usTexLeft);
        NiColorA kColor = kRect.m_kColor;
        kColor.SaveBinary(kStream);
    }

    kStream.SaveLinkID(m_spTexProp);
}
