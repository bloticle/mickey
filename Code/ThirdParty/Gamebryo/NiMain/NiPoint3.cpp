extern "C" {
typedef unsigned int size_t;
size_t strlen(const char*);
double sqrt(double);
}

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* NiMalloc(size_t stSizeInBytes, const NiMemHint& kHint = NiMemHint(0));
int NiSprintf(char* pcDest, size_t stDestSize, const char* pcFormat, ...);

inline float NiSqrt(float fValue)
{
    return static_cast<float>(sqrt(static_cast<double>(fValue)));
}

class NiStream;
void NiStreamLoadBinary(NiStream& kStream, float& fValue);
void NiStreamSaveBinary(NiStream& kStream, const float& fValue);

class NiPoint3 {
public:
    NiPoint3(float fX = 0.0f, float fY = 0.0f, float fZ = 0.0f) : x(fX), y(fY), z(fZ) {}
    float x, y, z;
    static const NiPoint3 ZERO;
    static const NiPoint3 UNIT_X;
    static const NiPoint3 UNIT_Y;
    static const NiPoint3 UNIT_Z;
    static const NiPoint3 UNIT_ALL;
    void LoadBinary(NiStream& stream);
    void SaveBinary(NiStream& stream) const;
    char* GetViewerString(const char* pPrefix) const;
    static unsigned int* InitSqrtTable();
};

const NiPoint3 NiPoint3::ZERO(0.0f, 0.0f, 0.0f);
const NiPoint3 NiPoint3::UNIT_X(1.0f, 0.0f, 0.0f);
const NiPoint3 NiPoint3::UNIT_Y(0.0f, 1.0f, 0.0f);
const NiPoint3 NiPoint3::UNIT_Z(0.0f, 0.0f, 1.0f);
const NiPoint3 NiPoint3::UNIT_ALL(1.0f, 1.0f, 1.0f);

void NiPoint3::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, x);
    NiStreamLoadBinary(stream, y);
    NiStreamLoadBinary(stream, z);
}

void NiPoint3::SaveBinary(NiStream& stream) const
{
    NiStreamSaveBinary(stream, x);
    NiStreamSaveBinary(stream, y);
    NiStreamSaveBinary(stream, z);
}

char* NiPoint3::GetViewerString(const char* pPrefix) const
{
    size_t stLen = strlen(pPrefix) + 64;
    char* pString = (char*)NiMalloc(stLen);
    NiSprintf(pString, stLen, "%s = (%g,%g,%g)", pPrefix, x, y, z);
    return pString;
}

unsigned int* NiPoint3::InitSqrtTable()
{
    union FloatIntUnion
    {
        unsigned int ui;
        float f;
    };

    FloatIntUnion kRep;

    unsigned int* pSqrtTable = (unsigned int*)NiMalloc(256 * sizeof(unsigned int));

    for (unsigned int i = 0; i < 128; i++)
    {
        kRep.ui = (i << 16) | (127 << 23);
        kRep.f = NiSqrt(kRep.f);

        pSqrtTable[i] = (kRep.ui & 0x7fffff);

        kRep.ui = (i << 16) | (128 << 23);
        kRep.f = NiSqrt(kRep.f);

        pSqrtTable[i + 128] = (kRep.ui & 0x7fffff);
    }

    return pSqrtTable;
}
