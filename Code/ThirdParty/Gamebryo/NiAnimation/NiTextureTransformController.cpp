typedef unsigned long size_t;
extern "C" {
typedef int BOOL;
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
}

#ifndef NULL
#define NULL 0
#endif

typedef unsigned char NiBool;
typedef unsigned short NiUInt16;
typedef unsigned int NiUInt32;

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* NiMalloc(size_t stSizeInBytes, const NiMemHint& kHint = NiMemHint(0));
void NiFree(void* pvMem);
#define NiAlloc(T, count) ((T*)NiMalloc(sizeof(T) * (count)))

int NiSprintf(char* pcDest, size_t stDestSize, const char* pcFormat, ...);

class NiMemObject {
public:
    static void* operator new(size_t stSize, NiMemHint kHint);
    static void* operator new[](size_t stSize, NiMemHint kHint);
    static void operator delete(void*, NiMemHint) {}
    static void operator delete[](void*, NiMemHint) {}
    static void operator delete(void* pvMem, size_t stElementSize);
    static void operator delete[](void* pvMem, size_t stElementSize);
    inline static void* operator new(size_t, void* p) { return p; }
    inline static void operator delete(void*, void*) {}
};

#define NiNew new(NiMemHint(0))
#define NiDelete delete

static inline unsigned int NiAtomicIncrement(unsigned int& uiValue)
{
    bool bEnabled = (OSDisableInterrupts() != 0);
    unsigned int uiRet = ++uiValue;
    OSRestoreInterrupts(bEnabled);
    return uiRet;
}

template <class T>
class NiPointer {
public:
    inline NiPointer(T* pObject = 0) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    inline ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    inline operator T*() const { return m_pObject; }
    inline T* operator->() const { return m_pObject; }
protected:
    T* m_pObject;
};

class NiBinaryStream;
void NiBinaryStreamLoad(NiBinaryStream* pkIstr, void* pvBuffer, unsigned int uiNumEls,
    unsigned int uiElSize);
void NiBinaryStreamLoadEnum(NiBinaryStream* pkIstr, void* pvValue);
void NiBinaryStreamSave(NiBinaryStream* pkOstr, const void* pvBuffer, unsigned int uiNumEls,
    unsigned int uiElSize);
void NiBinaryStreamSaveEnum(NiBinaryStream* pkOstr, int iValue);

class NiStream {
public:
    unsigned char m_pad[0x18];
    unsigned int m_uiNifFileVersion;
    unsigned char m_pad2[0x46C];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;

    inline unsigned int GetFileVersion() const { return m_uiNifFileVersion; }
    static inline unsigned int GetVersion(unsigned int uiMajor, unsigned int uiMinor,
        unsigned int uiPatch, unsigned int uiInternal)
    {
        return (uiMajor << 24) | (uiMinor << 16) | (uiPatch << 8) | uiInternal;
    }
    inline NiBinaryStream& Istr() { return *m_pkIstr; }
    inline NiBinaryStream& Ostr() { return *m_pkOstr; }
};

template <class T>
void NiStreamLoadBinary(NiStream& kStream, T& value);

template <class T>
void NiStreamLoadEnum(NiStream& kStream, T& value)
{
    NiBinaryStreamLoadEnum(&kStream.Istr(), &value);
}

template <class T>
void NiStreamSaveBinary(NiStream& kStream, const T& value);

template <class T>
void NiStreamSaveEnum(NiStream& kStream, const T& value);

class NiRTTI;
class NiCloningProcess;
class NiObjectNET;
class NiObjectGroup;
class NiViewerStringsArray;
class NiFixedString { public: const char* m_kHandle; };
class NiExtraData;
class NiPoint2 {
public:
    float x, y;
    inline NiPoint2() {}
    inline NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    inline bool operator!=(const NiPoint2& pt) const
    {
        return (x != pt.x) || (y != pt.y);
    }
};

class NiMatrix3 {
public:
    float m_pEntry[3][3];
};

class NiTextureTransform : public NiMemObject {
public:
    enum TransformMethod {
        MAYA_DEPRECATED_TRANSFORM = 0,
        MAX_TRANSFORM,
        MAYA_TRANSFORM
    };

    NiTextureTransform(const NiPoint2& kTranslate, float fRotate,
        const NiPoint2& kScale, const NiPoint2& kCenter,
        TransformMethod eMethod);

    inline NiPoint2 GetTranslate() const { return m_kTranslate; }
    inline void SetTranslate(const NiPoint2& kTranslate)
    {
        m_bMatrixDirty = m_bMatrixDirty || (m_kTranslate != kTranslate);
        m_kTranslate = kTranslate;
    }
    inline float GetRotate() const { return m_fRotate; }
    inline void SetRotate(float fRotate)
    {
        m_bMatrixDirty = m_bMatrixDirty || (m_fRotate != fRotate);
        m_fRotate = fRotate;
    }
    inline NiPoint2 GetScale() const { return m_kScale; }
    inline void SetScale(const NiPoint2& kScale)
    {
        m_bMatrixDirty = m_bMatrixDirty || (m_kScale != kScale);
        m_kScale = kScale;
    }

protected:
    NiPoint2 m_kTranslate;
    float m_fRotate;
    NiPoint2 m_kScale;
    NiPoint2 m_kCenter;
    mutable bool m_bMatrixDirty;
    mutable NiMatrix3 m_kMatrix;
    TransformMethod m_eMethod;
};

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    inline unsigned int GetRefCount() const { return m_uiRefCount; }
    inline void IncRefCount() { NiAtomicIncrement(m_uiRefCount); }
    void DecRefCount();
protected:
    unsigned int m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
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

class NiObjectNET : public NiObject {
protected:
    NiFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    NiExtraData** m_ppkExtra;
    unsigned short m_usExtraDataSize;
    unsigned short m_usMaxSize;
};

class NiProperty : public NiObjectNET {};

template <class T>
class NiTPrimitiveArray : public NiMemObject {
public:
    virtual ~NiTPrimitiveArray();
    inline unsigned int GetSize() const { return m_usSize; }
    inline const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiTexture : public NiObjectNET {};

class NiTexturingProperty : public NiProperty {
public:
    enum MapEnum {
        BASE_INDEX,
        DARK_INDEX,
        DETAIL_INDEX,
        GLOSS_INDEX,
        GLOW_INDEX,
        BUMP_INDEX,
        NORMAL_INDEX,
        PARALLAX_INDEX,
        DECAL_BASE,
        SHADER_BASE,
        INDEX_MAX
    };

    class Map : public NiMemObject {
    public:
        virtual ~Map();
        inline NiTextureTransform* GetTextureTransform() { return m_pkTextureTransform; }
        inline void SetTextureTransform(NiTextureTransform* pkTextureTransform)
        {
            m_pkTextureTransform = pkTextureTransform;
        }
    protected:
        unsigned short m_uFlags;
        unsigned short m_usMaxAnisotropy;
        NiPointer<NiTexture> m_spTexture;
        unsigned int m_uiMapPad;
        NiTextureTransform* m_pkTextureTransform;
    };

    class ShaderMap : public Map {};

    typedef NiTPrimitiveArray<Map*> NiMapArray;
    typedef NiTPrimitiveArray<ShaderMap*> NiShaderMapArray;

    inline const NiMapArray& GetMaps() const { return m_kMaps; }
    inline unsigned int GetShaderArrayCount() const
    {
        if (!m_pkShaderMaps)
            return 0;
        return m_pkShaderMaps->GetSize();
    }
    inline ShaderMap* GetShaderMap(unsigned int uiIndex)
    {
        if (!m_pkShaderMaps || (uiIndex >= m_pkShaderMaps->GetSize()))
            return 0;
        return m_pkShaderMaps->GetAt(uiIndex);
    }

protected:
    unsigned short m_uFlags;
    NiMapArray m_kMaps;
    NiShaderMapArray* m_pkShaderMaps;
};

class NiColorA;
class NiPoint3;
class NiQuaternion;
class NiQuatTransform;
class NiEvaluator;
class NiEvaluatorSPData;
class NiControllerSequence;
class NiBlendInterpolator;

class NiInterpolator : public NiObject {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
    virtual bool IsBoolValueSupported() const;
    virtual bool IsFloatValueSupported() const;
    virtual bool IsQuaternionValueSupported() const;
    virtual bool IsPoint3ValueSupported() const;
    virtual bool IsColorAValueSupported() const;
    virtual bool IsTransformValueSupported() const;
    virtual void Collapse();
    virtual void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const;
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiInterpolator* GetSequenceInterpolator(float fStartTime, float fEndTime);
    virtual bool AlwaysUpdate() const;
protected:
    float m_fLastTime;
};

class NiTimeController : public NiObject {
public:
    enum {
        ACTIVE_MASK = 0x0008,
        MANAGERCONTROLLED_MASK = 0x0020,
        COMPUTESCALEDTIME_MASK = 0x0040,
        FORCEUDPATE_MASK = 0x0080
    };

    inline bool GetBit(unsigned short uMask) const { return (m_uFlags & uMask) != 0; }
    inline void SetBit(bool bVal, unsigned short uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    inline bool GetActive() const { return GetBit(ACTIVE_MASK); }
    inline bool GetForceUpdate() const { return GetBit(FORCEUDPATE_MASK); }
    inline void SetForceUpdate(bool bForceUpdate) { SetBit(bForceUpdate, FORCEUDPATE_MASK); }
    inline bool GetComputeScaledTime() const { return GetBit(COMPUTESCALEDTIME_MASK); }
    inline bool GetManagerControlledBit() const { return GetBit(MANAGERCONTROLLED_MASK); }
    inline bool DontDoUpdate(float fTime)
    {
        if (!GetActive() || (m_fLastTime == fTime && !GetForceUpdate()))
            return true;

        if (GetComputeScaledTime())
        {
            float fScaledTime = ComputeScaledTime(fTime);
            if (m_fScaledTime == fScaledTime && !GetForceUpdate())
                return true;

            m_fScaledTime = fScaledTime;
        }

        SetForceUpdate(false);
        return false;
    }

    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(float fTime) = 0;
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual bool IsTransformController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual void ResetModifierData();

protected:
    virtual bool TargetIsRequiredType() const = 0;

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiInterpController : public NiTimeController {
public:
    inline bool GetManagerControlled() const { return GetManagerControlledBit(); }
    virtual unsigned short GetInterpolatorCount() const = 0;
    virtual const char* GetInterpolatorID(unsigned short usIndex = 0) = 0;
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const = 0;
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const = 0;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex = 0) = 0;
    virtual void ResetTimeExtrema();
    virtual const char* GetCtlrID();
    virtual bool UpdateValue(float fTime, bool bBool, unsigned short usIndex = 0);
    virtual bool UpdateValue(float fTime, float fFloat, unsigned short usIndex = 0);
    virtual bool UpdateValue(float fTime, const NiColorA& kColor, unsigned short usIndex = 0);
    virtual bool UpdateValue(float fTime, const NiPoint3& kPoint3, unsigned short usIndex = 0);
    virtual bool UpdateValue(float fTime, const NiQuaternion& kRot, unsigned short usIndex = 0);
    virtual bool UpdateValue(float fTime, NiControllerSequence*, NiEvaluator*, NiEvaluatorSPData**, unsigned short usIndex = 0);
    virtual NiEvaluator* CreatePoseEvaluator(unsigned short usIndex = 0) = 0;
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex = 0) = 0;
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex = 0) = 0;
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex = 0, bool bManagerControlled = false, float fWeightThreshold = 0.0f, unsigned char ucArraySize = 2) const = 0;
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime) = 0;
};

class NiSingleInterpController : public NiInterpController {
public:
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char* GetInterpolatorID(unsigned short usIndex = 0);
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const;
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex = 0) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex = 0);
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
protected:
    ~NiSingleInterpController();
    virtual bool TargetIsRequiredType() const;
    void CopyMembers(NiSingleInterpController* pkDest, NiCloningProcess& kCloning);
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const = 0;
    NiPointer<NiInterpolator> m_spInterpolator;
};

class NiFloatInterpController : public NiSingleInterpController {
public:
    virtual NiEvaluator* CreatePoseEvaluator(unsigned short usIndex = 0);
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex = 0);
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex = 0);
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex = 0, bool bManagerControlled = false, float fWeightThreshold = 0.0f, unsigned char ucArraySize = 2) const;
protected:
    NiFloatInterpController();
    inline ~NiFloatInterpController() {}
    void CopyMembers(NiFloatInterpController* pkDest, NiCloningProcess& kCloning);
    void LoadBinary(NiStream& kStream);
    void LinkObject(NiStream& kStream);
    bool RegisterStreamables(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, unsigned short usIndex) const;
    virtual void GetTargetFloatValue(float& fValue) = 0;
};

class NiTextureTransformController : public NiFloatInterpController {
public:
    enum TransformMember {
        TT_TRANSLATE_U = 0,
        TT_TRANSLATE_V,
        TT_ROTATE,
        TT_SCALE_U,
        TT_SCALE_V
    };

    NiTextureTransformController(NiTexturingProperty* pkTarget = 0,
        NiTexturingProperty::Map* pkMap = 0,
        TransformMember eMember = TT_TRANSLATE_U);
    virtual ~NiTextureTransformController();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Update(float fTime);
    virtual bool UpdateValue(float fTime, float fFloat, unsigned short usIndex = 0);
    bool SetMap(NiTexturingProperty::Map* pkMap, NiTexturingProperty* pkTarget = 0);
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual const char* GetCtlrID();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static NiObject* CreateObject(const char** pcArguments = 0, unsigned int uiArgCount = 0);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);

protected:
    void CopyMembers(NiTextureTransformController* pkDest, NiCloningProcess& kCloning);
    inline bool SetInternalMap()
    {
        if (m_pkMap)
            return true;
        if (m_pkTarget == NULL)
            return false;
        if (m_bShaderMap)
            m_pkMap = ((NiTexturingProperty*)m_pkTarget)->GetShaderMap(m_uiMapIndex);
        else
            m_pkMap = ((NiTexturingProperty*)m_pkTarget)->GetMaps().GetAt(m_uiMapIndex);
        if (m_pkMap == NULL)
            return false;
        return true;
    }
    virtual bool InterpTargetIsCorrectType(NiObjectNET* pkTarget) const;
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, unsigned short usIndex) const;
    virtual void GetTargetFloatValue(float& fValue);
    void ResetCtlrID();

    unsigned int m_uiLastIdx;
    NiTexturingProperty::Map* m_pkMap;
    bool m_bShaderMap;
    unsigned int m_uiMapIndex;
    TransformMember m_eMember;
    char* m_pcCtlrID;
};

NiTextureTransformController::NiTextureTransformController(
    NiTexturingProperty* pkTarget, NiTexturingProperty::Map* pkMap,
    TransformMember eMember) :
    m_eMember(eMember), m_pcCtlrID(NULL)
{
    m_uiLastIdx = 0;
    m_bShaderMap = false;
    m_uiMapIndex = 0;

    SetTarget(pkTarget);
    SetMap(pkMap);
}

NiTextureTransformController::~NiTextureTransformController()
{
    ResetCtlrID();
}

bool NiTextureTransformController::SetMap(
    NiTexturingProperty::Map* pkMap, NiTexturingProperty* pkTarget)
{
    m_pkMap = pkMap;

    if (pkMap == NULL)
    {
        ResetCtlrID();
        return true;
    }

    if ((pkTarget == NULL) && (m_pkTarget == NULL))
    {
        return false;
    }

    if (m_pkTarget == NULL)
    {
        SetTarget(pkTarget);
    }

    unsigned int uiIndex;
    NiTexturingProperty* pkTexture = (NiTexturingProperty*)m_pkTarget;
    const NiTexturingProperty::NiMapArray& kMaps = pkTexture->GetMaps();

    for (uiIndex = 0; uiIndex < kMaps.GetSize(); uiIndex++)
    {
        if (kMaps.GetAt(uiIndex) == pkMap)
        {
            m_bShaderMap = false;
            m_uiMapIndex = uiIndex;
            ResetCtlrID();
            SetInternalMap();
            return true;
        }
    }

    for (uiIndex = 0; uiIndex < pkTexture->GetShaderArrayCount(); uiIndex++)
    {
        if (pkTexture->GetShaderMap(uiIndex) == pkMap)
        {
            m_bShaderMap = true;
            m_uiMapIndex = uiIndex;
            ResetCtlrID();
            SetInternalMap();
            return true;
        }
    }

    return false;
}

void NiTextureTransformController::Update(float fTime)
{
    if (GetManagerControlled())
    {
        return;
    }

    if (DontDoUpdate(fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, fValue))
        {
            UpdateValue(fTime, fValue, 0);
        }
    }
}

bool NiTextureTransformController::UpdateValue(float, float fFloat,
    unsigned short)
{
    if (!SetInternalMap())
    {
        return true;
    }

    NiTextureTransform* pkTransform = m_pkMap->GetTextureTransform();

    if (pkTransform == NULL)
    {
        pkTransform = NiNew NiTextureTransform(NiPoint2(0.0f, 0.0f),
            0.0f, NiPoint2(1.0f, 1.0f), NiPoint2(0.5f, 0.5f),
            NiTextureTransform::MAYA_TRANSFORM);
        m_pkMap->SetTextureTransform(pkTransform);
    }

    NiPoint2 kPoint;

    switch (m_eMember)
    {
    case TT_TRANSLATE_U:
        kPoint = pkTransform->GetTranslate();
        kPoint.x = fFloat;
        pkTransform->SetTranslate(kPoint);
        break;
    case TT_TRANSLATE_V:
        kPoint = pkTransform->GetTranslate();
        kPoint.y = fFloat;
        pkTransform->SetTranslate(kPoint);
        break;
    case TT_ROTATE:
        pkTransform->SetRotate(fFloat);
        break;
    case TT_SCALE_U:
        kPoint = pkTransform->GetScale();
        kPoint.x = fFloat;
        pkTransform->SetScale(kPoint);
        break;
    case TT_SCALE_V:
        kPoint = pkTransform->GetScale();
        kPoint.y = fFloat;
        pkTransform->SetScale(kPoint);
        break;
    }

    return true;
}

void NiTextureTransformController::GetTargetFloatValue(float& fValue)
{
    if (!SetInternalMap())
    {
        return;
    }

    NiTextureTransform* pkTransform = m_pkMap->GetTextureTransform();

    if (pkTransform == NULL)
    {
        fValue = 0.0f;
        return;
    }

    NiPoint2 kPoint;

    switch (m_eMember)
    {
    case TT_TRANSLATE_U:
        kPoint = pkTransform->GetTranslate();
        fValue = kPoint.x;
        break;
    case TT_TRANSLATE_V:
        kPoint = pkTransform->GetTranslate();
        fValue = kPoint.y;
        break;
    case TT_ROTATE:
        fValue = pkTransform->GetRotate();
        break;
    case TT_SCALE_U:
        kPoint = pkTransform->GetScale();
        fValue = kPoint.x;
        break;
    case TT_SCALE_V:
        kPoint = pkTransform->GetScale();
        fValue = kPoint.y;
        break;
    }
}

const char* NiTextureTransformController::GetCtlrID()
{
    if (m_pcCtlrID)
        return m_pcCtlrID;

    m_pcCtlrID = NiAlloc(char, 50);
    switch (m_eMember)
    {
    case TT_TRANSLATE_U:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_TRANSLATE_U", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_TRANSLATE_V:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_TRANSLATE_V", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_ROTATE:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_ROTATE", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_SCALE_U:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_SCALE_U", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    case TT_SCALE_V:
        NiSprintf(m_pcCtlrID, 50, "%d-%d-TT_SCALE_V", (int)m_bShaderMap,
            m_uiMapIndex);
        break;
    }
    return m_pcCtlrID;
}

void NiTextureTransformController::ResetCtlrID()
{
    NiFree(m_pcCtlrID);
    m_pcCtlrID = NULL;
}

void NiTextureTransformController::SetTarget(NiObjectNET* pkTarget)
{
    if (m_pkTarget != pkTarget)
    {
        m_pkMap = NULL;
    }

    NiTimeController::SetTarget(pkTarget);
}

NiObject* NiTextureTransformController::CreateClone(NiCloningProcess& kCloning)
{
    NiTextureTransformController* pkObject = NiNew NiTextureTransformController;
    CopyMembers(pkObject, kCloning);
    return pkObject;
}

void NiTextureTransformController::CopyMembers(
    NiTextureTransformController* pkDest,
    NiCloningProcess& kCloning)
{
    NiFloatInterpController::CopyMembers(pkDest, kCloning);

    pkDest->m_uiLastIdx = m_uiLastIdx;
    pkDest->m_bShaderMap = m_bShaderMap;
    pkDest->m_uiMapIndex = m_uiMapIndex;
    pkDest->m_eMember = m_eMember;
}

NiObject* NiTextureTransformController::CreateObject(const char** pcArguments,
    unsigned int uiArgCount)
{
    NiTextureTransformController* pkObject = NULL;
    if (uiArgCount == 2 && pcArguments != NULL && *(int*)pcArguments[0] == -1)
    {
        pkObject = (NiTextureTransformController*)pcArguments[1];
        unsigned int uiRefCount = pkObject->GetRefCount();
        pkObject->~NiTextureTransformController();
        new (pkObject) NiTextureTransformController;
        for (unsigned int i = 0; i < uiRefCount; i++)
            pkObject->IncRefCount();
    }
    if (!pkObject)
        pkObject = NiNew NiTextureTransformController;
    return pkObject;
}

void NiTextureTransformController::LoadBinary(NiStream& kStream)
{
    NiFloatInterpController::LoadBinary(kStream);

    NiBool kTemp;
    NiStreamLoadBinary(kStream, kTemp);
    m_bShaderMap = (kTemp != 0);

    NiStreamLoadBinary(kStream, m_uiMapIndex);

    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 2, 0, 5))
    {
        if (m_uiMapIndex >= NiTexturingProperty::NORMAL_INDEX)
            m_uiMapIndex += 2;
    }

    NiStreamLoadEnum(kStream, m_eMember);
}

void NiTextureTransformController::LinkObject(NiStream& kStream)
{
    NiFloatInterpController::LinkObject(kStream);
}

bool NiTextureTransformController::RegisterStreamables(NiStream& kStream)
{
    if (!NiFloatInterpController::RegisterStreamables(kStream))
        return false;

    return true;
}

void NiTextureTransformController::SaveBinary(NiStream& kStream)
{
    NiFloatInterpController::SaveBinary(kStream);

    NiBool kTemp = m_bShaderMap;

    NiStreamSaveBinary(kStream, kTemp);
    NiStreamSaveBinary(kStream, m_uiMapIndex);
    NiStreamSaveEnum(kStream, m_eMember);
}
