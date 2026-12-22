#ifndef NULL
#define NULL 0
#endif

typedef unsigned int NiUInt32;

class NiFixedString {
public:
    const char* m_kHandle;
    inline operator const char*() const { return m_kHandle; }
};

class NiMaterial;
class NiShaderDesc;
class NiShaderLibraryDesc;

class NiShaderDescBase {
public:
    void* m_vptr;
    virtual ~NiShaderDescBase();
    virtual void _pad0();
    virtual const char* GetName() const;
};

class NiShaderDesc {
public:
    virtual ~NiShaderDesc();
    virtual void _pad1();
    virtual const char* GetName() const;
};

class NiShaderLibraryDesc {
public:
    unsigned int GetShaderCount() const;
    NiShaderDesc* GetShaderDesc(unsigned int uiIndex) const;
};

class NiShaderLibrary {
public:
    virtual ~NiShaderLibrary();
    virtual void _pad1();
    virtual void _pad2();
    virtual void _pad3();
    virtual void _pad4();
    virtual NiShaderLibraryDesc* GetShaderLibraryDesc();
};

class NiShaderFactory {
public:
    static NiShaderFactory* GetInstance();
    virtual ~NiShaderFactory();
    virtual void _pad1();
    virtual void _pad2();
    virtual void _pad3();
    virtual void _pad4();
    virtual void _pad5();
    virtual void _pad6();
    virtual void _pad7();
    virtual void _pad8();
    virtual void _pad9();
    virtual void _pad10();
    virtual void _pad11();
    virtual void _pad12();
    virtual void _pad13();
    virtual NiShaderLibrary* GetFirstLibrary();
    virtual NiShaderLibrary* GetNextLibrary();
};

class NiSingleShaderMaterial {
public:
    static NiSingleShaderMaterial* Create(const char* pcName,
        bool bPreloadShader = true);
};

class NiMaterialLibrary {
public:
    static void operator delete(void* pvMem, unsigned long stElementSize);
    virtual ~NiMaterialLibrary();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    unsigned int m_kName;
};

class NiSingleShaderMaterialLibrary : public NiMaterialLibrary {
public:
    virtual ~NiSingleShaderMaterialLibrary();
    virtual NiMaterial* GetMaterial(const NiFixedString& kName);
    virtual const char* GetMaterialName(unsigned int uiMaterial);
    virtual unsigned int GetMaterialCount() const;
    virtual NiShaderDesc* GetFirstMaterialDesc();
    virtual NiShaderDesc* GetNextMaterialDesc();

protected:
    NiShaderLibrary* m_pkLastLibrary;
    unsigned int m_uiLastDesc;
};

NiSingleShaderMaterialLibrary::~NiSingleShaderMaterialLibrary()
{
    m_pkLastLibrary = 0;
    m_uiLastDesc = 0;
}

NiMaterial* NiSingleShaderMaterialLibrary::GetMaterial(
    const NiFixedString& kName)
{
    return (NiMaterial*)NiSingleShaderMaterial::Create(kName);
}

NiShaderDesc* NiSingleShaderMaterialLibrary::GetFirstMaterialDesc()
{
    NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
    m_pkLastLibrary = pkFactory->GetFirstLibrary();
    m_uiLastDesc = 0;
    if (m_pkLastLibrary)
    {
        NiShaderLibraryDesc* pkDesc = m_pkLastLibrary->GetShaderLibraryDesc();
        while (pkDesc->GetShaderCount() == 0)
        {
            m_pkLastLibrary = pkFactory->GetNextLibrary();
            m_uiLastDesc = 0;
            pkDesc = m_pkLastLibrary->GetShaderLibraryDesc();
        }

        if (pkDesc && pkDesc->GetShaderCount() != 0)
        {
            return pkDesc->GetShaderDesc(m_uiLastDesc);
        }
    }

    return NULL;
}

NiShaderDesc* NiSingleShaderMaterialLibrary::GetNextMaterialDesc()
{
    NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
    NiShaderLibrary* pkLib = pkFactory->GetFirstLibrary();

    while (pkLib != m_pkLastLibrary)
    {
        pkLib = pkFactory->GetNextLibrary();
    }

    m_uiLastDesc++;

    if (pkLib)
    {
        NiShaderLibraryDesc* pkDesc = pkLib->GetShaderLibraryDesc();

        while (!pkDesc || pkDesc->GetShaderCount() <= m_uiLastDesc)
        {
            m_pkLastLibrary = pkFactory->GetNextLibrary();
            m_uiLastDesc = 0;
            if (!m_pkLastLibrary)
                break;
            pkDesc = m_pkLastLibrary->GetShaderLibraryDesc();
        }

        if (m_pkLastLibrary && pkDesc &&
            pkDesc->GetShaderCount() > m_uiLastDesc)
        {
            return pkDesc->GetShaderDesc(m_uiLastDesc);
        }
    }

    return NULL;
}

const char* NiSingleShaderMaterialLibrary::GetMaterialName(
    unsigned int uiMaterial)
{
    unsigned int uiCurrentIdx = 0;

    NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
    NiShaderLibrary* pkLib = pkFactory->GetFirstLibrary();

    while (pkLib)
    {
        NiShaderLibraryDesc* pkDesc = pkLib->GetShaderLibraryDesc();
        if (pkDesc && pkDesc->GetShaderCount() + uiCurrentIdx > uiMaterial)
        {
            NiShaderDesc* pkShaderDesc =
                pkDesc->GetShaderDesc(uiMaterial - uiCurrentIdx);
            return pkShaderDesc->GetName();
        }
        else if (pkDesc)
        {
            uiCurrentIdx += pkDesc->GetShaderCount();
        }
        pkLib = pkFactory->GetNextLibrary();
    }

    return NULL;
}

unsigned int NiSingleShaderMaterialLibrary::GetMaterialCount() const
{
    unsigned int uiMaterialCount = 0;
    NiShaderFactory* pkFactory = NiShaderFactory::GetInstance();
    if (pkFactory == NULL)
        return 0;

    NiShaderLibrary* pkLib = pkFactory->GetFirstLibrary();
    while (pkLib)
    {
        NiShaderLibraryDesc* pkDesc = pkLib->GetShaderLibraryDesc();
        if (pkDesc)
            uiMaterialCount += pkDesc->GetShaderCount();

        pkLib = pkFactory->GetNextLibrary();
    }

    return uiMaterialCount;
}
