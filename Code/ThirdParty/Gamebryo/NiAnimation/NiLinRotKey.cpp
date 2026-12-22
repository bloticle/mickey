typedef unsigned long size_t;

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

extern "C" void* memcpy(void*, const void*, size_t);
inline int NiMemcpy(void* pvDest, size_t stDestSize, const void* pvSrc, size_t stCount)
{
    int iRet = 0;
    if (stDestSize < stCount)
        iRet = -1;
    else
        memcpy(pvDest, pvSrc, stCount);
    return iRet;
}
inline void NiMemcpy(void* pvDest, const void* pvSrc, size_t stCount)
{
    NiMemcpy(pvDest, stCount, pvSrc, stCount);
}

class NiMemObject {
public:
    static void* operator new[](size_t stSize, const NiMemHint& kHint);
    static void operator delete[](void* pvMem, size_t stElementSize);
};

class NiQuaternion : public NiMemObject {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    inline NiQuaternion() {}
    inline NiQuaternion(float fW, float fX, float fY, float fZ)
        : m_fW(fW), m_fX(fX), m_fY(fY), m_fZ(fZ) {}
    inline bool operator!=(const NiQuaternion& q) const
    {
        return m_fW != q.m_fW || m_fX != q.m_fX || m_fY != q.m_fY || m_fZ != q.m_fZ;
    }
};

class NiAnimationKey : public NiMemObject {
public:
    enum KeyType {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };
    static bool OkayToInsert(float fTime, const NiAnimationKey* pkKeys,
        unsigned int uiNumKeys, unsigned int& uiInsertAt, unsigned char ucSize);
    float m_fTime;
};

class NiRotKey : public NiAnimationKey {
public:
    static void FillDerivedVals(NiAnimationKey* pkKeys,
        unsigned int uiNumKeys, unsigned char ucSize);
    static NiQuaternion GenInterpDefault(float fTime, NiRotKey* pkKeys,
        KeyType eType, unsigned int uiNumKeys, unsigned char ucSize);
    NiQuaternion m_quat;
};

class NiLinRotKey : public NiRotKey {
public:
    NiLinRotKey();
    ~NiLinRotKey();
    static bool Insert(float fTime, NiAnimationKey*& pkKeys, unsigned int& uiNumKeys);
    static void FillDerivedVals(NiAnimationKey* pkKeys,
        unsigned int uiNumKeys, unsigned char ucSize);
    static void CubicCoefs(const NiAnimationKey* pkKeys, unsigned int uiNumKeys,
        unsigned int uiIndex, void* pvQuat0, void* pvQuat1,
        void* pvOutQuat0, void* pvInQuat1);
    static bool IsPosed(const NiAnimationKey* pkKeys, unsigned int uiNumKeys);
};

bool NiLinRotKey::Insert(float fTime, NiAnimationKey*& pkKeys,
    unsigned int& uiNumKeys)
{
    NiLinRotKey* pkLinRotKeys = (NiLinRotKey*)pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkLinRotKeys, uiNumKeys, uiInsertAt,
        sizeof(NiLinRotKey)))
    {
        NiLinRotKey* pkNewKeys = new (NiMemHint(0)) NiLinRotKey[uiNumKeys + 1];
        uiDestSize = (uiNumKeys + 1) * sizeof(NiLinRotKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkLinRotKeys,
            uiInsertAt * sizeof(NiLinRotKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinRotKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkLinRotKeys[uiInsertAt],
                uiDestSize);
        }

        NiQuaternion kQ = NiRotKey::GenInterpDefault(fTime, pkLinRotKeys,
            LINKEY, uiNumKeys, sizeof(NiLinRotKey));

        NiLinRotKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_quat = kQ;

        uiNumKeys++;
        delete[] pkLinRotKeys;
        pkKeys = pkNewKeys;
        NiLinRotKey::FillDerivedVals(pkKeys, uiNumKeys, sizeof(NiLinRotKey));
        return true;
    }
    else
    {
        return false;
    }
}

void NiLinRotKey::CubicCoefs(const NiAnimationKey* pkKeys,
    unsigned int,
    unsigned int uiIndex, void* pvQuat0,
    void* pvQuat1, void* pvOutQuat0, void* pvInQuat1)
{
    const NiLinRotKey* pkLinKeys = (const NiLinRotKey*)pkKeys;
    *(NiQuaternion*)pvQuat0 = pkLinKeys[uiIndex].m_quat;
    *(NiQuaternion*)pvQuat1 = pkLinKeys[uiIndex + 1].m_quat;
    *(NiQuaternion*)pvOutQuat0 = pkLinKeys[uiIndex].m_quat;
    *(NiQuaternion*)pvInQuat1 = pkLinKeys[uiIndex + 1].m_quat;
}

bool NiLinRotKey::IsPosed(const NiAnimationKey* pkKeys,
    unsigned int uiNumKeys)
{
    if (uiNumKeys > 1)
    {
        const NiLinRotKey* pkLinKeys = (const NiLinRotKey*)pkKeys;
        NiQuaternion kValue = pkLinKeys[0].m_quat;
        for (unsigned int ui = 1; ui < uiNumKeys; ui++)
        {
            if (pkLinKeys[ui].m_quat != kValue)
            {
                return false;
            }
        }
    }
    return true;
}
