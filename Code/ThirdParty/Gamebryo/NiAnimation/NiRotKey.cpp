#ifndef NULL
#define NULL 0
#endif

#ifndef NI_INFINITY
#define NI_INFINITY 3.4028234663852886e+38f
#endif

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;

    inline NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);

    inline void SetW(float w) { m_fW = w; }
    inline float GetW() const { return m_fW; }

    inline bool operator==(const NiQuaternion& q) const
    {
        return m_fW == q.m_fW && m_fX == q.m_fX && m_fY == q.m_fY && m_fZ == q.m_fZ;
    }

    NiQuaternion operator-() const;
    static inline float Dot(const NiQuaternion& p, const NiQuaternion& q)
    {
        return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
    }
};

class NiAnimationKey {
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

    typedef void (*InterpFunction)(float fTime, const NiAnimationKey* pKey0,
        const NiAnimationKey* pKey1, void* pResult);
    typedef void (*CubicCoefsFunction)(const NiAnimationKey* pkKeys,
        unsigned int uiNumKeys, unsigned int uiIndex, void* pvValue0,
        void* pvOutTangent0, void* pvA0, void* pvB0);

    inline float GetTime() const { return m_fTime; }
    inline NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);

    static InterpFunction ms_interps[NUMKEYCONTENTS * NUMKEYTYPES];
    static CubicCoefsFunction ms_cubiccoefs[NUMKEYCONTENTS * NUMKEYTYPES];

protected:
    float m_fTime;
};

class NiRotKey : public NiAnimationKey {
public:
    inline const NiQuaternion& GetQuaternion() const { return m_quat; }
    inline NiRotKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiRotKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }

    static inline InterpFunction GetInterpFunction(KeyType eType)
    {
        return ms_interps[ROTKEY * NUMKEYTYPES + eType];
    }
    static inline CubicCoefsFunction GetCubicCoefsFunction(KeyType eType)
    {
        return ms_cubiccoefs[ROTKEY * NUMKEYTYPES + eType];
    }

    static NiQuaternion GenInterp(float fTime, NiRotKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
        unsigned char ucSize);
    static void GenInterp(float fTime, NiRotKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
        unsigned char ucSize, NiQuaternion* pkResult);
    static NiQuaternion GenInterpDefault(float fTime, NiRotKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
    static void Interpolate(float, const NiAnimationKey*,
        const NiAnimationKey*, void* pResult);
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);
    static void FillDerivedVals(NiAnimationKey* pkKeys,
        unsigned int uiNumKeys, unsigned char ucSize);
    static void GenCubicCoefs(float fTime, NiRotKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
        unsigned char ucSize, float& fTime0, float& fTime1,
        NiQuaternion& kQuat0, NiQuaternion& kQuat1,
        NiQuaternion& kOutQuat0, NiQuaternion& kInQuat1);

protected:
    NiQuaternion m_quat;
    static NiQuaternion ms_kDefault;
};

NiQuaternion NiRotKey::GenInterp(float fTime, NiRotKey* pkKeys,
    KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
    unsigned char ucSize)
{
    if (uiNumKeys == 1)
    {
        if (eType != EULERKEY)
            return pkKeys->GetKeyAt(0, ucSize)->GetQuaternion();
    }

    if (eType == EULERKEY)
    {
        NiRotKey::InterpFunction interp = NiRotKey::GetInterpFunction(eType);
        NiQuaternion kQuat;
        interp(fTime, pkKeys->GetKeyAt(0, ucSize), 0, &kQuat);
        return kQuat;
    }

    unsigned int uiNumKeysM1 = uiNumKeys - 1;

    float fLastTime = pkKeys->GetKeyAt(uiLastIdx, ucSize)->GetTime();
    if (fTime < fLastTime)
    {
        uiLastIdx = 0;
        fLastTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();
    }

    unsigned int uiNextIdx;
    float fNextTime = 0.0f;
    for (uiNextIdx = uiLastIdx + 1; uiNextIdx <= uiNumKeysM1; uiNextIdx++)
    {
        fNextTime = pkKeys->GetKeyAt(uiNextIdx, ucSize)->GetTime();
        if (fTime <= fNextTime)
            break;

        uiLastIdx++;
        fLastTime = fNextTime;
    }

    float fNormTime = (fTime - fLastTime) / (fNextTime - fLastTime);
    NiRotKey::InterpFunction interp = NiRotKey::GetInterpFunction(eType);
    NiQuaternion kQuat;
    interp(fNormTime, pkKeys->GetKeyAt(uiLastIdx, ucSize),
        pkKeys->GetKeyAt(uiNextIdx, ucSize), &kQuat);
    return kQuat;
}

void NiRotKey::GenInterp(float fTime, NiRotKey* pkKeys,
    KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
    unsigned char ucSize, NiQuaternion* pkResult)
{
    if (uiNumKeys > 1)
    {
        NiRotKey* pkLastKey = pkKeys->GetKeyAt(uiLastIdx, ucSize);
        float fLastTime = pkLastKey->GetTime();
        if (fTime < fLastTime)
        {
            uiLastIdx = 0;
            pkLastKey = pkKeys->GetKeyAt(0, ucSize);
            fLastTime = pkLastKey->GetTime();
        }

        NiRotKey* pkNextKey = NULL;
        float fNextTime = 0.0f;
        unsigned int uiNumKeysM1 = uiNumKeys - 1;
        while (uiLastIdx < uiNumKeysM1)
        {
            pkNextKey = pkKeys->GetKeyAt(uiLastIdx + 1, ucSize);
            fNextTime = pkNextKey->GetTime();
            if (fTime <= fNextTime)
                break;

            pkLastKey = pkNextKey;
            fLastTime = fNextTime;
            uiLastIdx++;
        }

        float fNormTime = (fTime - fLastTime) / (fNextTime - fLastTime);
        NiRotKey::InterpFunction interp = NiRotKey::GetInterpFunction(eType);
        interp(fNormTime, pkLastKey, pkNextKey, pkResult);
    }
    else if (eType == EULERKEY)
    {
        NiRotKey::InterpFunction interp = NiRotKey::GetInterpFunction(eType);
        interp(fTime, pkKeys->GetKeyAt(0, ucSize), 0, pkResult);
    }
    else
    {
        *pkResult = pkKeys->GetKeyAt(0, ucSize)->GetQuaternion();
    }
}

NiQuaternion NiRotKey::GenInterpDefault(float fTime, NiRotKey* pkKeys,
    KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->GetTime())
            return pkKeys->GetKeyAt(0, ucSize)->GetQuaternion();
        else if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetQuaternion();
        else
        {
            unsigned int uiLastIdx = 0;
            return NiRotKey::GenInterp(fTime, pkKeys, eType, uiNumKeys,
                uiLastIdx, ucSize);
        }
    }
    else
    {
        return ms_kDefault;
    }
}

void NiRotKey::Interpolate(float, const NiAnimationKey*,
    const NiAnimationKey*, void* pResult)
{
    *(NiQuaternion*)pResult = NiQuaternion(1.0f, 0.0f, 0.0f, 0.0f);
}

bool NiRotKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;

    const NiRotKey& rot0 = (const NiRotKey&)key0;
    const NiRotKey& rot1 = (const NiRotKey&)key1;

    return rot0.m_quat == rot1.m_quat;
}

void NiRotKey::FillDerivedVals(NiAnimationKey* pkKeys,
    unsigned int uiNumKeys, unsigned char ucSize)
{
    unsigned int i;
    for (i = 0; i < uiNumKeys - 1; i++)
    {
        NiRotKey* pkKey0 = (NiRotKey*)pkKeys->GetKeyAt(i, ucSize);
        NiRotKey* pkKey1 = (NiRotKey*)pkKeys->GetKeyAt(i + 1, ucSize);
        if (NiQuaternion::Dot(pkKey0->m_quat, pkKey1->m_quat) < 0.0f)
            pkKey1->m_quat = -pkKey1->m_quat;
    }

    for (i = 0; i < uiNumKeys; i++)
    {
        NiRotKey* pkKey = (NiRotKey*)pkKeys->GetKeyAt(i, ucSize);
        float fW = pkKey->m_quat.GetW();
        if (fW < -1.0f)
            pkKey->m_quat.SetW(-1.0f);
        else if (fW > 1.0f)
            pkKey->m_quat.SetW(1.0f);
    }
}

void NiRotKey::GenCubicCoefs(float fTime, NiRotKey* pkKeys,
    KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
    unsigned char ucSize, float& fTime0, float& fTime1,
    NiQuaternion& kQuat0, NiQuaternion& kQuat1,
    NiQuaternion& kOutQuat0, NiQuaternion& kInQuat1)
{
    if (uiNumKeys == 1)
    {
        kQuat0 = pkKeys->GetKeyAt(0, ucSize)->GetQuaternion();
        kQuat1 = kQuat0;
        kOutQuat0 = kQuat0;
        kInQuat1 = kQuat0;
        fTime0 = 0.0f;
        fTime1 = NI_INFINITY;
        uiLastIdx = 0;
        return;
    }

    unsigned int uiNumKeysM1 = uiNumKeys - 1;
    unsigned int uiStackLastIdx = uiLastIdx;

    float fLastTime = pkKeys->GetKeyAt(uiStackLastIdx, ucSize)->GetTime();
    if (fTime < fLastTime)
    {
        uiStackLastIdx = 0;
        fLastTime = pkKeys->GetKeyAt(0, ucSize)->GetTime();
    }

    unsigned int uiNextIdx;
    float fNextTime = 0.0f;
    for (uiNextIdx = uiStackLastIdx + 1; uiNextIdx <= uiNumKeysM1; uiNextIdx++)
    {
        fNextTime = pkKeys->GetKeyAt(uiNextIdx, ucSize)->GetTime();

        if ((fTime < fNextTime) || (fTime == fNextTime && eType != STEPKEY))
        {
            break;
        }

        uiStackLastIdx++;
        fLastTime = fNextTime;
    }

    if (eType == STEPKEY && fTime >= fNextTime && uiNextIdx == uiNumKeys)
    {
        kQuat0 = pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetQuaternion();
        kQuat1 = kQuat0;
        kOutQuat0 = kQuat0;
        kInQuat1 = kQuat0;
        fTime0 = fNextTime;
        fTime1 = fNextTime;
        uiLastIdx = uiNumKeysM1;
    }
    else
    {
        NiAnimationKey::CubicCoefsFunction cubiccoefs =
            NiRotKey::GetCubicCoefsFunction(eType);
        cubiccoefs(pkKeys, uiNumKeys, uiStackLastIdx, &kQuat0,
            &kQuat1, &kOutQuat0, &kInQuat1);
        fTime0 = fLastTime;
        fTime1 = fNextTime;
        uiLastIdx = uiStackLastIdx;
    }
}
