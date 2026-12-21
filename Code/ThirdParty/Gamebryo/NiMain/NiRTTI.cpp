extern "C" {
typedef unsigned int size_t;
size_t strlen(const char*);
char* strncpy(char*, const char*, size_t);
}

inline char* NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    size_t stSrcLen = strlen(pcSrc);
    size_t stWrite;
    if (stDestSize <= stSrcLen)
        stWrite = stDestSize;
    else
        stWrite = stSrcLen + 1;

    char* pcResult = strncpy(pcDest, pcSrc, stWrite);
    *(pcResult + stDestSize - 1) = '\0';
    return pcResult;
}

class NiRTTI
{
public:
    NiRTTI(const char* pcName, const NiRTTI* pkBaseRTTI);
    inline const char* GetName() const { return m_pcName; }
    inline const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }
    bool CopyName(char* acNameBuffer, unsigned int uiMaxSize) const;
protected:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

NiRTTI::NiRTTI(const char* pcName, const NiRTTI* pkBaseRTTI) :
    m_pcName(pcName), m_pkBaseRTTI(pkBaseRTTI)
{
}

bool NiRTTI::CopyName(char* acNameBuffer, unsigned int uiMaxSize) const
{
    const char* pcName = GetName();
    if (!pcName || !acNameBuffer)
    {
        NiStrcpy(acNameBuffer, uiMaxSize, "\0");
        return false;
    }

    NiStrcpy(acNameBuffer, uiMaxSize, pcName);
    return true;
}
