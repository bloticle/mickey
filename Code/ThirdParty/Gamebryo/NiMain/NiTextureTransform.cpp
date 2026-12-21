extern "C" {
double sin(double);
double cos(double);
}

typedef unsigned int NiUInt32;

class NiBinaryStream {
public:
    unsigned int m_uiAbsoluteCurrentPos;
};

template <class T>
void NiBinaryStreamLoadEnum(NiBinaryStream& is, T* pValue);
template <class T>
void NiBinaryStreamSaveEnum(NiBinaryStream& os, const T* pValue);

class NiStream {
public:
    unsigned char m_pad[0x488];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    inline NiBinaryStream& IStream() { return *m_pkIstr; }
    inline NiBinaryStream& OStream() { return *m_pkOstr; }
};

void NiStreamLoadBinary(NiStream& kStream, float& fValue);
void NiStreamSaveBinary(NiStream& kStream, float& fValue);

template <class T>
void NiStreamLoadEnum(NiStream& kStream, T& kValue)
{
    NiBinaryStreamLoadEnum(kStream.IStream(), &kValue);
}

template <class T>
void NiStreamSaveEnum(NiStream& kStream, T& kValue)
{
    NiBinaryStreamSaveEnum(kStream.OStream(), &kValue);
}

inline void NiSinCos(float fAngle, float& fSin, float& fCos)
{
    fSin = (float)sin((double)fAngle);
    fCos = (float)cos((double)fAngle);
}

class NiPoint2 {
public:
    float x, y;
    void LoadBinary(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
};

class NiMatrix3 {
public:
    float m_pEntry[3][3];
    inline void SetCol(unsigned int uiCol, float f0, float f1, float f2)
    {
        m_pEntry[0][uiCol] = f0;
        m_pEntry[1][uiCol] = f1;
        m_pEntry[2][uiCol] = f2;
    }
};

class NiTextureTransform {
public:
    enum TransformMethod {
        MAYA_DEPRECATED_TRANSFORM = 0,
        MAX_TRANSFORM,
        MAYA_TRANSFORM
    };

    NiTextureTransform(const NiPoint2& kTranslate, float fRotate,
        const NiPoint2& kScale, const NiPoint2& kCenter,
        TransformMethod eMethod);
    void LoadBinary(NiStream& kStream);
    void SaveBinary(NiStream& kStream);

protected:
    NiPoint2 m_kTranslate;
    float m_fRotate;
    NiPoint2 m_kScale;
    NiPoint2 m_kCenter;
    mutable bool m_bMatrixDirty;
    mutable NiMatrix3 m_kMatrix;
    TransformMethod m_eMethod;

    void UpdateMatrix() const;
};

NiTextureTransform::NiTextureTransform(const NiPoint2& kTranslate,
    float fRotate, const NiPoint2& kScale, const NiPoint2& kCenter,
    TransformMethod eMethod)
{
    m_kTranslate = kTranslate;
    m_fRotate = fRotate;
    m_kScale = kScale;
    m_kCenter = kCenter;
    m_eMethod = eMethod;

    UpdateMatrix();
}

void NiTextureTransform::LoadBinary(NiStream& kStream)
{
    m_kTranslate.LoadBinary(kStream);
    m_kScale.LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_fRotate);

    NiStreamLoadEnum(kStream, m_eMethod);

    m_kCenter.LoadBinary(kStream);

    m_bMatrixDirty = true;
}

void NiTextureTransform::SaveBinary(NiStream& kStream)
{
    m_kTranslate.SaveBinary(kStream);
    m_kScale.SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_fRotate);

    NiStreamSaveEnum(kStream, m_eMethod);

    m_kCenter.SaveBinary(kStream);
}

void NiTextureTransform::UpdateMatrix() const
{
    float fCos;
    float fSin;
    NiSinCos(m_fRotate, fSin, fCos);

    switch (m_eMethod)
    {
    case MAX_TRANSFORM:
        m_kMatrix.SetCol(0, m_kScale.x * fCos, m_kScale.y * -fSin, 0.0f);
        m_kMatrix.SetCol(1, m_kScale.x * fSin, m_kScale.y * fCos, 0.0f);
        m_kMatrix.SetCol(2,
            m_kCenter.x + m_kScale.x *
            (fCos * (-m_kCenter.x - m_kTranslate.x) +
            fSin * (-m_kCenter.y + m_kTranslate.y)),
            m_kCenter.y + m_kScale.y *
            (-fSin * (-m_kCenter.x - m_kTranslate.x) +
            fCos * (-m_kCenter.y + m_kTranslate.y)), 1.0f);
        break;
    case MAYA_TRANSFORM:
        m_kMatrix.SetCol(0, fCos * m_kScale.x, -fSin * m_kScale.x, 0.0f);
        m_kMatrix.SetCol(1, -fSin * m_kScale.y, -fCos * m_kScale.y, 0.0f);
        m_kMatrix.SetCol(2, ((m_kTranslate.x - m_kCenter.x) * fCos) +
            ((-m_kTranslate.y - m_kCenter.y + 1) * fSin) + m_kCenter.x,
            ((-m_kTranslate.x + m_kCenter.x) * fSin) +
            ((-m_kTranslate.y - m_kCenter.y + 1) * fCos) + m_kCenter.y, 1.0f);
        break;
    case MAYA_DEPRECATED_TRANSFORM:
        m_kMatrix.SetCol(0, fCos * m_kScale.x, fSin * m_kScale.x, 0.0f);
        m_kMatrix.SetCol(1, -fSin * m_kScale.y, fCos * m_kScale.y, 0.0f);
        m_kMatrix.SetCol(2, ((m_kTranslate.x - m_kCenter.x) * fCos) +
            ((m_kTranslate.y - m_kCenter.y) * -fSin) + m_kCenter.x,
            ((m_kTranslate.x - m_kCenter.x) * fSin) +
            ((m_kTranslate.y - m_kCenter.y) * fCos) + m_kCenter.y, 1.0f);
        break;
    default:
        break;
    }

    m_bMatrixDirty = false;
}
