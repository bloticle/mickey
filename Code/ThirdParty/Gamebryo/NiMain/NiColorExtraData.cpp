typedef unsigned long size_t;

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

class NiColor {
public:
    float r, g, b;
};

class NiColorA {
public:
    float r, g, b, a;
    inline NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f)
        : r(fR), g(fG), b(fB), a(fA) {}
    static const NiColorA BLACK;
};

class NiStream;

class NiCloningProcess {
public:
    unsigned char m_pad[0x18];
    void* m_pkCloneMap;
};

class NiObject : public NiRefObject {
public:
    void CopyMembers(NiObject* pkDest, NiCloningProcess& kCloning);
    void ProcessClone(NiCloningProcess& kCloning);
};

class NiExtraData : public NiObject {
public:
    NiExtraData();
    virtual ~NiExtraData();
    unsigned int m_kName;
    void CopyMembers(NiExtraData* pkDest, NiCloningProcess& kCloning);
};

class NiColorExtraData : public NiExtraData {
public:
    NiColorExtraData(const NiColorA kColorA);
    NiColorExtraData(const NiColor kColor);
    ~NiColorExtraData();
    void SetValue(const NiColorA kColorA);
    void SetValue(const NiColor kColor);
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiColorExtraData* pDest, NiCloningProcess& kCloning);

protected:
    inline NiColorExtraData() { m_kColorA = NiColorA::BLACK; }
    NiColorA m_kColorA;
};

NiColorExtraData::NiColorExtraData(const NiColorA kColorA)
{
    SetValue(kColorA);
}

NiColorExtraData::NiColorExtraData(const NiColor kColor)
{
    SetValue(kColor);
    m_kColorA.a = 1.0f;
}

void NiColorExtraData::SetValue(const NiColorA kColorA)
{
    m_kColorA = kColorA;
}

void NiColorExtraData::SetValue(const NiColor kColor)
{
    m_kColorA.r = kColor.r;
    m_kColorA.g = kColor.g;
    m_kColorA.b = kColor.b;
}

NiObject* NiColorExtraData::CreateClone(NiCloningProcess& kCloning)
{
    NiColorExtraData* pClone = new (NiMemHint(0)) NiColorExtraData;
    CopyMembers(pClone, kCloning);
    return pClone;
}

void NiColorExtraData::CopyMembers(NiColorExtraData* pDest,
    NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pDest, kCloning);

    pDest->m_kColorA = m_kColorA;
}
