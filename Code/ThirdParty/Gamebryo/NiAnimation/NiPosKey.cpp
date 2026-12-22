#ifndef NULL
#define NULL 0
#endif

#define NI_INFINITY 3.4028234663852885981170418348452e+38f

class NiPoint3 {
public:
    float x, y, z;
    inline NiPoint3() {}
    inline NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    inline NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    static const NiPoint3 ZERO;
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

    static InterpFunction ms_interps[NUMKEYCONTENTS * NUMKEYTYPES];
    static CubicCoefsFunction ms_cubiccoefs[NUMKEYCONTENTS * NUMKEYTYPES];

    static inline InterpFunction GetInterpFunction(KeyContent eContent, KeyType eType)
    {
        return ms_interps[eContent * NUMKEYTYPES + eType];
    }
    static inline CubicCoefsFunction GetCubicCoefsFunction(KeyContent eContent, KeyType eType)
    {
        return ms_cubiccoefs[eContent * NUMKEYTYPES + eType];
    }

    inline float GetTime() const { return m_fTime; }
    inline NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((unsigned char*)this + uiIndex * ucKeySize);
    }

protected:
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    inline const NiPoint3& GetPos() const { return m_Pos; }
    inline NiPosKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize)
    {
        return (NiPosKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }
    static inline InterpFunction GetInterpFunction(KeyType eType)
    {
        return NiAnimationKey::GetInterpFunction(POSKEY, eType);
    }
    static inline CubicCoefsFunction GetCubicCoefsFunction(KeyType eType)
    {
        return NiAnimationKey::GetCubicCoefsFunction(POSKEY, eType);
    }

    static NiPoint3 GenInterp(float fTime, NiPosKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
        unsigned char ucSize);
    static void GenCubicCoefs(float fTime, NiPosKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
        unsigned char ucSize, float& fTime0, float& fTime1,
        NiPoint3& kValue0, NiPoint3& kOutTangent0,
        NiPoint3& kA0, NiPoint3& kB0);
    static NiPoint3 GenInterpDefault(float fTime, NiPosKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);

protected:
    NiPoint3 m_Pos;
    static NiPoint3 ms_kDefault;
};

// Defined with static initializer in the NiPosKey .bss/.ctors range.

NiPoint3 NiPosKey::GenInterp(float fTime, NiPosKey* pkKeys,
    NiPosKey::KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
    unsigned char ucSize)
{
    if (uiNumKeys == 1)
        return pkKeys->GetKeyAt(0, ucSize)->GetPos();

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
    NiPosKey::InterpFunction interp = NiPosKey::GetInterpFunction(eType);
    NiPoint3 kResult;
    interp(fNormTime, pkKeys->GetKeyAt(uiLastIdx, ucSize),
        pkKeys->GetKeyAt(uiNextIdx, ucSize), &kResult);
    return kResult;
}

void NiPosKey::GenCubicCoefs(float fTime, NiPosKey* pkKeys,
    KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx,
    unsigned char ucSize, float& fTime0, float& fTime1,
    NiPoint3& kValue0, NiPoint3& kOutTangent0,
    NiPoint3& kA0, NiPoint3& kB0)
{
    if (uiNumKeys == 1)
    {
        kValue0 = pkKeys->GetKeyAt(0, ucSize)->GetPos();
        kOutTangent0 = NiPoint3::ZERO;
        kA0 = NiPoint3::ZERO;
        kB0 = NiPoint3::ZERO;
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
        kValue0 = pkKeys->GetKeyAt(uiNumKeysM1, ucSize)->GetPos();
        kOutTangent0 = NiPoint3::ZERO;
        kA0 = NiPoint3::ZERO;
        kB0 = NiPoint3::ZERO;
        fTime0 = fNextTime;
        fTime1 = fNextTime;
        uiLastIdx = uiNumKeysM1;
    }
    else
    {
        NiAnimationKey::CubicCoefsFunction cubiccoefs =
            NiPosKey::GetCubicCoefsFunction(eType);
        cubiccoefs(pkKeys, uiNumKeys, uiStackLastIdx, &kValue0,
            &kOutTangent0, &kA0, &kB0);
        fTime0 = fLastTime;
        fTime1 = fNextTime;
        uiLastIdx = uiStackLastIdx;
    }
}

NiPoint3 NiPosKey::GenInterpDefault(float fTime, NiPosKey* pkKeys,
    KeyType eType, unsigned int uiNumKeys, unsigned char ucSize)
{
    if (uiNumKeys)
    {
        if (fTime < pkKeys->GetKeyAt(0, ucSize)->GetTime())
            return pkKeys->GetKeyAt(0, ucSize)->GetPos();
        else if (fTime > pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetTime())
            return pkKeys->GetKeyAt(uiNumKeys - 1, ucSize)->GetPos();
        else
        {
            unsigned int uiLastIdx = 0;
            return NiPosKey::GenInterp(fTime, pkKeys, eType, uiNumKeys,
                uiLastIdx, ucSize);
        }
    }
    else
    {
        return ms_kDefault;
    }
}
