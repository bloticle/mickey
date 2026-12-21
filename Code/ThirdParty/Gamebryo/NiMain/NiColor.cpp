extern "C" {
typedef unsigned int size_t;
typedef unsigned char NiUInt8;
typedef unsigned int NiUInt32;
size_t strlen(const char*);
int sprintf(char*, const char*, ...);
int vsnprintf(char*, size_t, const char*, void*);
}

struct NiMemHint {
    unsigned int m_uiRaw;
    NiMemHint(unsigned int ui = 0) : m_uiRaw(ui) {}
};

void* NiMalloc(size_t stSizeInBytes, const NiMemHint& kHint = NiMemHint(0));

int NiSprintf(char* pcDest, size_t stDestSize, const char* pcFormat, ...);

class NiStream {
public:
    unsigned char m_pad[0x18];
    NiUInt32 m_uiFileVersion;
    inline NiUInt32 GetFileVersion() const { return m_uiFileVersion; }
    static inline NiUInt32 GetVersion(NiUInt32 uiMajor, NiUInt32 uiMinor, NiUInt32 uiPatch, NiUInt32 uiInternal)
    {
        return (uiMajor << 24) | (uiMinor << 16) | (uiPatch << 8) | uiInternal;
    }
};

void NiStreamLoadBinary(NiStream& kStream, float& fValue);
void NiStreamSaveBinary(NiStream& kStream, float& fValue);
void NiStreamLoadBinary(NiStream& kStream, NiUInt32& uiValue);
void NiStreamLoadBinary(NiStream& kStream, NiUInt8& ucValue);
void NiStreamSaveBinary(NiStream& kStream, NiUInt8& ucValue);

class NiColor {
public:
    float r, g, b;
    void LoadBinary(NiStream& stream);
    void SaveBinary(NiStream& stream);
    char* GetViewerString(const char* pPrefix) const;
};

class NiColorA {
public:
    float r, g, b, a;
    void LoadBinary(NiStream& stream);
    void SaveBinary(NiStream& stream);
    char* GetViewerString(const char* pPrefix) const;
};

class NiRGBA {
public:
    union {
        struct {
            NiUInt8 r;
            NiUInt8 g;
            NiUInt8 b;
            NiUInt8 a;
        } m_rgba;
        NiUInt32 m_uiColor;
    };
    inline NiUInt8& r() { return m_rgba.r; }
    inline NiUInt8& g() { return m_rgba.g; }
    inline NiUInt8& b() { return m_rgba.b; }
    inline NiUInt8& a() { return m_rgba.a; }
    inline NiUInt8 r() const { return m_rgba.r; }
    inline NiUInt8 g() const { return m_rgba.g; }
    inline NiUInt8 b() const { return m_rgba.b; }
    inline NiUInt8 a() const { return m_rgba.a; }
    void LoadBinary(NiStream& kStream);
    void SaveBinary(NiStream& kStream);
    char* GetViewerString(const char* pcPrefix) const;
};

void NiColor::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, r);
    NiStreamLoadBinary(stream, g);
    NiStreamLoadBinary(stream, b);
}

void NiColor::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, r);
    NiStreamSaveBinary(stream, g);
    NiStreamSaveBinary(stream, b);
}

char* NiColor::GetViewerString(const char* pPrefix) const
{
    size_t stLen = strlen(pPrefix) + 28;
    char* pString = (char*)NiMalloc(stLen);
    NiSprintf(pString, stLen, "%s = (%5.3f,%5.3f,%5.3f)", pPrefix, r, g, b);
    return pString;
}

void NiColorA::LoadBinary(NiStream& stream)
{
    NiStreamLoadBinary(stream, r);
    NiStreamLoadBinary(stream, g);
    NiStreamLoadBinary(stream, b);
    NiStreamLoadBinary(stream, a);
}

void NiColorA::SaveBinary(NiStream& stream)
{
    NiStreamSaveBinary(stream, r);
    NiStreamSaveBinary(stream, g);
    NiStreamSaveBinary(stream, b);
    NiStreamSaveBinary(stream, a);
}

char* NiColorA::GetViewerString(const char* pPrefix) const
{
    size_t stLen = strlen(pPrefix) + 36;
    char* pString = (char*)NiMalloc(stLen);
    NiSprintf(pString, stLen, "%s = (%5.3f,%5.3f,%5.3f,%5.3f)",
        pPrefix, r, g, b, a);
    return pString;
}

void NiRGBA::LoadBinary(NiStream& kStream)
{
    if (kStream.GetFileVersion() < NiStream::GetVersion(20, 4, 0, 11))
    {
        NiUInt32 uiColor;
        NiStreamLoadBinary(kStream, uiColor);
        m_uiColor = uiColor;
    }
    else
    {
        NiStreamLoadBinary(kStream, r());
        NiStreamLoadBinary(kStream, g());
        NiStreamLoadBinary(kStream, b());
        NiStreamLoadBinary(kStream, a());
    }
}

void NiRGBA::SaveBinary(NiStream& kStream)
{
    NiStreamSaveBinary(kStream, r());
    NiStreamSaveBinary(kStream, g());
    NiStreamSaveBinary(kStream, b());
    NiStreamSaveBinary(kStream, a());
}

char* NiRGBA::GetViewerString(const char* pcPrefix) const
{
    size_t stLen = strlen(pcPrefix) + 24;
    char* pcString = (char*)NiMalloc(stLen);
    NiSprintf(pcString, stLen, "%s = (%3d, %3d, %3d, %3d)",
        pcPrefix, r(), g(), b(), a());
    return pcString;
}
