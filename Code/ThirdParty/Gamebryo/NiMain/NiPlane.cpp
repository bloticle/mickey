class NiStream;
void NiStreamLoadBinary(NiStream& kStream, float& fValue);
void NiStreamSaveBinary(NiStream& kStream, const float& fValue);

class NiPoint3 {
public:
    float x, y, z;
    static const NiPoint3 ZERO;
    NiPoint3& operator=(const NiPoint3& pt) {
        x = pt.x; y = pt.y; z = pt.z;
        return *this;
    }
    float operator*(const NiPoint3& pt) const;
    void LoadBinary(NiStream& stream);
    void SaveBinary(NiStream& stream) const;
};

class NiPlane {
public:
    NiPlane();
    NiPlane(const NiPoint3& kNormal, float fConstant);
    NiPlane(const NiPoint3& kNormal, const NiPoint3& kPoint);
    void LoadBinary(NiStream& stream);
    void SaveBinary(NiStream& stream);
protected:
    NiPoint3 m_kNormal;
    float m_fConstant;
};

NiPlane::NiPlane()
{
    m_kNormal = NiPoint3::ZERO;
    m_fConstant = 0.0f;
}

NiPlane::NiPlane(const NiPoint3& kNormal, float fConstant)
{
    m_kNormal = kNormal;
    m_fConstant = fConstant;
}

NiPlane::NiPlane(const NiPoint3& kNormal, const NiPoint3& kPoint)
{
    m_kNormal = kNormal;
    m_fConstant = kNormal * kPoint;
}

void NiPlane::LoadBinary(NiStream& stream)
{
    m_kNormal.LoadBinary(stream);
    NiStreamLoadBinary(stream, m_fConstant);
}

void NiPlane::SaveBinary(NiStream& stream)
{
    m_kNormal.SaveBinary(stream);
    NiStreamSaveBinary(stream, m_fConstant);
}
