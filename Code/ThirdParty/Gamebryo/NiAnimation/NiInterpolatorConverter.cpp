typedef unsigned long size_t;
typedef unsigned int NiUInt32;
typedef unsigned short NiUInt16;
typedef signed char NiInt8;

#ifndef NULL
#define NULL 0
#endif

#ifndef NI_INFINITY
#define NI_INFINITY 3.4028234663852886e+38f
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
    inline static void* operator new(size_t, void* p) { return p; }
    inline static void operator delete(void*, void*) {}
};

#define NiNew new(NiMemHint(0))

class NiRTTI : public NiMemObject {
public:
    inline const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }
protected:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

template <class T>
class NiPointer {
public:
    inline operator T*() const { return m_pObject; }
    inline T* operator->() const { return m_pObject; }
protected:
    T* m_pObject;
};

class NiFixedString {
public:
    const char* m_kHandle;
};

class NiColorA {
public:
    float r, g, b, a;
    inline NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f)
        : r(fR), g(fG), b(fB), a(fA) {}
};

class NiPoint3 {
public:
    float x, y, z;
    inline NiPoint3() {}
    inline NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    static const NiPoint3 ZERO;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    inline NiQuaternion() {}
    inline float GetX() const { return m_fX; }
    static const NiQuaternion IDENTITY;
};

class NiQuatTransform : public NiMemObject {
public:
    inline NiQuatTransform()
        : m_kTranslate(INVALID_TRANSLATE), m_kRotate(INVALID_ROTATE), m_fScale(INVALID_SCALE) {}
    inline const NiPoint3& GetTranslate() const { return m_kTranslate; }
    inline const NiQuaternion& GetRotate() const { return m_kRotate; }
    inline float GetScale() const { return m_fScale; }
    inline bool IsTranslateValid() const { return m_kTranslate.x != -NI_INFINITY; }
    inline bool IsRotateValid() const { return m_kRotate.GetX() != -NI_INFINITY; }
    inline bool IsScaleValid() const { return m_fScale != -NI_INFINITY; }
protected:
    static const NiPoint3 INVALID_TRANSLATE;
    static const NiQuaternion INVALID_ROTATE;
    static const float INVALID_SCALE;
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};

class NiCloningProcess;
class NiStream;
class NiViewerStringsArray;
class NiObjectGroup;
class NiObjectNET;

class NiRefObject : public NiMemObject {
public:
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
    NiUInt32 m_uiRefCount;
};

class NiObject : public NiRefObject {
public:
    static const NiRTTI ms_RTTI;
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

    inline bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
            {
                return true;
            }
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }

    static inline NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
        {
            return NULL;
        }
        return pkObject->DynamicCast(pkRTTI);
    }

    inline NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        return (IsKindOf(pkRTTI) ? (NiObject*)this : 0);
    }
};

#define NiDynamicCast(classname, pkObject) \
    ((classname*)classname::DynamicCast(&classname::ms_RTTI, pkObject))

class NiColorData;
class NiBoolData;
class NiFloatData;
class NiPosData;
class NiRotData;
class NiTransformData;
class NiBSplineBasisData;

class NiBSplineData : public NiObject {
public:
    typedef unsigned int Handle;
    enum {
        INVALID_HANDLE = 0xFFFF
    };
};

// ---------------- Interpolators ----------------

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

class NiKeyBasedInterpolator : public NiInterpolator {
public:
    virtual unsigned short GetKeyChannelCount() const = 0;
    virtual unsigned int GetKeyCount(unsigned short usChannel) const = 0;
    virtual int GetKeyType(unsigned short usChannel) const = 0;
    virtual int GetKeyContent(unsigned short usChannel) const = 0;
    virtual void* GetKeyArray(unsigned short usChannel) const = 0;
    virtual unsigned char GetKeyStride(unsigned short usChannel) const = 0;
    virtual bool GetChannelPosed(unsigned short usChannel) const = 0;
};

class NiColorInterpolator : public NiKeyBasedInterpolator {
public:
    static const NiRTTI ms_RTTI;
    inline NiColorData* GetColorData() const { return m_spColorData; }
protected:
    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

class NiBoolInterpolator : public NiKeyBasedInterpolator {
public:
    static const NiRTTI ms_RTTI;
    inline NiBoolData* GetBoolData() const { return m_spBoolData; }
protected:
    unsigned char m_bBoolValue;
    NiPointer<NiBoolData> m_spBoolData;
    unsigned int m_uiLastIdx;
};

class NiBoolTimelineInterpolator : public NiBoolInterpolator {
public:
    static const NiRTTI ms_RTTI;
};

class NiFloatInterpolator : public NiKeyBasedInterpolator {
public:
    static const NiRTTI ms_RTTI;
    inline NiFloatData* GetFloatData() const { return m_spFloatData; }
protected:
    float m_fFloatValue;
    NiPointer<NiFloatData> m_spFloatData;
    unsigned int m_uiLastIdx;
};

class NiPoint3Interpolator : public NiKeyBasedInterpolator {
public:
    static const NiRTTI ms_RTTI;
    inline NiPosData* GetPoint3Data() const { return m_spPoint3Data; }
protected:
    NiPoint3 m_kPoint3Value;
    NiPointer<NiPosData> m_spPoint3Data;
    unsigned int m_uiLastIdx;
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator {
public:
    static const NiRTTI ms_RTTI;
    inline NiRotData* GetQuaternionData() const { return m_spQuaternionData; }
protected:
    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

class NiBSplineInterpolator : public NiInterpolator {
public:
    virtual unsigned short GetChannelCount() const = 0;
    virtual unsigned int GetControlPointCount(unsigned short usChannel) const;
    virtual unsigned int GetDimension(unsigned short usChannel) const = 0;
    virtual unsigned int GetDegree(unsigned short usChannel) const = 0;
    virtual bool GetChannelPosed(unsigned short usChannel) const = 0;
    virtual bool UsesCompressedControlPoints() const;
    virtual unsigned int GetAllocatedSize(unsigned short usChannel) const;
    NiBSplineData* GetData() const;
    NiBSplineBasisData* GetBasisData() const;
    virtual NiBSplineData::Handle GetControlHandle(unsigned short usChannel) const = 0;
    virtual void SetControlHandle(NiBSplineData::Handle kControlHandle, unsigned short usChannel) = 0;
protected:
    float m_fStartTime;
    float m_fEndTime;
    NiPointer<NiBSplineData> m_spData;
    NiPointer<NiBSplineBasisData> m_spBasisData;
};

class NiBSplineColorInterpolator : public NiBSplineInterpolator {
public:
    static const NiRTTI ms_RTTI;
protected:
    NiColorA m_kColorAValue;
    NiBSplineData::Handle m_kColorACPHandle;
};

class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator {
public:
    static const NiRTTI ms_RTTI;
    float GetOffset(unsigned short usChannel) const;
    float GetHalfRange(unsigned short usChannel) const;
};

class NiBSplineFloatInterpolator : public NiBSplineInterpolator {
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fFloatValue;
    NiBSplineData::Handle m_kFloatCPHandle;
};

class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator {
public:
    static const NiRTTI ms_RTTI;
    float GetOffset(unsigned short usChannel) const;
    float GetHalfRange(unsigned short usChannel) const;
};

class NiBSplinePoint3Interpolator : public NiBSplineInterpolator {
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPoint3 m_kPoint3Value;
    NiBSplineData::Handle m_kPoint3CPHandle;
};

class NiBSplineCompPoint3Interpolator : public NiBSplinePoint3Interpolator {
public:
    static const NiRTTI ms_RTTI;
    float GetOffset(unsigned short usChannel) const;
    float GetHalfRange(unsigned short usChannel) const;
};

class NiBSplineTransformInterpolator : public NiBSplineInterpolator {
public:
    static const NiRTTI ms_RTTI;
};

class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator {
public:
    static const NiRTTI ms_RTTI;
    float GetOffset(unsigned short usChannel) const;
    float GetHalfRange(unsigned short usChannel) const;
};

class NiTransformInterpolator : public NiKeyBasedInterpolator {
public:
    static const NiRTTI ms_RTTI;
};

class NiLookAtInterpolator : public NiInterpolator {
public:
    static const NiRTTI ms_RTTI;
};

class NiPathInterpolator : public NiKeyBasedInterpolator {
public:
    static const NiRTTI ms_RTTI;
};

// ---------------- Evaluators ----------------

class NiEvaluator : public NiObject {
public:
    virtual void Collapse();
    virtual bool GetChannelPosedValue(unsigned int uiChannel, void* pvResult) const;
    virtual bool UpdateChannel(float fTime, unsigned int uiChannel, void* pkEvalSPData, void* pvResult) const;
    virtual bool GetChannelScratchPadInfo(unsigned int uiChannel, bool bForceAlwaysUpdate, void* pkAVObjectPalette, unsigned int& uiFillSize, bool& bSharedFillData, void* pkBasisData, unsigned char& ucEvalType) const;
    virtual bool InitChannelScratchPadData(unsigned int uiChannel, void* pkEvalSPData, void* pkBSplineBasisData, bool bInitSharedData, void* pkAVObjectPalette, void* pkInitData) const;
    virtual void ShutdownChannelScratchPadData(unsigned int uiChannel, void* pkEvalSPData) const;
    virtual void GetActiveTimeRange(float& fBeginKeyTime, float& fEndKeyTime) const;
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual NiEvaluator* GetSequenceEvaluator(float fStartTime, float fEndTime);
protected:
    NiFixedString m_kIDTag[5];
    unsigned short m_usSmallHashTableValue;
    unsigned short m_usLargeHashTableValue;
    NiInt8 m_aiEvalChannelTypes[4];
};

class NiBSplineEvaluator : public NiEvaluator {
public:
    virtual unsigned short GetChannelCount() const;
    virtual unsigned int GetDimension(unsigned short usChannel) const;
    virtual unsigned int GetDegree(unsigned short usChannel) const;
    virtual unsigned int GetControlPointCount(unsigned short usChannel) const;
    virtual bool UsesCompressedControlPoints() const;
    virtual unsigned int GetAllocatedSize(unsigned short usChannel) const;
    virtual NiBSplineData::Handle GetControlHandle(unsigned short usChannel) const;
    virtual void SetControlHandle(NiBSplineData::Handle kControlHandle, unsigned short usChannel);
    void SetData(NiBSplineData* pkData, NiBSplineBasisData* pkBasisData);
    void SetTimeRange(float fStart, float fEnd);
protected:
    float m_fStartTime;
    float m_fEndTime;
    NiPointer<NiBSplineData> m_spData;
    NiPointer<NiBSplineBasisData> m_spBasisData;
};

class NiBSplineColorEvaluator : public NiBSplineEvaluator {
public:
    NiBSplineColorEvaluator();
protected:
    NiBSplineData::Handle m_kColorACPHandle;
};

class NiBSplineCompColorEvaluator : public NiBSplineColorEvaluator {
public:
    NiBSplineCompColorEvaluator();
    void SetOffset(float fOffset, unsigned short usChannel);
    void SetHalfRange(float fHalfRange, unsigned short usChannel);
protected:
    float m_afCompScalars[2];
};

class NiConstColorEvaluator : public NiEvaluator {
public:
    NiConstColorEvaluator(const NiColorA& kPoseValue);
protected:
    NiColorA m_kColorValue;
};

class NiColorEvaluator : public NiEvaluator {
public:
    NiColorEvaluator(NiColorData* pkColorData);
protected:
    NiPointer<NiColorData> m_spColorData;
};

class NiConstBoolEvaluator : public NiEvaluator {
public:
    NiConstBoolEvaluator(float fPoseValue);
protected:
    float m_fBoolValue;
};

class NiBoolEvaluator : public NiEvaluator {
public:
    NiBoolEvaluator(NiBoolData* pkBoolData);
protected:
    NiPointer<NiBoolData> m_spBoolData;
};

class NiBoolTimelineEvaluator : public NiBoolEvaluator {
public:
    NiBoolTimelineEvaluator(NiBoolData* pkBoolData);
};

class NiBSplineFloatEvaluator : public NiBSplineEvaluator {
public:
    NiBSplineFloatEvaluator(NiBSplineData* pkData, NiBSplineData::Handle kFloatCPHandle, NiBSplineBasisData* pkBasisData);
protected:
    NiBSplineData::Handle m_kFloatCPHandle;
};

class NiBSplineCompFloatEvaluator : public NiBSplineFloatEvaluator {
public:
    NiBSplineCompFloatEvaluator(NiBSplineData* pkData, NiBSplineData::Handle kFloatCPHandle, NiBSplineBasisData* pkBasisData);
    void SetOffset(float fOffset, unsigned short usChannel);
    void SetHalfRange(float fHalfRange, unsigned short usChannel);
protected:
    float m_afCompScalars[2];
};

class NiConstFloatEvaluator : public NiEvaluator {
public:
    NiConstFloatEvaluator(float fPoseValue);
protected:
    float m_fFloatValue;
};

class NiFloatEvaluator : public NiEvaluator {
public:
    NiFloatEvaluator(NiFloatData* pkFloatData);
protected:
    NiPointer<NiFloatData> m_spFloatData;
};

class NiBSplinePoint3Evaluator : public NiBSplineEvaluator {
public:
    NiBSplinePoint3Evaluator();
protected:
    NiBSplineData::Handle m_kPoint3CPHandle;
};

class NiBSplineCompPoint3Evaluator : public NiBSplinePoint3Evaluator {
public:
    NiBSplineCompPoint3Evaluator();
    void SetOffset(float fOffset, unsigned short usChannel);
    void SetHalfRange(float fHalfRange, unsigned short usChannel);
protected:
    float m_afCompScalars[2];
};

class NiConstPoint3Evaluator : public NiEvaluator {
public:
    NiConstPoint3Evaluator(const NiPoint3& kPoseValue);
protected:
    NiPoint3 m_kPoint3Value;
};

class NiPoint3Evaluator : public NiEvaluator {
public:
    NiPoint3Evaluator(NiPosData* pkPosData);
protected:
    NiPointer<NiPosData> m_spPoint3Data;
};

class NiConstQuaternionEvaluator : public NiEvaluator {
public:
    NiConstQuaternionEvaluator(const NiQuaternion& kPoseValue);
protected:
    NiQuaternion m_kQuaternionValue;
};

class NiQuaternionEvaluator : public NiEvaluator {
public:
    NiQuaternionEvaluator(NiRotData* pkRotData);
protected:
    NiPointer<NiRotData> m_spQuaternionData;
};

class NiConstTransformEvaluator : public NiEvaluator {
public:
    NiConstTransformEvaluator(const NiQuatTransform& kPoseValue);
protected:
    NiQuatTransform m_kTransformValue;
};

class NiBSplineTransformEvaluator : public NiBSplineEvaluator {
public:
    NiBSplineTransformEvaluator();
    void SetPoseTranslate(const NiPoint3& kTranslate);
    void SetPoseRotate(const NiQuaternion& kRotate);
    void SetPoseScale(float fScale);
protected:
    NiQuatTransform m_kTransformValue;
    NiBSplineData::Handle m_kTransCPHandle;
    NiBSplineData::Handle m_kRotCPHandle;
    NiBSplineData::Handle m_kScaleCPHandle;
};

class NiBSplineCompTransformEvaluator : public NiBSplineTransformEvaluator {
public:
    NiBSplineCompTransformEvaluator();
    void SetOffset(float fOffset, unsigned short usChannel);
    void SetHalfRange(float fHalfRange, unsigned short usChannel);
protected:
    float m_afCompScalars[6];
};

// ---------------- NiInterpolatorConverter ----------------

class NiInterpolatorConverter {
public:
    static NiEvaluator* ConvertColorInterpolator(NiInterpolator* pkInterpolator);
    static NiEvaluator* ConvertBoolInterpolator(NiInterpolator* pkInterpolator);
    static NiEvaluator* ConvertFloatInterpolator(NiInterpolator* pkInterpolator);
    static NiEvaluator* ConvertPoint3Interpolator(NiInterpolator* pkInterpolator);
    static NiEvaluator* ConvertQuaternionInterpolator(NiInterpolator* pkInterpolator);
    static NiEvaluator* ConvertTransformInterpolator(NiInterpolator* pkInterpolator,
        const NiFixedString& kAVObjectName, bool bCollapseInterpolator);
    static NiEvaluator* ConvertBSplineCompTransformInterpolator(
        NiBSplineCompTransformInterpolator* pkBSCTInterp,
        const NiQuatTransform& kPosedValue);
    static NiEvaluator* ConvertBSplineTransformInterpolator(
        NiBSplineTransformInterpolator* pkBSTInterp,
        const NiQuatTransform& kPosedValue);

protected:
    static NiEvaluator* ConvertTransformInterpolator(
        NiTransformInterpolator* pkTInterp,
        const NiQuatTransform& kPosedValue);
    static NiEvaluator* ConvertLookAtInterpolator(
        NiLookAtInterpolator* pkLookAtInterp,
        const NiFixedString& kAVObjectName,
        bool bCollapseInterpolator);
    static NiEvaluator* ConvertPathInterpolator(
        NiPathInterpolator* pkPathInterp);
};

NiEvaluator* NiInterpolatorConverter::ConvertColorInterpolator(
    NiInterpolator* pkInterpolator)
{
    NiBSplineCompColorInterpolator* pkBSCCInterp =
        NiDynamicCast(NiBSplineCompColorInterpolator, pkInterpolator);
    if (pkBSCCInterp)
    {
        if (pkBSCCInterp->GetChannelPosed(0))
        {
            NiColorA kPosedValue;
            pkInterpolator->Update(0, NULL, kPosedValue);
            return NiNew NiConstColorEvaluator(kPosedValue);
        }

        NiBSplineCompColorEvaluator* pkBSCCEval =
            NiNew NiBSplineCompColorEvaluator();
        pkBSCCEval->SetData(pkBSCCInterp->GetData(),
            pkBSCCInterp->GetBasisData());
        float fStartTime;
        float fEndTime;
        pkBSCCInterp->GetActiveTimeRange(fStartTime, fEndTime);
        pkBSCCEval->SetTimeRange(fStartTime, fEndTime);
        pkBSCCEval->SetControlHandle(pkBSCCInterp->GetControlHandle(0), 0);
        pkBSCCEval->SetOffset(pkBSCCInterp->GetOffset(0), 0);
        pkBSCCEval->SetHalfRange(pkBSCCInterp->GetHalfRange(0), 0);

        return pkBSCCEval;
    }

    NiBSplineColorInterpolator* pkBSCInterp =
        NiDynamicCast(NiBSplineColorInterpolator, pkInterpolator);
    if (pkBSCInterp)
    {
        if (pkBSCInterp->GetChannelPosed(0))
        {
            NiColorA kPosedValue;
            pkInterpolator->Update(0, NULL, kPosedValue);
            return NiNew NiConstColorEvaluator(kPosedValue);
        }

        NiBSplineColorEvaluator* pkBSCEval = NiNew NiBSplineColorEvaluator();
        pkBSCEval->SetData(pkBSCInterp->GetData(),
            pkBSCInterp->GetBasisData());
        float fStartTime;
        float fEndTime;
        pkBSCInterp->GetActiveTimeRange(fStartTime, fEndTime);
        pkBSCEval->SetTimeRange(fStartTime, fEndTime);
        pkBSCEval->SetControlHandle(pkBSCInterp->GetControlHandle(0), 0);

        return pkBSCEval;
    }

    NiColorInterpolator* pkCInterp =
        NiDynamicCast(NiColorInterpolator, pkInterpolator);
    if (pkCInterp)
    {
        if (pkCInterp->GetChannelPosed(0))
        {
            NiColorA kPosedValue;
            pkInterpolator->Update(0, NULL, kPosedValue);
            return NiNew NiConstColorEvaluator(kPosedValue);
        }

        NiColorData* pkData = pkCInterp->GetColorData();
        if (pkData)
        {
            return NiNew NiColorEvaluator(pkData);
        }
    }

    return NULL;
}

NiEvaluator* NiInterpolatorConverter::ConvertBoolInterpolator(
    NiInterpolator* pkInterpolator)
{
    NiBoolTimelineInterpolator* pkBTInterp =
        NiDynamicCast(NiBoolTimelineInterpolator, pkInterpolator);
    if (pkBTInterp)
    {
        if (pkBTInterp->GetChannelPosed(0))
        {
            bool bValue;
            pkInterpolator->Update(0, NULL, bValue);
            float fValue = bValue ? 1.0f : 0.0f;
            return NiNew NiConstBoolEvaluator(fValue);
        }

        NiBoolData* pkData = pkBTInterp->GetBoolData();
        if (pkData)
        {
            return NiNew NiBoolTimelineEvaluator(pkData);
        }
    }

    NiBoolInterpolator* pkBInterp =
        NiDynamicCast(NiBoolInterpolator, pkInterpolator);
    if (pkBInterp)
    {
        if (pkBInterp->GetChannelPosed(0))
        {
            bool bValue;
            pkInterpolator->Update(0, NULL, bValue);
            float fValue = bValue ? 1.0f : 0.0f;
            return NiNew NiConstBoolEvaluator(fValue);
        }

        NiBoolData* pkData = pkBInterp->GetBoolData();
        if (pkData)
        {
            return NiNew NiBoolEvaluator(pkData);
        }
    }

    return NULL;
}

NiEvaluator* NiInterpolatorConverter::ConvertFloatInterpolator(
    NiInterpolator* pkInterpolator)
{
    NiBSplineCompFloatInterpolator* pkBSCFInterp =
        NiDynamicCast(NiBSplineCompFloatInterpolator, pkInterpolator);
    if (pkBSCFInterp)
    {
        if (pkBSCFInterp->GetChannelPosed(0))
        {
            float fValue;
            pkInterpolator->Update(0, NULL, fValue);
            return NiNew NiConstFloatEvaluator(fValue);
        }

        NiUInt32 uiCount = pkBSCFInterp->GetControlPointCount(0);
        if (uiCount > 0)
        {
            NiBSplineCompFloatEvaluator* pkBSCFEval =
                NiNew NiBSplineCompFloatEvaluator(
                    pkBSCFInterp->GetData(),
                    pkBSCFInterp->GetControlHandle(0),
                    pkBSCFInterp->GetBasisData());
            float fStartTime;
            float fEndTime;
            pkBSCFInterp->GetActiveTimeRange(fStartTime, fEndTime);
            pkBSCFEval->SetTimeRange(fStartTime, fEndTime);
            pkBSCFEval->SetOffset(pkBSCFInterp->GetOffset(0), 0);
            pkBSCFEval->SetHalfRange(pkBSCFInterp->GetHalfRange(0), 0);

            return pkBSCFEval;
        }
    }

    NiBSplineFloatInterpolator* pkBSFInterp =
        NiDynamicCast(NiBSplineFloatInterpolator, pkInterpolator);
    if (pkBSFInterp)
    {
        if (pkBSFInterp->GetChannelPosed(0))
        {
            float fValue;
            pkInterpolator->Update(0, NULL, fValue);
            return NiNew NiConstFloatEvaluator(fValue);
        }

        NiUInt32 uiCount = pkBSFInterp->GetControlPointCount(0);
        if (uiCount > 0)
        {
            NiBSplineFloatEvaluator* pkBSFEval =
                NiNew NiBSplineFloatEvaluator(
                    pkBSFInterp->GetData(),
                    pkBSFInterp->GetControlHandle(0),
                    pkBSFInterp->GetBasisData());
            float fStartTime;
            float fEndTime;
            pkBSFInterp->GetActiveTimeRange(fStartTime, fEndTime);
            pkBSFEval->SetTimeRange(fStartTime, fEndTime);

            return pkBSFEval;
        }
    }

    NiFloatInterpolator* pkFInterp =
        NiDynamicCast(NiFloatInterpolator, pkInterpolator);
    if (pkFInterp)
    {
        if (pkFInterp->GetChannelPosed(0))
        {
            float fValue;
            pkInterpolator->Update(0, NULL, fValue);
            return NiNew NiConstFloatEvaluator(fValue);
        }

        NiFloatData* pkData = pkFInterp->GetFloatData();
        if (pkData)
        {
            return NiNew NiFloatEvaluator(pkData);
        }
    }

    return NULL;
}

NiEvaluator* NiInterpolatorConverter::ConvertPoint3Interpolator(
    NiInterpolator* pkInterpolator)
{
    NiBSplineCompPoint3Interpolator* pkBSCPInterp =
        NiDynamicCast(NiBSplineCompPoint3Interpolator, pkInterpolator);
    if (pkBSCPInterp)
    {
        if (pkBSCPInterp->GetChannelPosed(0))
        {
            NiPoint3 kPosedValue;
            pkInterpolator->Update(0, NULL, kPosedValue);
            return NiNew NiConstPoint3Evaluator(kPosedValue);
        }

        NiBSplineCompPoint3Evaluator* pkBSCPEval =
            NiNew NiBSplineCompPoint3Evaluator();
        pkBSCPEval->SetData(pkBSCPInterp->GetData(),
            pkBSCPInterp->GetBasisData());
        float fStartTime;
        float fEndTime;
        pkBSCPInterp->GetActiveTimeRange(fStartTime, fEndTime);
        pkBSCPEval->SetTimeRange(fStartTime, fEndTime);
        pkBSCPEval->SetControlHandle(pkBSCPInterp->GetControlHandle(0), 0);
        pkBSCPEval->SetOffset(pkBSCPInterp->GetOffset(0), 0);
        pkBSCPEval->SetHalfRange(pkBSCPInterp->GetHalfRange(0), 0);

        return pkBSCPEval;
    }

    NiBSplinePoint3Interpolator* pkBSPInterp =
        NiDynamicCast(NiBSplinePoint3Interpolator, pkInterpolator);
    if (pkBSPInterp)
    {
        if (pkBSPInterp->GetChannelPosed(0))
        {
            NiPoint3 kPosedValue;
            pkInterpolator->Update(0, NULL, kPosedValue);
            return NiNew NiConstPoint3Evaluator(kPosedValue);
        }

        NiBSplinePoint3Evaluator* pkBSPEval =
            NiNew NiBSplinePoint3Evaluator();
        pkBSPEval->SetData(pkBSPInterp->GetData(),
            pkBSPInterp->GetBasisData());
        float fStartTime;
        float fEndTime;
        pkBSPInterp->GetActiveTimeRange(fStartTime, fEndTime);
        pkBSPEval->SetTimeRange(fStartTime, fEndTime);
        pkBSPEval->SetControlHandle(pkBSPInterp->GetControlHandle(0), 0);

        return pkBSPEval;
    }

    NiPoint3Interpolator* pkPInterp =
        NiDynamicCast(NiPoint3Interpolator, pkInterpolator);
    if (pkPInterp)
    {
        if (pkPInterp->GetChannelPosed(0))
        {
            NiPoint3 kPosedValue;
            pkInterpolator->Update(0, NULL, kPosedValue);
            return NiNew NiConstPoint3Evaluator(kPosedValue);
        }

        NiPosData* pkData = pkPInterp->GetPoint3Data();
        if (pkData)
        {
            return NiNew NiPoint3Evaluator(pkData);
        }
    }

    return NULL;
}

NiEvaluator* NiInterpolatorConverter::ConvertQuaternionInterpolator(
    NiInterpolator* pkInterpolator)
{
    NiQuaternionInterpolator* pkQInterp =
        NiDynamicCast(NiQuaternionInterpolator, pkInterpolator);
    if (pkQInterp)
    {
        if (pkQInterp->GetChannelPosed(0))
        {
            NiQuaternion kPosedValue;
            pkInterpolator->Update(0, NULL, kPosedValue);
            return NiNew NiConstQuaternionEvaluator(kPosedValue);
        }

        NiRotData* pkData = pkQInterp->GetQuaternionData();
        if (pkData)
        {
            return NiNew NiQuaternionEvaluator(pkData);
        }
    }

    return NULL;
}

NiEvaluator* NiInterpolatorConverter::ConvertTransformInterpolator(
    NiInterpolator* pkInterpolator, const NiFixedString& kAVObjectName,
    bool bCollapseInterpolator)
{
    NiLookAtInterpolator* pkLookAtInterp =
        NiDynamicCast(NiLookAtInterpolator, pkInterpolator);
    if (pkLookAtInterp)
    {
        return ConvertLookAtInterpolator(pkLookAtInterp, kAVObjectName,
            bCollapseInterpolator);
    }

    NiPathInterpolator* pkPathInterp =
        NiDynamicCast(NiPathInterpolator, pkInterpolator);
    if (pkPathInterp)
    {
        return ConvertPathInterpolator(pkPathInterp);
    }

    NiQuatTransform kPosedValue;
    pkInterpolator->Update(0, NULL, kPosedValue);

    NiBSplineCompTransformInterpolator* pkBSCTInterp =
        NiDynamicCast(NiBSplineCompTransformInterpolator, pkInterpolator);
    if (pkBSCTInterp)
    {
        if (pkBSCTInterp->GetChannelPosed(0) &&
            pkBSCTInterp->GetChannelPosed(1) &&
            pkBSCTInterp->GetChannelPosed(2))
        {
            return NiNew NiConstTransformEvaluator(kPosedValue);
        }

        return ConvertBSplineCompTransformInterpolator(pkBSCTInterp,
            kPosedValue);
    }

    NiBSplineTransformInterpolator* pkBSTInterp =
        NiDynamicCast(NiBSplineTransformInterpolator, pkInterpolator);
    if (pkBSTInterp)
    {
        if (pkBSTInterp->GetChannelPosed(0) &&
            pkBSTInterp->GetChannelPosed(1) &&
            pkBSTInterp->GetChannelPosed(2))
        {
            return NiNew NiConstTransformEvaluator(kPosedValue);
        }

        return ConvertBSplineTransformInterpolator(pkBSTInterp, kPosedValue);
    }

    NiTransformInterpolator* pkTInterp =
        NiDynamicCast(NiTransformInterpolator, pkInterpolator);
    if (pkTInterp)
    {
        return ConvertTransformInterpolator(pkTInterp, kPosedValue);
    }

    return NULL;
}

NiEvaluator* NiInterpolatorConverter::ConvertBSplineCompTransformInterpolator(
    NiBSplineCompTransformInterpolator* pkBSCTInterp,
    const NiQuatTransform& kPosedValue)
{
    NiBSplineCompTransformEvaluator* pkBSCTEval =
        NiNew NiBSplineCompTransformEvaluator();

    pkBSCTEval->SetData(pkBSCTInterp->GetData(), pkBSCTInterp->GetBasisData());
    float fStartTime;
    float fEndTime;
    pkBSCTInterp->GetActiveTimeRange(fStartTime, fEndTime);
    pkBSCTEval->SetTimeRange(fStartTime, fEndTime);

    if (kPosedValue.IsTranslateValid())
    {
        if (pkBSCTInterp->GetChannelPosed(0))
        {
            pkBSCTEval->SetPoseTranslate(kPosedValue.GetTranslate());
        }
        else
        {
            pkBSCTEval->SetControlHandle(
                pkBSCTInterp->GetControlHandle(0), 0);
            pkBSCTEval->SetOffset(pkBSCTInterp->GetOffset(0), 0);
            pkBSCTEval->SetHalfRange(pkBSCTInterp->GetHalfRange(0), 0);
        }
    }

    if (kPosedValue.IsRotateValid())
    {
        if (pkBSCTInterp->GetChannelPosed(1))
        {
            pkBSCTEval->SetPoseRotate(kPosedValue.GetRotate());
        }
        else
        {
            pkBSCTEval->SetControlHandle(
                pkBSCTInterp->GetControlHandle(1), 1);
            pkBSCTEval->SetOffset(pkBSCTInterp->GetOffset(1), 1);
            pkBSCTEval->SetHalfRange(pkBSCTInterp->GetHalfRange(1), 1);
        }
    }

    if (kPosedValue.IsScaleValid())
    {
        if (pkBSCTInterp->GetChannelPosed(2))
        {
            pkBSCTEval->SetPoseScale(kPosedValue.GetScale());
        }
        else
        {
            pkBSCTEval->SetControlHandle(
                pkBSCTInterp->GetControlHandle(2), 2);
            pkBSCTEval->SetOffset(pkBSCTInterp->GetOffset(2), 2);
            pkBSCTEval->SetHalfRange(pkBSCTInterp->GetHalfRange(2), 2);
        }
    }

    return pkBSCTEval;
}

NiEvaluator* NiInterpolatorConverter::ConvertBSplineTransformInterpolator(
    NiBSplineTransformInterpolator* pkBSTInterp,
    const NiQuatTransform& kPosedValue)
{
    NiBSplineTransformEvaluator* pkBSTEval =
        NiNew NiBSplineTransformEvaluator();

    pkBSTEval->SetData(pkBSTInterp->GetData(), pkBSTInterp->GetBasisData());
    float fStartTime;
    float fEndTime;
    pkBSTInterp->GetActiveTimeRange(fStartTime, fEndTime);
    pkBSTEval->SetTimeRange(fStartTime, fEndTime);

    if (kPosedValue.IsTranslateValid())
    {
        if (pkBSTInterp->GetChannelPosed(0))
        {
            pkBSTEval->SetPoseTranslate(kPosedValue.GetTranslate());
        }
        else
        {
            pkBSTEval->SetControlHandle(
                pkBSTInterp->GetControlHandle(0), 0);
        }
    }

    if (kPosedValue.IsRotateValid())
    {
        if (pkBSTInterp->GetChannelPosed(1))
        {
            pkBSTEval->SetPoseRotate(kPosedValue.GetRotate());
        }
        else
        {
            pkBSTEval->SetControlHandle(
                pkBSTInterp->GetControlHandle(1), 1);
        }
    }

    if (kPosedValue.IsScaleValid())
    {
        if (pkBSTInterp->GetChannelPosed(2))
        {
            pkBSTEval->SetPoseScale(kPosedValue.GetScale());
        }
        else
        {
            pkBSTEval->SetControlHandle(
                pkBSTInterp->GetControlHandle(2), 2);
        }
    }

    return pkBSTEval;
}
