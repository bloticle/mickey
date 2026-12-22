typedef unsigned long size_t;
typedef unsigned char NiUInt8;
typedef unsigned short NiUInt16;
typedef unsigned int NiUInt32;
typedef int NiInt32;

#define NULL 0
#define UINT_MAX 0xFFFFFFFFu
#define NI_INFINITY (3.402823466e+38F)

extern "C" {
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int enable);
int stricmp(const char*, const char*);
}

inline int NiStricmp(const char* s1, const char* s2) { return stricmp(s1, s2); }

inline NiUInt32 NiAtomicIncrement(NiUInt32& uiValue) {
    bool bOld = OSDisableInterrupts();
    NiUInt32 uiNew = ++uiValue;
    OSRestoreInterrupts(bOld);
    return uiNew;
}

inline NiUInt32 NiAtomicDecrement(NiUInt32& uiValue) {
    bool bOld = OSDisableInterrupts();
    NiUInt32 uiNew = --uiValue;
    OSRestoreInterrupts(bOld);
    return uiNew;
}

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void NiFree(void* pvMem);

class NiMemObject {
public:
    static void* operator new(size_t stSize, NiMemHint kHint);
    static void operator delete(void* pvMem, size_t stElementSize);
    inline static void* operator new(size_t, void* p) { return p; }
    inline static void operator delete(void*, void*) {}
};

#define NiNew new(NiMemHint(0))

template <class T>
class NiTMallocInterface {
public:
    static inline void Deallocate(T* pArray) { NiFree(pArray); }
};

template <class T, class TAlloc>
class NiTSet : public NiMemObject {
public:
    inline NiTSet() : m_pBase(NULL), m_uiAlloced(0), m_uiUsed(0) {}
    inline ~NiTSet() { TAlloc::Deallocate(m_pBase); }
protected:
    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};

template <class T>
class NiTPrimitiveSet : public NiTSet<T, NiTMallocInterface<T> > {
public:
    inline ~NiTPrimitiveSet() {}
};

typedef NiTPrimitiveSet<float> NiFloatSet;

class NiRTTI {
public:
    NiRTTI(const char* pcName, const NiRTTI* pkBaseRTTI);
    inline const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }
    inline bool CopyName(char*, unsigned int) const;
protected:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiFixedString {
public:
    ~NiFixedString();
protected:
    const char* m_kHandle;
};

class NiCloningProcess;
class NiObjectGroup;

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    inline void IncRefCount() { NiAtomicIncrement(m_uiRefCount); }
    inline void DecRefCount() {
        if (NiAtomicDecrement(m_uiRefCount) == 0)
            DeleteThis();
    }
    inline unsigned int GetRefCount() const { return m_uiRefCount; }
protected:
    unsigned int m_uiRefCount;
};

class NiStream {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual void SaveLinkID(class NiObject* pkObject);
    virtual class NiObject* ResolveLinkID();
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject) {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    bool IsKindOf(const NiRTTI* pkRTTI) const {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp) {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject) {
        if (!pkObject)
            return NULL;
        return pkObject->DynamicCast(pkRTTI);
    }
    NiObject* DynamicCast(const NiRTTI* pkRTTI) const {
        return (IsKindOf(pkRTTI) ? (NiObject*)this : 0);
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream& kStream);
    virtual bool StreamCanSkip();
    virtual bool GetStreamableRTTIName(char* acName, unsigned int uiMaxSize) const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* pkGroup);
};

#define NiIsKindOf(classname, pkObject) classname::IsKindOf(&classname::ms_RTTI, pkObject)
#define NiDynamicCast(classname, pkObject) ((classname*)classname::DynamicCast(&classname::ms_RTTI, pkObject))

template <class T>
class NiPointer {
public:
    inline NiPointer(T* pObject = (T*)0) {
        m_pObject = pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    inline ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    inline operator T*() const { return m_pObject; }
    inline T& operator*() const { return *m_pObject; }
    inline T* operator->() const { return m_pObject; }
    inline NiPointer& operator=(T* pObject) {
        if (m_pObject != pObject) {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
        return *this;
    }
protected:
    T* m_pObject;
};

class NiAnimationKey {
public:
    enum KeyType { NOINTERP = 0 };
    inline float GetTime() const { return m_fTime; }
    inline NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }
protected:
    float m_fTime;
};

class NiFloatKey : public NiAnimationKey {
public:
    static int RegisterLoader();
    inline NiFloatKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const {
        return (NiFloatKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }
};

class NiBoolKey : public NiAnimationKey {
public:
    static int RegisterLoader();
    inline bool GetBool() const { return m_bBool; }
    inline NiBoolKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const {
        return (NiBoolKey*)NiAnimationKey::GetKeyAt(uiIndex, ucKeySize);
    }
    static bool GenInterp(float fTime, NiBoolKey* pkKeys, KeyType eType,
        unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);
protected:
    bool m_bBool;
};

class NiColorKey { public: static int RegisterLoader(); };
class NiPosKey { public: static int RegisterLoader(); };
class NiRotKey { public: static int RegisterLoader(); };

class NiFloodgateSDM {
public:
    NiFloodgateSDM();
};

class NiFloatData : public NiObject {
public:
    inline NiFloatKey* GetAnim(unsigned int& uiNumKeys, NiFloatKey::KeyType& eType,
        unsigned char& ucSize) const {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }
protected:
    unsigned int m_uiNumKeys;
    NiFloatKey* m_pkKeys;
    NiFloatKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

class NiBoolData : public NiObject {
public:
    inline NiBoolKey* GetAnim(unsigned int& uiNumKeys, NiBoolKey::KeyType& eType,
        unsigned char& ucSize) const {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }
protected:
    unsigned int m_uiNumKeys;
    NiBoolKey* m_pkKeys;
    NiBoolKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};

class NiEvaluatorSPData;
class NiEvaluator : public NiObject {
public:
    virtual void ev16();
    virtual bool GetChannelPosedValue(unsigned int uiChannel, void* pvResult) const;
    virtual bool UpdateChannel(float fTime, unsigned int uiChannel,
        NiEvaluatorSPData* pkEvalSPData, void* pvResult) const;
};

class NiKeyBasedEvaluator : public NiEvaluator {};

class NiFloatEvaluator : public NiKeyBasedEvaluator {
public:
    static const NiRTTI ms_RTTI;
    inline NiFloatKey* GetKeys(unsigned int& uiNumKeys,
        NiFloatKey::KeyType& eType, unsigned char& ucSize) const {
        if (m_spFloatData)
            return m_spFloatData->GetAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = NiFloatKey::NOINTERP;
        ucSize = 0;
        return NULL;
    }
protected:
    unsigned char m_pad[0x1C];
    NiPointer<NiFloatData> m_spFloatData;
};

class NiBoolEvaluator : public NiKeyBasedEvaluator {
public:
    static const NiRTTI ms_RTTI;
    inline NiBoolKey* GetKeys(unsigned int& uiNumKeys,
        NiBoolKey::KeyType& eType, unsigned char& ucSize) const {
        if (m_spBoolData)
            return m_spBoolData->GetAnim(uiNumKeys, eType, ucSize);
        uiNumKeys = 0;
        eType = NiBoolKey::NOINTERP;
        ucSize = 0;
        return NULL;
    }
protected:
    unsigned char m_pad[0x1C];
    NiPointer<NiBoolData> m_spBoolData;
};

class NiConstFloatEvaluator : public NiEvaluator {
public:
    NiConstFloatEvaluator(float fPoseValue);
protected:
    unsigned char m_pad[0x20];
};

class NiConstBoolEvaluator : public NiEvaluator {
public:
    NiConstBoolEvaluator(float fPoseValue);
protected:
    unsigned char m_pad[0x20];
};

class NiInterpolator : public NiObject {
public:
    virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23();
    virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27();
    virtual void i28();
    virtual void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const;
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
};

class NiFloatInterpolator : public NiInterpolator {
public:
    static const NiRTTI ms_RTTI;
    NiFloatInterpolator(float fPoseValue);
protected:
    unsigned char m_pad[0x10];
};

class NiBoolInterpolator : public NiInterpolator {
public:
    static const NiRTTI ms_RTTI;
    NiBoolInterpolator(bool bPoseValue);
protected:
    unsigned char m_pad[0x10];
};

class NiBlendInterpolator : public NiInterpolator {
public:
    static const unsigned char INVALID_INDEX;
    unsigned char GetHighestWeightedIndex() const;
    inline NiInterpolator* GetInterpolator(unsigned char ucIndex = 0) const {
        if (m_ucInterpCount == 1 && ucIndex == m_ucSingleIdx)
            return m_pkSingleInterpolator;
        return m_pkInterpArray[ucIndex].m_spInterpolator;
    }
protected:
    struct InterpArrayItem {
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };
    unsigned char m_pad[0x5];
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    unsigned char m_pad2[0x18];
};

class NiBlendFloatInterpolator : public NiBlendInterpolator {
public:
    static const NiRTTI ms_RTTI;
    NiBlendFloatInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
};

class NiBlendBoolInterpolator : public NiBlendInterpolator {
public:
    static const NiRTTI ms_RTTI;
    NiBlendBoolInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
};

struct NiPSParticleTransform {
    float m_afRotate[3][3];
    float m_afTranslate[3];
    float m_fScale;
};

struct NiPSParticleEmitterData {
    unsigned char m_pad[0x64];
    NiPSParticleTransform m_kTransform;
};

class NiControllerSequence {
public:
    inline unsigned int GetActivationID() const { return m_uiActivationID; }
protected:
    unsigned char m_pad[0x8];
    unsigned int m_uiActivationID;
};

class NiPSParticleSystem : public NiObject {
public:
    static const NiRTTI ms_RTTI;
    inline float GetLastTime() const { return m_fLastTime; }
    inline void SyncEmitterTransform() {
        if (m_bSyncFlag && m_pkEmitterData) {
            m_kTransform = m_pkEmitterData->m_kTransform;
        }
    }
protected:
    unsigned char m_pad0[0x5C - 0x08];
    NiPSParticleEmitterData* m_pkEmitterData;
    NiPSParticleTransform m_kTransform;
    bool m_bSyncFlag;
    unsigned char m_pad1[0x1FC - 0x95 + 0x08];
    float m_fLastTime;
};

class NiPSEmitter {
public:
    virtual void e0(); virtual void e1(); virtual void e2(); virtual void e3();
    virtual void e4(); virtual void e5(); virtual void e6(); virtual void e7();
    virtual void e8(); virtual void e9(); virtual void e10(); virtual void e11();
    virtual void e12(); virtual void e13(); virtual void e14(); virtual void e15();
    virtual void EmitParticles(NiPSParticleSystem* pkParticleSystem, float fTime,
        NiUInt32 uiNumParticles, const float* pfAges);
};

class NiTimeController : public NiObject {
public:
    enum { MANAGER_CONTROLLED = 0x0020 };
    inline bool GetManagerControlled() const { return (m_uFlags & MANAGER_CONTROLLED) != 0; }
    virtual void Stop();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual void ResetTimeExtrema();
protected:
    unsigned short m_uFlags;
    unsigned char m_pad1[0xA];
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    unsigned char m_pad2[0xC];
    float m_fScaledTime;
    void* m_pkTarget;
    unsigned char m_pad3[0x4];
};

class NiInterpController : public NiTimeController {
public:
    static const unsigned short INVALID_INDEX;
    virtual unsigned short GetInterpolatorCount() const = 0;
    virtual const char* GetInterpolatorID(unsigned short usIndex = 0) = 0;
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const = 0;
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const = 0;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex = 0) = 0;
    virtual NiEvaluator* CreatePoseEvaluator(unsigned short usIndex = 0) = 0;
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex = 0) = 0;
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex = 0) = 0;
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex = 0,
        bool bManagerControlled = false, float fWeightThreshold = 0.0f,
        unsigned char ucArraySize = 2) const = 0;
protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, unsigned short usIndex) const = 0;
};

class NiSingleInterpController : public NiInterpController {
public:
    virtual ~NiSingleInterpController();
protected:
    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiPSEmitterCtlr : public NiSingleInterpController {
public:
    NiPSEmitterCtlr();
    inline virtual ~NiPSEmitterCtlr() {}
    static const NiRTTI ms_RTTI;
    virtual void Stop();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    void CopyMembers(NiPSEmitterCtlr* pkDest, NiCloningProcess& kCloning);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
protected:
    NiFixedString m_kEmitterName;
    NiPSEmitter* m_pkEmitter;
};

class NiPSEmitParticlesCtlr : public NiPSEmitterCtlr {
public:
    static const NiRTTI ms_RTTI;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(NiPSEmitParticlesCtlr* pkDest, NiCloningProcess& kCloning);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    static NiObject* CreateObject(const char** ppcArguments = NULL, unsigned int uiArgCount = 0);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);

    NiPSEmitParticlesCtlr();
    virtual ~NiPSEmitParticlesCtlr();

    virtual void Stop();
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual void ResetTimeExtrema();

    virtual unsigned short GetInterpolatorCount() const;
    virtual const char* GetInterpolatorID(unsigned short usIndex = 0);
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const;
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex = 0);

    virtual NiEvaluator* CreatePoseEvaluator(unsigned short usIndex = 0);
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex = 0);
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex = 0);
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex = 0,
        bool bManagerControlled = false, float fWeightThreshold = 0.0f,
        unsigned char ucArraySize = 2) const;

    NiFloatInterpolator* GetBirthRateInterpolator() const;
    NiBoolInterpolator* GetEmitterActiveInterpolator() const;

protected:
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, unsigned short usIndex) const;
    void UpdateParticleSystemEval(float fTime);
    void EmitParticles(float fTime, float fCurTime, float fLastTime,
        float fEmitStart, float fEmitStop, float fBirthRate);
    bool UpdateValue(float fUpdateTime, NiControllerSequence* pkSequence,
        NiEvaluator* pkEvaluator, NiEvaluatorSPData** ppkEvalSPData,
        unsigned short usIndex);

    NiPointer<NiInterpolator> m_spEmitterActiveInterpolator;
    NiInterpolator* m_pkLastBirthRateInterpolator;
    float m_fLastScaledTime;
    bool m_bLastActive;
    NiFloatSet m_kParticleAges;

    enum { BIRTH_RATE = 0, EMITTER_ACTIVE, NUM_EVALUATORS };
    NiEvaluator* m_apkEvaluator[NUM_EVALUATORS];
    NiEvaluatorSPData* m_apkEvalSPData[NUM_EVALUATORS];
    NiEvaluator* m_pkLastBirthRateEvaluator;
    unsigned int m_uiLastSequenceActivationID;
    float m_fLastUpdateValueTimeEval;
    unsigned short m_usLastUpdateValueIndexEval;

    static const char* ms_pcBirthRate;
    static const char* ms_pcEmitterActive;
    static const NiUInt16 ms_usBirthRateIndex;
    static const NiUInt16 ms_usEmitterActiveIndex;
};

static NiFloodgateSDM s_kNiFloodgateSDM;
static int s_iFloatKey = NiFloatKey::RegisterLoader();
static int s_iBoolKey = NiBoolKey::RegisterLoader();
static int s_iColorKey = NiColorKey::RegisterLoader();
static int s_iPosKey = NiPosKey::RegisterLoader();
static int s_iRotKey = NiRotKey::RegisterLoader();

const char* NiPSEmitParticlesCtlr::ms_pcBirthRate = "BirthRate";
const char* NiPSEmitParticlesCtlr::ms_pcEmitterActive = "EmitterActive";
static const char* s_pcViewerStr = "Emitter Active Interpolator";
const NiRTTI NiPSEmitParticlesCtlr::ms_RTTI("NiPSEmitParticlesCtlr", &NiPSEmitterCtlr::ms_RTTI);

const NiUInt16 NiPSEmitParticlesCtlr::ms_usBirthRateIndex = 0;
const NiUInt16 NiPSEmitParticlesCtlr::ms_usEmitterActiveIndex = 1;

extern const unsigned short INVALID_INDEX_VAL;

NiPSEmitParticlesCtlr::NiPSEmitParticlesCtlr() :
    m_spEmitterActiveInterpolator(NULL),
    m_pkLastBirthRateInterpolator(NULL),
    m_fLastScaledTime(-NI_INFINITY),
    m_bLastActive(false),
    m_kParticleAges(),
    m_pkLastBirthRateEvaluator(NULL),
    m_uiLastSequenceActivationID(UINT_MAX),
    m_fLastUpdateValueTimeEval(-NI_INFINITY),
    m_usLastUpdateValueIndexEval(INVALID_INDEX_VAL)
{
    for (unsigned int ui = 0; ui < NUM_EVALUATORS; ui++) {
        m_apkEvaluator[ui] = NULL;
        m_apkEvalSPData[ui] = NULL;
    }
}

struct NiEvalTimeHolder {
    unsigned char m_pad[0x50];
    float m_fScaledTime;
};

bool NiPSEmitParticlesCtlr::UpdateValue(
    float fUpdateTime,
    NiControllerSequence* pkSequence,
    NiEvaluator* pkEvaluator,
    NiEvaluatorSPData** ppkEvalSPData,
    unsigned short usIndex)
{
    m_apkEvaluator[usIndex] = pkEvaluator;
    m_apkEvalSPData[usIndex] = ppkEvalSPData ? *ppkEvalSPData : NULL;

    if (fUpdateTime == m_fLastUpdateValueTimeEval &&
        (1 - usIndex) == m_usLastUpdateValueIndexEval)
    {
        if (m_uiLastSequenceActivationID != pkSequence->GetActivationID()) {
            m_pkLastBirthRateEvaluator = NULL;
            m_uiLastSequenceActivationID = pkSequence->GetActivationID();
            NiPSParticleSystem* pkTarget = NiDynamicCast(NiPSParticleSystem, *(NiObject**)((char*)this + 0x3C));
            if (pkTarget) {
                pkTarget->SyncEmitterTransform();
            }
        }
        m_fScaledTime = ((NiEvalTimeHolder*)pkSequence)->m_fScaledTime;
        UpdateParticleSystemEval(fUpdateTime);
        m_fLastUpdateValueTimeEval = -NI_INFINITY;
        NiPSParticleSystem* pkPS = NiDynamicCast(NiPSParticleSystem, *(NiObject**)((char*)this + 0x3C));
        if (pkPS) {
            pkPS->SyncEmitterTransform();
        }
    } else {
        m_fLastUpdateValueTimeEval = fUpdateTime;
        m_usLastUpdateValueIndexEval = usIndex;
    }

    return true;
}

void NiPSEmitParticlesCtlr::UpdateParticleSystemEval(float)
{
    if (!m_apkEvaluator[BIRTH_RATE] || !m_apkEvaluator[EMITTER_ACTIVE])
        return;

    float fPosedEmitterActive;
    bool bIsEmitterActivePosed = m_apkEvaluator[EMITTER_ACTIVE]->
        GetChannelPosedValue(0, &fPosedEmitterActive);
    if (bIsEmitterActivePosed && fPosedEmitterActive < 0.5f)
        return;

    if (!bIsEmitterActivePosed && !m_apkEvalSPData[EMITTER_ACTIVE])
        return;

    float fScaledTime = m_fScaledTime;

    if (m_pkLastBirthRateEvaluator != m_apkEvaluator[BIRTH_RATE])
    {
        m_fLastScaledTime = fScaledTime;
        if (bIsEmitterActivePosed)
        {
            m_bLastActive = (fPosedEmitterActive >= 0.5f);
        }
        else
        {
            float fLastActiveBool;
            m_apkEvaluator[EMITTER_ACTIVE]->UpdateChannel(fScaledTime, 0,
                m_apkEvalSPData[EMITTER_ACTIVE], &fLastActiveBool);
            m_bLastActive = (fLastActiveBool >= 0.5f);
        }
        m_pkLastBirthRateEvaluator = m_apkEvaluator[BIRTH_RATE];
        return;
    }

    float fPosedBirthRate;
    bool bIsBirthRatePosed = m_apkEvaluator[BIRTH_RATE]->
        GetChannelPosedValue(0, &fPosedBirthRate);
    if (!bIsBirthRatePosed && !m_apkEvalSPData[BIRTH_RATE])
        return;

    if (bIsEmitterActivePosed)
    {
        float fLastScaledTime = m_fLastScaledTime;
        float fPSysLastTime =
            ((NiPSParticleSystem*)m_pkTarget)->GetLastTime();
        m_fLastScaledTime = fScaledTime;

        if (bIsBirthRatePosed)
        {
            float fDeltaTime = fScaledTime - fLastScaledTime;
            if (fLastScaledTime > fScaledTime)
            {
                fLastScaledTime = 0.0f;
                fDeltaTime = fScaledTime;
            }

            EmitParticles(fPSysLastTime + fDeltaTime,
                fScaledTime, fLastScaledTime, 0.0f, fScaledTime, fPosedBirthRate);
            return;
        }

        NiFloatEvaluator* pkFloatEval = NiDynamicCast(NiFloatEvaluator,
            m_apkEvaluator[BIRTH_RATE]);
        if (!pkFloatEval)
            return;

        NiUInt32 uiNumBirthRateKeys;
        NiFloatKey::KeyType eBirthRateKeyType;
        NiUInt8 ucBirthRateSize;
        NiFloatKey* pkBirthRateKeys = pkFloatEval->GetKeys(
            uiNumBirthRateKeys, eBirthRateKeyType, ucBirthRateSize);

        NiFloatKey* pkBeginBirthRateKey = pkBirthRateKeys->GetKeyAt(0, ucBirthRateSize);
        float fBeginKeyTime = pkBeginBirthRateKey->GetTime();

        NiFloatKey* pkEndBirthRateKey = pkBirthRateKeys->GetKeyAt(
            uiNumBirthRateKeys - 1, ucBirthRateSize);
        float fEndKeyTime = pkEndBirthRateKey->GetTime();

        float fBirthRate;
        float fLoopDeltaTime = 0.0f;
        if (fLastScaledTime > fScaledTime)
        {
            m_apkEvaluator[BIRTH_RATE]->UpdateChannel(
                fLastScaledTime + (fEndKeyTime - fLastScaledTime) * 0.5f,
                0, m_apkEvalSPData[BIRTH_RATE], &fBirthRate);

            fLoopDeltaTime = fEndKeyTime - fLastScaledTime;

            EmitParticles(fPSysLastTime + fLoopDeltaTime,
                fEndKeyTime, fLastScaledTime, fBeginKeyTime, fEndKeyTime, fBirthRate);

            fLastScaledTime = pkBirthRateKeys->GetKeyAt(0, ucBirthRateSize)->GetTime();
        }

        m_apkEvaluator[BIRTH_RATE]->UpdateChannel(
            fLastScaledTime + (fScaledTime - fLastScaledTime) * 0.5f,
            0, m_apkEvalSPData[BIRTH_RATE], &fBirthRate);

        EmitParticles(fPSysLastTime + (fScaledTime - fLastScaledTime) + fLoopDeltaTime,
            fScaledTime, fLastScaledTime, fBeginKeyTime, fScaledTime, fBirthRate);
        return;
    }

    NiBoolEvaluator* pkBoolEval = NiDynamicCast(NiBoolEvaluator,
        m_apkEvaluator[EMITTER_ACTIVE]);
    if (!pkBoolEval)
        return;

    NiUInt32 uiNumEmitterActiveKeys;
    NiBoolKey::KeyType eEmitterActiveKeyType;
    NiUInt8 ucEmitterActiveSize;
    NiBoolKey* pkEmitterActiveKeys = pkBoolEval->GetKeys(
        uiNumEmitterActiveKeys, eEmitterActiveKeyType, ucEmitterActiveSize);

    NiUInt32 uiLastEmitterActiveIdx = 0;
    bool bCurActive = NiBoolKey::GenInterp(fScaledTime, pkEmitterActiveKeys,
        eEmitterActiveKeyType, uiNumEmitterActiveKeys,
        uiLastEmitterActiveIdx, ucEmitterActiveSize);

    if (m_fLastScaledTime == -NI_INFINITY)
    {
        m_fLastScaledTime = fScaledTime;
        m_bLastActive = bCurActive;
        return;
    }

    float fLastScaledTime = m_fLastScaledTime;
    bool bLastActive = m_bLastActive;
    m_fLastScaledTime = fScaledTime;
    m_bLastActive = bCurActive;

    bool bDone = false;
    while (!bDone)
    {
        bool bHasLooped = false;
        if (fLastScaledTime > fScaledTime)
            bHasLooped = true;

        NiUInt32 uiStartKey;
        if (bLastActive)
        {
            for (uiStartKey = uiNumEmitterActiveKeys; uiStartKey > 0; uiStartKey--)
            {
                NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(
                    uiStartKey - 1, ucEmitterActiveSize);
                if (pkKey->GetTime() <= fLastScaledTime && !pkKey->GetBool())
                    break;
            }
        }
        else
        {
            for (uiStartKey = 0; uiStartKey < uiNumEmitterActiveKeys; uiStartKey++)
            {
                NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(uiStartKey, ucEmitterActiveSize);
                if (pkKey->GetTime() > fLastScaledTime &&
                    (bHasLooped || pkKey->GetTime() <= fScaledTime) &&
                    pkKey->GetBool())
                    break;
            }
            if (uiStartKey == uiNumEmitterActiveKeys)
            {
                if (bHasLooped)
                {
                    for (uiStartKey = 0; uiStartKey < uiNumEmitterActiveKeys; uiStartKey++)
                    {
                        NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(
                            uiStartKey, ucEmitterActiveSize);
                        if (pkKey->GetTime() < fScaledTime && pkKey->GetBool())
                            break;
                    }
                    if (uiStartKey == uiNumEmitterActiveKeys)
                        return;
                }
                else
                {
                    return;
                }
            }
        }

        NiUInt32 uiStopKey;
        for (uiStopKey = uiStartKey; uiStopKey < uiNumEmitterActiveKeys; uiStopKey++)
        {
            NiBoolKey* pkKey = pkEmitterActiveKeys->GetKeyAt(uiStopKey, ucEmitterActiveSize);
            if (!pkKey->GetBool())
                break;
        }

        if (uiStopKey == uiNumEmitterActiveKeys)
            uiStopKey--;

        NiBoolKey* pkStartKey = pkEmitterActiveKeys->GetKeyAt(uiStartKey, ucEmitterActiveSize);
        NiBoolKey* pkStopKey = pkEmitterActiveKeys->GetKeyAt(uiStopKey, ucEmitterActiveSize);

        float fCurTime, fLastTime, fEmitStart, fEmitStop;
        float fBirthRate = fPosedBirthRate;

        if (bHasLooped)
        {
            if (pkStopKey->GetTime() > fLastScaledTime)
            {
                fCurTime = pkEmitterActiveKeys->GetKeyAt(
                    uiNumEmitterActiveKeys - 1, ucEmitterActiveSize)->GetTime();
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                if (!bIsBirthRatePosed)
                {
                    m_apkEvaluator[BIRTH_RATE]->UpdateChannel(
                        fEmitStart + (fEmitStop - fEmitStart) * 0.5f,
                        0, m_apkEvalSPData[BIRTH_RATE], &fBirthRate);
                }
            }
            else
            {
                fCurTime = fScaledTime;
                fLastTime = pkEmitterActiveKeys->GetKeyAt(0, ucEmitterActiveSize)->GetTime();
                fEmitStart = pkStartKey->GetTime();
                if (pkStopKey->GetTime() < fScaledTime)
                    fEmitStop = pkStopKey->GetTime();
                else
                    fEmitStop = fScaledTime;

                if (!bIsBirthRatePosed)
                {
                    m_apkEvaluator[BIRTH_RATE]->UpdateChannel(
                        fEmitStart + (fEmitStop - fEmitStart) * 0.5f,
                        0, m_apkEvalSPData[BIRTH_RATE], &fBirthRate);
                }
            }
        }
        else
        {
            if (pkStopKey->GetTime() < fScaledTime)
            {
                fCurTime = pkStopKey->GetTime();
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                if (!bIsBirthRatePosed)
                {
                    m_apkEvaluator[BIRTH_RATE]->UpdateChannel(
                        fEmitStart + (fEmitStop - fEmitStart) * 0.5f,
                        0, m_apkEvalSPData[BIRTH_RATE], &fBirthRate);
                }
            }
            else
            {
                fCurTime = fScaledTime;
                fLastTime = fLastScaledTime;
                fEmitStart = pkStartKey->GetTime();
                fEmitStop = pkStopKey->GetTime();

                if (!bIsBirthRatePosed)
                {
                    m_apkEvaluator[BIRTH_RATE]->UpdateChannel(
                        fScaledTime, 0, m_apkEvalSPData[BIRTH_RATE], &fBirthRate);
                }
            }
        }

        float fPSysLastTime = ((NiPSParticleSystem*)m_pkTarget)->GetLastTime();
        if (bHasLooped)
            fPSysLastTime += m_fHiKeyTime - m_fLoKeyTime;

        EmitParticles(fPSysLastTime + fScaledTime - fLastScaledTime,
            fCurTime, fLastTime, fEmitStart, fEmitStop, fBirthRate);

        if (pkStopKey->GetTime() < fScaledTime)
        {
            fLastScaledTime = fCurTime;
            bLastActive = NiBoolKey::GenInterp(fLastScaledTime,
                pkEmitterActiveKeys, eEmitterActiveKeyType,
                uiNumEmitterActiveKeys, uiLastEmitterActiveIdx,
                ucEmitterActiveSize);
        }
        else
        {
            bDone = true;
        }
    }
}

void NiPSEmitParticlesCtlr::EmitParticles(
    float fTime, float fCurTime, float fLastTime,
    float fEmitStart, float fEmitStop, float fBirthRate)
{
    if (fBirthRate > 0.0f && fEmitStart < fEmitStop &&
        fCurTime > fEmitStart && fLastTime < fEmitStop)
    {
        float fCurDelta;
        if (fCurTime <= fEmitStop)
            fCurDelta = fCurTime - fEmitStart;
        else
            fCurDelta = fEmitStop - fEmitStart;

        float fLastDelta = 0.0f;
        if (fLastTime >= fEmitStart)
            fLastDelta = fLastTime - fEmitStart;

        NiUInt32 uiCurNumParticles = (NiUInt32)(fBirthRate * fCurDelta);
        NiUInt32 uiLastNumParticles = (NiUInt32)(fBirthRate * fLastDelta);
        NiUInt32 uiNewParticles = uiCurNumParticles - uiLastNumParticles;
        float fParticleAge = 1.0f / fBirthRate;

        float afParticleAges[50];
        if (uiNewParticles > 50)
        {
            uiNewParticles = 50;
            fParticleAge = 1.0f;
        }
        for (NiUInt32 ui = 0; ui < uiNewParticles; ui++)
        {
            afParticleAges[ui] = fCurDelta - (++uiLastNumParticles * fParticleAge);
        }

        m_pkEmitter->EmitParticles(
            (NiPSParticleSystem*)m_pkTarget,
            fTime,
            uiNewParticles,
            afParticleAges);
    }
}

NiFloatInterpolator* NiPSEmitParticlesCtlr::GetBirthRateInterpolator() const
{
    NiFloatInterpolator* pkFloatInterp = NiDynamicCast(NiFloatInterpolator,
        m_spInterpolator);
    if (pkFloatInterp)
        return pkFloatInterp;

    NiBlendFloatInterpolator* pkBlendInterp = NiDynamicCast(
        NiBlendFloatInterpolator, m_spInterpolator);
    if (pkBlendInterp)
    {
        unsigned char ucIndex = pkBlendInterp->GetHighestWeightedIndex();
        if (ucIndex != NiBlendInterpolator::INVALID_INDEX)
            return (NiFloatInterpolator*)pkBlendInterp->GetInterpolator(ucIndex);
    }
    return NULL;
}

NiBoolInterpolator* NiPSEmitParticlesCtlr::GetEmitterActiveInterpolator() const
{
    NiBoolInterpolator* pkBoolInterp = NiDynamicCast(NiBoolInterpolator,
        m_spEmitterActiveInterpolator);
    if (pkBoolInterp)
        return pkBoolInterp;

    NiBlendBoolInterpolator* pkBlendInterp = NiDynamicCast(
        NiBlendBoolInterpolator, m_spEmitterActiveInterpolator);
    if (pkBlendInterp)
    {
        unsigned char ucIndex = pkBlendInterp->GetHighestWeightedIndex();
        if (ucIndex != NiBlendInterpolator::INVALID_INDEX)
            return (NiBoolInterpolator*)pkBlendInterp->GetInterpolator(ucIndex);
    }
    return NULL;
}

void NiPSEmitParticlesCtlr::Stop()
{
    m_fLastScaledTime = -NI_INFINITY;
    NiPSEmitterCtlr::Stop();
}

void NiPSEmitParticlesCtlr::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    NiPSEmitterCtlr::GuaranteeTimeRange(fStartTime, fEndTime);
    if (m_spEmitterActiveInterpolator)
        m_spEmitterActiveInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
}

void NiPSEmitParticlesCtlr::ResetTimeExtrema()
{
    if (GetManagerControlled())
        return;

    m_spInterpolator->GetActiveTimeRange(m_fLoKeyTime, m_fHiKeyTime);

    float fLoKeyTime, fHiKeyTime;
    m_spEmitterActiveInterpolator->GetActiveTimeRange(fLoKeyTime, fHiKeyTime);
    if (fLoKeyTime < m_fLoKeyTime)
        m_fLoKeyTime = fLoKeyTime;
    if (fHiKeyTime > m_fHiKeyTime)
        m_fHiKeyTime = fHiKeyTime;
}

unsigned short NiPSEmitParticlesCtlr::GetInterpolatorCount() const
{
    return 2;
}

const char* NiPSEmitParticlesCtlr::GetInterpolatorID(unsigned short usIndex)
{
    if (usIndex == ms_usBirthRateIndex)
        return ms_pcBirthRate;
    else if (usIndex == ms_usEmitterActiveIndex)
        return ms_pcEmitterActive;
    return NULL;
}

unsigned short NiPSEmitParticlesCtlr::GetInterpolatorIndex(const char* pcID) const
{
    if (NiStricmp(pcID, ms_pcBirthRate) == 0)
        return ms_usBirthRateIndex;
    else if (NiStricmp(pcID, ms_pcEmitterActive) == 0)
        return ms_usEmitterActiveIndex;
    return INVALID_INDEX;
}

NiInterpolator* NiPSEmitParticlesCtlr::GetInterpolator(unsigned short usIndex) const
{
    if (usIndex == ms_usBirthRateIndex)
        return m_spInterpolator;
    else if (usIndex == ms_usEmitterActiveIndex)
        return m_spEmitterActiveInterpolator;
    return NULL;
}

void NiPSEmitParticlesCtlr::SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex)
{
    if (usIndex == ms_usBirthRateIndex)
        m_spInterpolator = pkInterpolator;
    else if (usIndex == ms_usEmitterActiveIndex)
        m_spEmitterActiveInterpolator = pkInterpolator;
}

NiEvaluator* NiPSEmitParticlesCtlr::CreatePoseEvaluator(unsigned short usIndex)
{
    if (usIndex == ms_usBirthRateIndex)
        return NiNew NiConstFloatEvaluator(0.0f);
    else if (usIndex == ms_usEmitterActiveIndex)
        return NiNew NiConstBoolEvaluator(0.0f);
    return NULL;
}

NiInterpolator* NiPSEmitParticlesCtlr::CreatePoseInterpolator(unsigned short usIndex)
{
    if (usIndex == ms_usBirthRateIndex)
        return NiNew NiFloatInterpolator(0.0f);
    else if (usIndex == ms_usEmitterActiveIndex)
        return NiNew NiBoolInterpolator(false);
    return NULL;
}

void NiPSEmitParticlesCtlr::SynchronizePoseInterpolator(NiInterpolator*, unsigned short)
{
}

NiBlendInterpolator* NiPSEmitParticlesCtlr::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, float fWeightThreshold,
    unsigned char ucArraySize) const
{
    if (usIndex == ms_usBirthRateIndex)
        return NiNew NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
    else if (usIndex == ms_usEmitterActiveIndex)
        return NiNew NiBlendBoolInterpolator(bManagerControlled, fWeightThreshold, ucArraySize);
    return NULL;
}

bool NiPSEmitParticlesCtlr::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    if (usIndex == ms_usBirthRateIndex &&
        (NiIsKindOf(NiFloatInterpolator, pkInterpolator) ||
         NiIsKindOf(NiBlendFloatInterpolator, pkInterpolator)))
    {
        return true;
    }
    else if (usIndex == ms_usEmitterActiveIndex &&
        (NiIsKindOf(NiBoolInterpolator, pkInterpolator) ||
         NiIsKindOf(NiBlendBoolInterpolator, pkInterpolator)))
    {
        return true;
    }
    return false;
}

NiObject* NiPSEmitParticlesCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSEmitParticlesCtlr* pkClone = NiNew NiPSEmitParticlesCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

void NiPSEmitParticlesCtlr::CopyMembers(NiPSEmitParticlesCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiPSEmitterCtlr::CopyMembers(pkDest, kCloning);
    if (m_spEmitterActiveInterpolator)
    {
        pkDest->m_spEmitterActiveInterpolator = (NiInterpolator*)
            m_spEmitterActiveInterpolator->CreateClone(kCloning);
    }
}

void NiPSEmitParticlesCtlr::ProcessClone(NiCloningProcess& kCloning)
{
    NiPSEmitterCtlr::ProcessClone(kCloning);
    if (m_spEmitterActiveInterpolator)
        m_spEmitterActiveInterpolator->ProcessClone(kCloning);
}

NiObject* NiPSEmitParticlesCtlr::CreateObject(const char** ppcArguments, unsigned int uiArgCount)
{
    NiPSEmitParticlesCtlr* pkObject = NULL;
    if (uiArgCount == 2 && ppcArguments != NULL && *(int*)ppcArguments[0] == -1)
    {
        pkObject = (NiPSEmitParticlesCtlr*)ppcArguments[1];
        NiUInt32 uiRefCount = pkObject->GetRefCount();
        pkObject->~NiPSEmitParticlesCtlr();
        new (pkObject) NiPSEmitParticlesCtlr();
        for (NiUInt32 ui = 0; ui < uiRefCount; ui++)
            pkObject->IncRefCount();
    }
    if (!pkObject)
        pkObject = NiNew NiPSEmitParticlesCtlr();
    return pkObject;
}

NiPSEmitParticlesCtlr::~NiPSEmitParticlesCtlr() {}

void NiPSEmitParticlesCtlr::LoadBinary(NiStream& kStream)
{
    NiPSEmitterCtlr::LoadBinary(kStream);
    m_spEmitterActiveInterpolator = (NiInterpolator*)kStream.ResolveLinkID();
}

void NiPSEmitParticlesCtlr::LinkObject(NiStream& kStream)
{
    NiPSEmitterCtlr::LinkObject(kStream);
}

bool NiPSEmitParticlesCtlr::RegisterStreamables(NiStream& kStream)
{
    if (!NiPSEmitterCtlr::RegisterStreamables(kStream))
        return false;
    if (m_spEmitterActiveInterpolator)
        m_spEmitterActiveInterpolator->RegisterStreamables(kStream);
    return true;
}

void NiPSEmitParticlesCtlr::SaveBinary(NiStream& kStream)
{
    NiPSEmitterCtlr::SaveBinary(kStream);
    kStream.SaveLinkID(m_spEmitterActiveInterpolator);
}
