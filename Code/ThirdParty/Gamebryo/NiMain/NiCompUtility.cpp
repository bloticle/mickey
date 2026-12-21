#define SHRT_MAX 32767

class NiCompUtility {
public:
    static void DecompressFloatArray(const short* psSrcArray,
        unsigned int uiSrcCount, float fOffset, float fHalfRange,
        float* pfDestArray, unsigned int uiDestCount);
};

void NiCompUtility::DecompressFloatArray(const short* psSrcArray,
    unsigned int uiSrcCount, float fOffset, float fHalfRange,
    float* pfDestArray, unsigned int uiDestCount)
{
    (void)uiSrcCount;
    for (unsigned int ui = 0; ui < uiDestCount; ui++)
    {
        pfDestArray[ui] = ((((float)psSrcArray[ui]) / ((float)SHRT_MAX)) *
            fHalfRange) + fOffset;
    }
}
