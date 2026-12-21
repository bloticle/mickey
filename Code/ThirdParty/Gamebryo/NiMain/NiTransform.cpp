class NiPoint3 {
public:
    float x, y, z;
    static const NiPoint3 ZERO;
    inline NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    inline bool operator==(const NiPoint3& pt) const
    {
        return x == pt.x && y == pt.y && z == pt.z;
    }
    inline bool operator!=(const NiPoint3& pt) const
    {
        return !(*this == pt);
    }
};

class NiMatrix3 {
public:
    float m_pEntry[3][3];
    void MakeIdentity();
    bool operator==(const NiMatrix3& mat) const;
    inline bool operator!=(const NiMatrix3& mat) const
    {
        return !(*this == mat);
    }
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    void MakeIdentity();
    bool operator!=(const NiTransform& xform) const;
};

void NiTransform::MakeIdentity()
{
    m_Rotate.MakeIdentity();
    m_Translate = NiPoint3::ZERO;
    m_fScale = 1.0f;
}

bool NiTransform::operator!=(const NiTransform& xform) const
{
    return
        m_Rotate != xform.m_Rotate ||
        m_Translate != xform.m_Translate ||
        m_fScale != xform.m_fScale;
}
