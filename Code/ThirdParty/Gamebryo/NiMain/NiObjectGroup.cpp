// Reconstructed from EM1 DOL 0x8047B700..0x8047B7C8.
// The Gamebryo 2.6 constructor symbol and field writes support this identity.
typedef unsigned int NiUInt32;
typedef unsigned long size_t;

struct NiMemHint {
    unsigned int value;
    NiMemHint(unsigned int hint = 0) : value(hint) {}
};

class NiMemObject {
public:
    static void operator delete(void* memory, size_t size);
};

void* _NiMalloc(size_t size, NiMemHint hint);
void _NiFree(void* memory);

class NiObjectGroup : public NiMemObject {
public:
    explicit NiObjectGroup(unsigned int bytes = 0);
    ~NiObjectGroup();

private:
    unsigned int m_uiSize;
    void* m_pvBuffer;
    void* m_pvFree;
    unsigned int m_uiRefCount;
};

NiObjectGroup::NiObjectGroup(unsigned int bytes)
{
    m_uiSize = bytes;
    if (bytes)
        m_pvBuffer = (char*)_NiMalloc(sizeof(char) * bytes, NiMemHint(0));
    else
        m_pvBuffer = 0;
    m_pvFree = m_pvBuffer;
    m_uiRefCount = 0;
}

NiObjectGroup::~NiObjectGroup()
{
    _NiFree((char*)m_pvBuffer);
}
