extern "C" {
double sqrt(double);
double fabs(double);
double sin(double);
double cos(double);
double acos(double);
}

class NiStream;
void NiStreamLoadBinary(NiStream& kStream, float& fValue);
void NiStreamSaveBinary(NiStream& kStream, const float& fValue);

inline float NiSqrt(float fValue)
{
    return static_cast<float>(sqrt(static_cast<double>(fValue)));
}

inline float NiAbs(float fValue)
{
    return static_cast<float>(__fabs(fValue));
}

class NiMatrix3 {
public:
    float m_pEntry[3][3];
    inline float GetEntry(unsigned int uiRow, unsigned int uiCol) const {
        return m_pEntry[uiRow][uiCol];
    }
};

class NiPoint3 {
public:
    float x, y, z;
};

class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    static const NiQuaternion IDENTITY;
    static const float ms_fEpsilon;

    NiQuaternion() {}
    NiQuaternion(float w, float x, float y, float z);
    NiQuaternion operator+(const NiQuaternion& q) const;
    NiQuaternion operator-(const NiQuaternion& q) const;
    NiQuaternion operator-() const;
    NiQuaternion operator*(const NiQuaternion& q) const;
    static NiQuaternion UnitInverse(const NiQuaternion& q);
    static NiQuaternion Log(const NiQuaternion& q);
    static NiQuaternion Exp(const NiQuaternion& q);
    static NiQuaternion Intermediate(const NiQuaternion& q0,
        const NiQuaternion& q1, const NiQuaternion& q2);
    static NiQuaternion Slerp(float t, const NiQuaternion& p, const NiQuaternion& q);
    static NiQuaternion Squad(float t, const NiQuaternion& p,
        const NiQuaternion& a, const NiQuaternion& b, const NiQuaternion& q);
    void ToAngleAxis(float& angle, NiPoint3& axis) const;
    void FromRotation(const NiMatrix3& rot);
    void Snap();
    void Normalize();
    void LoadBinary(NiStream& stream);
    void SaveBinary(NiStream& stream);
};

const float NI_PI = 3.1415926535897932f;

inline float NiACos(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return static_cast<float>(acos(fValue));
        else
            return 0.0f;
    }
    else
    {
        return NI_PI;
    }
}

inline float NiSin(float fRadians)
{
    return static_cast<float>(sin(fRadians));
}

inline void NiSinCos(float fRadians, float& fSin, float& fCos)
{
    fSin = static_cast<float>(sin(fRadians));
    fCos = static_cast<float>(cos(fRadians));
}

NiQuaternion operator*(float c, const NiQuaternion& q);

const NiQuaternion NiQuaternion::IDENTITY(1.0f, 0.0f, 0.0f, 0.0f);
const float NiQuaternion::ms_fEpsilon = 1e-03f;

NiQuaternion::NiQuaternion(float w, float x, float y, float z)
{
    m_fW = w;
    m_fX = x;
    m_fY = y;
    m_fZ = z;
}

NiQuaternion NiQuaternion::operator+(const NiQuaternion& q) const
{
    return NiQuaternion(m_fW + q.m_fW, m_fX + q.m_fX,
        m_fY + q.m_fY, m_fZ + q.m_fZ);
}

NiQuaternion NiQuaternion::operator-(const NiQuaternion& q) const
{
    return NiQuaternion(m_fW - q.m_fW, m_fX - q.m_fX,
        m_fY - q.m_fY, m_fZ - q.m_fZ);
}

NiQuaternion NiQuaternion::operator-() const
{
    return NiQuaternion(-m_fW, -m_fX, -m_fY, -m_fZ);
}

NiQuaternion NiQuaternion::operator*(const NiQuaternion& q) const
{
    return NiQuaternion(
        m_fW * q.m_fW - m_fX * q.m_fX - m_fY * q.m_fY - m_fZ * q.m_fZ,
        m_fW * q.m_fX + m_fX * q.m_fW + m_fY * q.m_fZ - m_fZ * q.m_fY,
        m_fW * q.m_fY + m_fY * q.m_fW + m_fZ * q.m_fX - m_fX * q.m_fZ,
        m_fW * q.m_fZ + m_fZ * q.m_fW + m_fX * q.m_fY - m_fY * q.m_fX);
}

NiQuaternion NiQuaternion::UnitInverse(const NiQuaternion& q)
{
    return NiQuaternion(q.m_fW, -q.m_fX, -q.m_fY, -q.m_fZ);
}

NiQuaternion NiQuaternion::Log(const NiQuaternion& q)
{
    float fAngle = NiACos(q.m_fW);
    float fSin = NiSin(fAngle);
    float fCoeff;
    if (NiAbs(fSin) < ms_fEpsilon)
    {
        fCoeff = 1.0f;
    }
    else
    {
        fCoeff = fAngle / fSin;
    }

    return NiQuaternion(0.0f, fCoeff * q.m_fX, fCoeff * q.m_fY, fCoeff * q.m_fZ);
}

NiQuaternion NiQuaternion::Intermediate(const NiQuaternion& q0,
    const NiQuaternion& q1, const NiQuaternion& q2)
{
    NiQuaternion q1inv = UnitInverse(q1);
    return q1 * Exp(-0.25f * (Log(q1inv * q0) + Log(q1inv * q2)));
}

NiQuaternion NiQuaternion::Squad(float t, const NiQuaternion& p,
    const NiQuaternion& a, const NiQuaternion& b, const NiQuaternion& q)
{
    return Slerp(2.0f * t * (1.0f - t), Slerp(t, p, q), Slerp(t, a, b));
}

void NiQuaternion::ToAngleAxis(float& angle, NiPoint3& axis) const
{
    float length = NiSqrt(m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ);

    if (length < ms_fEpsilon)
    {
        angle = 0;
        axis.x = 0;
        axis.y = 0;
        axis.z = 0;
    }
    else
    {
        angle = 2.0f * NiACos(m_fW);
        float invLength = 1.0f / length;
        axis.x = m_fX * invLength;
        axis.y = m_fY * invLength;
        axis.z = m_fZ * invLength;
    }
}

void NiQuaternion::FromRotation(const NiMatrix3& rot)
{
    float fTrace = rot.GetEntry(0, 0) + rot.GetEntry(1, 1) + rot.GetEntry(2, 2);
    float fRoot;

    if (fTrace > 0.0f)
    {
        fRoot = NiSqrt(fTrace + 1.0f);
        m_fW = 0.5f * fRoot;
        fRoot = 0.5f / fRoot;

        m_fX = (rot.GetEntry(2, 1) - rot.GetEntry(1, 2)) * fRoot;
        m_fY = (rot.GetEntry(0, 2) - rot.GetEntry(2, 0)) * fRoot;
        m_fZ = (rot.GetEntry(1, 0) - rot.GetEntry(0, 1)) * fRoot;
    }
    else
    {
        static int next[3] = { 1, 2, 0 };
        int i = 0;
        if (rot.GetEntry(1, 1) > rot.GetEntry(0, 0))
            i = 1;
        if (rot.GetEntry(2, 2) > rot.GetEntry(i, i))
            i = 2;
        int j = next[i];
        int k = next[j];

        fRoot = NiSqrt(rot.GetEntry(i, i) -
            rot.GetEntry(j, j) - rot.GetEntry(k, k) + 1.0f);
        float* quat[3] = { &m_fX, &m_fY, &m_fZ };
        *quat[i] = 0.5f * fRoot;
        fRoot = 0.5f / fRoot;
        m_fW = (rot.GetEntry(k, j) - rot.GetEntry(j, k)) * fRoot;
        *quat[j] = (rot.GetEntry(j, i) + rot.GetEntry(i, j)) * fRoot;
        *quat[k] = (rot.GetEntry(k, i) + rot.GetEntry(i, k)) * fRoot;
    }
}

void NiQuaternion::Snap()
{
    const float epsilon = 1e-08f;
    if (NiAbs(m_fX) <= epsilon && m_fX != 0.0f)
    {
        m_fX = 0.0f;
    }

    if (NiAbs(m_fY) <= epsilon && m_fY != 0.0f)
    {
        m_fY = 0.0f;
    }

    if (NiAbs(m_fZ) <= epsilon && m_fZ != 0.0f)
    {
        m_fZ = 0.0f;
    }

    if (NiAbs(m_fW) <= epsilon && m_fW != 0.0f)
    {
        m_fW = 0.0f;
    }
}

void NiQuaternion::Normalize()
{
    float fLength = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
    float fInvLength = 1.0f / NiSqrt(fLength);
    m_fW *= fInvLength;
    m_fX *= fInvLength;
    m_fY *= fInvLength;
    m_fZ *= fInvLength;
}

void NiQuaternion::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, m_fW);
    NiStreamLoadBinary(stream, m_fX);
    NiStreamLoadBinary(stream, m_fY);
    NiStreamLoadBinary(stream, m_fZ);
    Normalize();
}

void NiQuaternion::SaveBinary(NiStream& stream)
{
    Snap();
    NiStreamSaveBinary(stream, m_fW);
    NiStreamSaveBinary(stream, m_fX);
    NiStreamSaveBinary(stream, m_fY);
    NiStreamSaveBinary(stream, m_fZ);
}
