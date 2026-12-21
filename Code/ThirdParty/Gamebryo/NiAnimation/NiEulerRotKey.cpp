typedef unsigned long size_t;
extern "C" {
double sin(double);
double cos(double);
}

#ifndef NULL
#define NULL 0
#endif

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

class NiMemObject {
public:
    static void* operator new(size_t stSize, NiMemHint kHint);
    static void* operator new[](size_t stSize, NiMemHint kHint);
    static void operator delete(void*, NiMemHint) {}
    static void operator delete[](void*, NiMemHint) {}
    static void operator delete(void* pvMem, size_t stElementSize);
    static void operator delete[](void* pvMem, size_t stElementSize);
};

#define NiNew new(NiMemHint(0))
#define NiDelete delete

void NiSinCos(float fRadians, float& fSin, float& fCos);

class NiStream;
void NiStreamLoadBinary(NiStream& kStream, unsigned int& uiValue);
void NiStreamSaveBinary(NiStream& kStream, const unsigned int& uiValue);

template <class T>
inline void NiStreamLoadEnum(NiStream& kStream, T& eValue)
{
    NiStreamLoadBinary(kStream, (unsigned int&)eValue);
}

template <class T>
inline void NiStreamSaveEnum(NiStream& kStream, const T& eValue)
{
    NiStreamSaveBinary(kStream, (const unsigned int&)eValue);
}

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;

    inline NiQuaternion() {}
    inline void FromAngleAxesXYZ(float fAngleX, float fAngleY, float fAngleZ)
    {
        float fsin0, fcos0, fsin1, fcos1, fsin2, fcos2;
        NiSinCos(fAngleX * 0.5f, fsin0, fcos0);
        NiSinCos(fAngleY * 0.5f, fsin1, fcos1);
        NiSinCos(fAngleZ * 0.5f, fsin2, fcos2);

        m_fW = fcos2 * fcos1 * fcos0 + fsin2 * fsin1 * fsin0;
        m_fX = fcos2 * fcos1 * fsin0 - fsin2 * fsin1 * fcos0;
        m_fY = fcos2 * fsin1 * fcos0 + fsin2 * fcos1 * fsin0;
        m_fZ = -fcos2 * fsin1 * fsin0 + fsin2 * fcos1 * fcos0;
    }
};

class NiAnimationKey : public NiMemObject {
public:
    enum KeyContent {
        FLOATKEY,
        POSKEY,
        ROTKEY,
        COLORKEY,
        TEXTKEY,
        BOOLKEY,
        NUMKEYCONTENTS
    };

    enum KeyType {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };

    typedef float (*CurvatureFunction)(NiAnimationKey*, unsigned int);
    typedef void (*InterpFunction)(float, const NiAnimationKey*,
        const NiAnimationKey*, void*);
    typedef void (*FillDerivedValsFunction)(NiAnimationKey*, unsigned int,
        unsigned char);
    typedef void (*CubicCoefsFunction)(const NiAnimationKey*, unsigned int,
        unsigned int, void*, void*, void*, void*);
    typedef bool (*IsPosedFunction)(const NiAnimationKey*, unsigned int);
    typedef NiAnimationKey* (*CreateFunction)(NiStream&, unsigned int);
    typedef void (*SaveFunction)(NiStream&, NiAnimationKey*, unsigned int);
    typedef bool (*EqualFunction)(const NiAnimationKey&, const NiAnimationKey&);
    typedef void (*CopyFunction)(NiAnimationKey*, const NiAnimationKey*);
    typedef NiAnimationKey* (*ArrayFunction)(unsigned int);
    typedef void (*DeleteFunction)(NiAnimationKey*);
    typedef bool (*InsertFunction)(float, NiAnimationKey*&, unsigned int&);

    inline NiAnimationKey() {}
    inline ~NiAnimationKey() {}

    inline NiAnimationKey* GetKeyAt(unsigned int uiIndex,
        unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    static inline unsigned char GetKeySize(KeyContent eContent, KeyType eType)
    {
        return ms_keysizes[eContent * NUMKEYTYPES + eType];
    }

    static inline void SetCurvatureFunction(KeyContent eContent, KeyType eType,
        CurvatureFunction f)
    {
        ms_curves[eContent * NUMKEYTYPES + eType] = f;
    }
    static inline void SetInterpFunction(KeyContent eContent, KeyType eType,
        InterpFunction f)
    {
        ms_interps[eContent * NUMKEYTYPES + eType] = f;
    }
    static inline void SetInterpD1Function(KeyContent eContent, KeyType eType,
        InterpFunction f)
    {
        ms_interpd1s[eContent * NUMKEYTYPES + eType] = f;
    }
    static inline void SetInterpD2Function(KeyContent eContent, KeyType eType,
        InterpFunction f)
    {
        ms_interpd2s[eContent * NUMKEYTYPES + eType] = f;
    }
    static inline void SetEqualFunction(KeyContent eContent, KeyType eType,
        EqualFunction f)
    {
        ms_equals[eContent * NUMKEYTYPES + eType] = f;
    }
    static inline void SetFillDerivedValsFunction(KeyContent eContent, KeyType eType,
        FillDerivedValsFunction f)
    {
        ms_fillderived[eContent * NUMKEYTYPES + eType] = f;
    }
    static inline void SetInsertFunction(KeyContent eContent, KeyType eType,
        InsertFunction f)
    {
        ms_inserts[eContent * NUMKEYTYPES + eType] = f;
    }
    static inline void SetCubicCoefsFunction(KeyContent eContent, KeyType eType,
        CubicCoefsFunction f)
    {
        ms_cubiccoefs[eContent * NUMKEYTYPES + eType] = f;
    }
    static inline void SetIsPosedFunction(KeyContent eContent, KeyType eType,
        IsPosedFunction f)
    {
        ms_isposed[eContent * NUMKEYTYPES + eType] = f;
    }

    static inline CreateFunction GetCreateFunction(KeyContent eContent, KeyType eType)
    {
        return ms_loaders[eContent * NUMKEYTYPES + eType];
    }
    static inline SaveFunction GetSaveFunction(KeyContent eContent, KeyType eType)
    {
        return ms_saves[eContent * NUMKEYTYPES + eType];
    }
    static inline EqualFunction GetEqualFunction(KeyContent eContent, KeyType eType)
    {
        return ms_equals[eContent * NUMKEYTYPES + eType];
    }
    static inline CopyFunction GetCopyFunction(KeyContent eContent, KeyType eType)
    {
        return ms_copies[eContent * NUMKEYTYPES + eType];
    }
    static inline ArrayFunction GetArrayFunction(KeyContent eContent, KeyType eType)
    {
        return ms_arrays[eContent * NUMKEYTYPES + eType];
    }
    static inline DeleteFunction GetDeleteFunction(KeyContent eContent, KeyType eType)
    {
        return ms_deletes[eContent * NUMKEYTYPES + eType];
    }
    static inline FillDerivedValsFunction GetFillDerivedFunction(KeyContent eContent, KeyType eType)
    {
        return ms_fillderived[eContent * NUMKEYTYPES + eType];
    }
    static inline IsPosedFunction GetIsPosedFunction(KeyContent eContent, KeyType eType)
    {
        return ms_isposed[eContent * NUMKEYTYPES + eType];
    }
    static inline InsertFunction GetInsertFunction(KeyContent eContent, KeyType eType)
    {
        return ms_inserts[eContent * NUMKEYTYPES + eType];
    }

    static CreateFunction ms_loaders[NUMKEYCONTENTS * NUMKEYTYPES];
    static CurvatureFunction ms_curves[NUMKEYCONTENTS * NUMKEYTYPES];
    static InterpFunction ms_interps[NUMKEYCONTENTS * NUMKEYTYPES];
    static InterpFunction ms_interpd1s[NUMKEYCONTENTS * NUMKEYTYPES];
    static InterpFunction ms_interpd2s[NUMKEYCONTENTS * NUMKEYTYPES];
    static SaveFunction ms_saves[NUMKEYCONTENTS * NUMKEYTYPES];
    static EqualFunction ms_equals[NUMKEYCONTENTS * NUMKEYTYPES];
    static CopyFunction ms_copies[NUMKEYCONTENTS * NUMKEYTYPES];
    static ArrayFunction ms_arrays[NUMKEYCONTENTS * NUMKEYTYPES];
    static DeleteFunction ms_deletes[NUMKEYCONTENTS * NUMKEYTYPES];
    static FillDerivedValsFunction ms_fillderived[NUMKEYCONTENTS * NUMKEYTYPES];
    static CubicCoefsFunction ms_cubiccoefs[NUMKEYCONTENTS * NUMKEYTYPES];
    static IsPosedFunction ms_isposed[NUMKEYCONTENTS * NUMKEYTYPES];
    static InsertFunction ms_inserts[NUMKEYCONTENTS * NUMKEYTYPES];
    static unsigned char ms_keysizes[NUMKEYCONTENTS * NUMKEYTYPES];

protected:
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
    inline NiFloatKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiFloatKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }
    static inline unsigned char GetKeySize(KeyType eType)
    {
        return NiAnimationKey::GetKeySize(FLOATKEY, eType);
    }
    static inline CreateFunction GetCreateFunction(KeyType eType)
    {
        return NiAnimationKey::GetCreateFunction(FLOATKEY, eType);
    }
    static inline EqualFunction GetEqualFunction(KeyType eType)
    {
        return NiAnimationKey::GetEqualFunction(FLOATKEY, eType);
    }
    static inline SaveFunction GetSaveFunction(KeyType eType)
    {
        return NiAnimationKey::GetSaveFunction(FLOATKEY, eType);
    }
    static inline CopyFunction GetCopyFunction(KeyType eType)
    {
        return NiAnimationKey::GetCopyFunction(FLOATKEY, eType);
    }
    static inline ArrayFunction GetArrayFunction(KeyType eType)
    {
        return NiAnimationKey::GetArrayFunction(FLOATKEY, eType);
    }
    static inline DeleteFunction GetDeleteFunction(KeyType eType)
    {
        return NiAnimationKey::GetDeleteFunction(FLOATKEY, eType);
    }
    static inline FillDerivedValsFunction GetFillDerivedFunction(KeyType eType)
    {
        return NiAnimationKey::GetFillDerivedFunction(FLOATKEY, eType);
    }
    static inline IsPosedFunction GetIsPosedFunction(KeyType eType)
    {
        return NiAnimationKey::GetIsPosedFunction(FLOATKEY, eType);
    }

    static float GenInterp(float fTime, NiFloatKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
        unsigned char ucSize);

protected:
    float m_fValue;
};

class NiRotKey : public NiAnimationKey {
public:
    inline NiRotKey()
    {
        m_quat.m_fW = 0.0f;
        m_quat.m_fX = 0.0f;
        m_quat.m_fY = 0.0f;
        m_quat.m_fZ = 0.0f;
    }

protected:
    NiQuaternion m_quat;
};

class NiEulerRotKey : public NiRotKey {
public:
    NiEulerRotKey();
    ~NiEulerRotKey();

    inline void SetKeys(unsigned char ucIndex, NiFloatKey* pkKeys)
    {
        m_apkKeys[ucIndex] = pkKeys;
        m_uiLastIdx[ucIndex] = 0;
    }
    inline void SetNumKeys(unsigned char ucIndex, unsigned int uiKeys)
    {
        m_uiNumKeys[ucIndex] = uiKeys;
        m_uiLastIdx[ucIndex] = 0;
    }
    inline NiFloatKey* GetKeys(unsigned char ucIndex) const
    {
        return m_apkKeys[ucIndex];
    }
    inline unsigned int GetNumKeys(unsigned char ucIndex) const
    {
        return m_uiNumKeys[ucIndex];
    }
    inline NiFloatKey::KeyType GetType(unsigned char ucIndex) const
    {
        return m_eType[ucIndex];
    }

    static void RegisterSupportedFunctions(KeyContent eContent, KeyType eType);
    void CleanUp();
    static void Interpolate(float fTime, const NiAnimationKey* pkKey0,
        const NiAnimationKey* pkKey1, void* pkResult);
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
    static void Copy(NiAnimationKey* pkNewKey, const NiAnimationKey* pkOrigKey);
    static NiAnimationKey* CreateArray(unsigned int uiNumKeys);
    static void DeleteArray(NiAnimationKey* pkKeyArray);
    static void FillDerivedVals(NiAnimationKey* pkKeys,
        unsigned int, unsigned char ucSize);
    static bool Insert(float fTime, NiAnimationKey*& pkKeys,
        unsigned int& uiNumKeys);
    static bool IsPosed(const NiAnimationKey* pkKeys, unsigned int);
    static NiAnimationKey* CreateFromStream(NiStream& stream,
        unsigned int uiNumKeys);
    void LoadBinary(NiStream& stream);
    static void SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
        unsigned int uiNumKeys);
    static void SaveBinary(NiStream& stream, NiAnimationKey* pkKey);

protected:
    unsigned int m_uiNumKeys[3];
    NiFloatKey::KeyType m_eType[3];
    unsigned char m_ucSizes[3];
    NiFloatKey* m_apkKeys[3];
    unsigned int m_uiLastIdx[3];
};

void NiEulerRotKey::RegisterSupportedFunctions(KeyContent eContent,
    KeyType eType)
{
    SetCurvatureFunction(eContent, eType, NULL);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, NULL);
    SetInterpD2Function(eContent, eType, NULL);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, FillDerivedVals);
    SetInsertFunction(eContent, eType, Insert);
    SetCubicCoefsFunction(eContent, eType, NULL);
    SetIsPosedFunction(eContent, eType, IsPosed);
}

void NiEulerRotKey::CleanUp()
{
    for (int i = 0; i < 3; i++)
    {
        if (m_apkKeys[i])
        {
            NiFloatKey::DeleteFunction pfnDeleteFunc =
                NiFloatKey::GetDeleteFunction(m_eType[i]);
            pfnDeleteFunc(m_apkKeys[i]);
        }

        m_apkKeys[i] = 0;
        m_uiNumKeys[i] = 0;
        m_eType[i] = NiAnimationKey::NOINTERP;
    }
}

void NiEulerRotKey::Interpolate(float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pkResult)
{
    (void)pkKey1;

    NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKey0;
    float angles[3];
    unsigned int i;
    for (i = 0; i < 3; i++)
    {
        if (pkEuler->m_uiNumKeys[i] == 0)
        {
            angles[i] = 0.0f;
        }
        else
        {
            angles[i] = NiFloatKey::GenInterp(fTime, pkEuler->m_apkKeys[i],
                pkEuler->m_eType[i], pkEuler->m_uiNumKeys[i],
                pkEuler->m_uiLastIdx[i], pkEuler->m_ucSizes[i]);
        }
    }

    ((NiQuaternion*)pkResult)->FromAngleAxesXYZ(angles[0], angles[1],
        angles[2]);
}

void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = (float)sin((double)fRadians);
    fCos = (float)cos((double)fRadians);
}

bool NiEulerRotKey::Equal(const NiAnimationKey& key0,
    const NiAnimationKey& key1)
{
    const NiEulerRotKey& euler0 = (const NiEulerRotKey&)key0;
    const NiEulerRotKey& euler1 = (const NiEulerRotKey&)key1;

    for (unsigned int uiI = 0; uiI < 3; uiI++)
    {
        if (euler0.m_uiNumKeys[uiI] != euler1.m_uiNumKeys[uiI] ||
            euler0.m_eType[uiI] != euler1.m_eType[uiI] ||
            euler0.m_ucSizes[uiI] != euler1.m_ucSizes[uiI])
        {
            return false;
        }

        if (euler0.m_uiNumKeys[uiI] > 0)
        {
            NiFloatKey::EqualFunction equal =
                NiFloatKey::GetEqualFunction(euler0.m_eType[uiI]);

            for (unsigned int uiJ = 0; uiJ < euler0.m_uiNumKeys[uiI]; uiJ++)
            {
                if (!equal(*euler0.m_apkKeys[uiI]->GetKeyAt(uiJ,
                    euler0.m_ucSizes[uiI]),
                    *euler1.m_apkKeys[uiI]->GetKeyAt(uiJ,
                    euler1.m_ucSizes[uiI])))
                {
                    return false;
                }
            }
        }
    }

    return true;
}

void NiEulerRotKey::Copy(NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiEulerRotKey* pkNewEuler = (NiEulerRotKey*)pkNewKey;
    NiEulerRotKey* pkOrigEuler = (NiEulerRotKey*)pkOrigKey;

    for (int uiI = 0; uiI < 3; uiI++)
    {
        pkNewEuler->m_uiNumKeys[uiI] = pkOrigEuler->m_uiNumKeys[uiI];
        pkNewEuler->m_eType[uiI] = pkOrigEuler->m_eType[uiI];
        pkNewEuler->m_ucSizes[uiI] = pkOrigEuler->m_ucSizes[uiI];

        unsigned int uiNumKeys = pkOrigEuler->m_uiNumKeys[uiI];
        if (uiNumKeys)
        {
            NiFloatKey::ArrayFunction array =
                NiFloatKey::GetArrayFunction(pkOrigEuler->m_eType[uiI]);
            pkNewEuler->m_apkKeys[uiI] = (NiFloatKey*)array(uiNumKeys);

            NiFloatKey::CopyFunction copy =
                NiFloatKey::GetCopyFunction(pkOrigEuler->m_eType[uiI]);

            for (unsigned int uiJ = 0; uiJ < uiNumKeys; uiJ++)
            {
                copy(pkNewEuler->m_apkKeys[uiI]->GetKeyAt(uiJ,
                    pkNewEuler->m_ucSizes[uiI]),
                    pkOrigEuler->m_apkKeys[uiI]->GetKeyAt(uiJ,
                    pkOrigEuler->m_ucSizes[uiI]));
            }
        }
    }
}

NiAnimationKey* NiEulerRotKey::CreateArray(unsigned int uiNumKeys)
{
    return NiNew NiEulerRotKey[uiNumKeys];
}

void NiEulerRotKey::DeleteArray(NiAnimationKey* pkKeyArray)
{
    NiEulerRotKey* pkEulerRotKeyArray = (NiEulerRotKey*)pkKeyArray;
    NiDelete[] pkEulerRotKeyArray;
}

void NiEulerRotKey::FillDerivedVals(NiAnimationKey* pkKeys,
    unsigned int, unsigned char ucSize)
{
    NiEulerRotKey* pkEulerKey = (NiEulerRotKey*)pkKeys->GetKeyAt(0, ucSize);

    for (unsigned int uiI = 0; uiI < 3; uiI++)
    {
        if (pkEulerKey->m_apkKeys[uiI])
        {
            NiFloatKey::FillDerivedValsFunction derived =
                NiFloatKey::GetFillDerivedFunction(pkEulerKey->m_eType[uiI]);
            derived(pkEulerKey->m_apkKeys[uiI], pkEulerKey->m_uiNumKeys[uiI],
                pkEulerKey->m_ucSizes[uiI]);
        }
    }
}

bool NiEulerRotKey::Insert(float fTime, NiAnimationKey*& pkKeys,
    unsigned int& uiNumKeys)
{
    if (uiNumKeys == 0)
    {
        pkKeys = NiNew NiEulerRotKey[1];
        uiNumKeys = 1;
    }

    NiEulerRotKey* pkEulerKey = (NiEulerRotKey*)pkKeys->GetKeyAt(0,
        sizeof(NiEulerRotKey));

    bool bInsertedKey = false;

    for (unsigned int i = 0; i < 3; i++)
    {
        NiFloatKey* pkFloatKeys;
        unsigned int uiNumFloatKeys;
        NiAnimationKey::KeyType eFloatType;

        pkFloatKeys = pkEulerKey->GetKeys((unsigned char)i);
        uiNumFloatKeys = pkEulerKey->GetNumKeys((unsigned char)i);

        if (uiNumFloatKeys == 0)
            continue;

        eFloatType = pkEulerKey->GetType((unsigned char)i);

        InsertFunction fnInsert = NiAnimationKey::GetInsertFunction(FLOATKEY,
            eFloatType);

        NiAnimationKey* pkAnimKeys = (NiAnimationKey*)pkFloatKeys;

        if (fnInsert(fTime, pkAnimKeys, uiNumFloatKeys))
        {
            bInsertedKey = true;
        }
        pkFloatKeys = (NiFloatKey*)pkAnimKeys;

        pkEulerKey->SetNumKeys((unsigned char)i, uiNumFloatKeys);
        pkEulerKey->SetKeys((unsigned char)i, pkFloatKeys);
    }

    if (bInsertedKey)
    {
        return true;
    }
    return false;
}

bool NiEulerRotKey::IsPosed(const NiAnimationKey* pkKeys, unsigned int)
{
    NiEulerRotKey* pkEulerKey = (NiEulerRotKey*)
        pkKeys->GetKeyAt(0, sizeof(NiEulerRotKey));

    for (unsigned char uc = 0; uc < 3; uc++)
    {
        unsigned int uiNumFloatKeys = pkEulerKey->GetNumKeys(uc);
        if (uiNumFloatKeys > 0)
        {
            NiFloatKey::KeyType eType = pkEulerKey->GetType(uc);
            IsPosedFunction isposed = NiFloatKey::GetIsPosedFunction(eType);

            NiFloatKey* pkFloatKeys = pkEulerKey->GetKeys(uc);
            if (!isposed(pkFloatKeys, uiNumFloatKeys))
            {
                return false;
            }
        }
    }

    return true;
}

NiAnimationKey* NiEulerRotKey::CreateFromStream(NiStream& stream,
    unsigned int uiNumKeys)
{
    NiEulerRotKey* pkEulerRotKeys = NiNew NiEulerRotKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkEulerRotKeys[ui].LoadBinary(stream);
    }
    return pkEulerRotKeys;
}

void NiEulerRotKey::LoadBinary(NiStream& stream)
{
    for (unsigned int uiI = 0; uiI < 3; uiI++)
    {
        NiStreamLoadBinary(stream, m_uiNumKeys[uiI]);

        if (m_uiNumKeys[uiI] > 0)
        {
            NiFloatKey::KeyType eType;
            NiStreamLoadEnum(stream, eType);

            m_eType[uiI] = eType;
            m_ucSizes[uiI] = NiFloatKey::GetKeySize(eType);

            NiFloatKey::CreateFunction cf =
                NiFloatKey::GetCreateFunction(eType);
            m_apkKeys[uiI] = (NiFloatKey*)cf(stream, m_uiNumKeys[uiI]);
        }
    }
}

void NiEulerRotKey::SaveToStream(NiStream& stream, NiAnimationKey* pkKeys,
    unsigned int uiNumKeys)
{
    NiEulerRotKey* pkEulerRotKeys = (NiEulerRotKey*)pkKeys;

    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        SaveBinary(stream, &pkEulerRotKeys[ui]);
    }
}

void NiEulerRotKey::SaveBinary(NiStream& stream, NiAnimationKey* pkKey)
{
    NiEulerRotKey* pkEuler = (NiEulerRotKey*)pkKey;

    for (unsigned int uiI = 0; uiI < 3; uiI++)
    {
        NiStreamSaveBinary(stream, pkEuler->m_uiNumKeys[uiI]);
        if (pkEuler->m_uiNumKeys[uiI] > 0)
        {
            NiStreamSaveEnum(stream, pkEuler->m_eType[uiI]);

            NiFloatKey::SaveFunction sf =
                NiFloatKey::GetSaveFunction(pkEuler->m_eType[uiI]);
            sf(stream, pkEuler->m_apkKeys[uiI], pkEuler->m_uiNumKeys[uiI]);
        }
    }
}
