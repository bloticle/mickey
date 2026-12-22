#include "NiAnimationPCH.h"
#include "NiLinColorKey.h"

//---------------------------------------------------------------------------
void NiLinColorKey::Interpolate(float fTime, const NiAnimationKey* pkKey0,
    const NiAnimationKey* pkKey1, void* pvResult)
{
    NiColorKey* pkColorKey0 = (NiColorKey*)pkKey0;
    NiColorKey* pkColorKey1 = (NiColorKey*)pkKey1;

    *(NiColorA*)pvResult = fTime*pkColorKey1->GetColor() + 
        (1.0f-fTime)*pkColorKey0->GetColor();
}
//---------------------------------------------------------------------------
bool NiLinColorKey::Insert(float fTime, NiAnimationKey*& pkKeys, 
    unsigned int& uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = (NiLinColorKey*) pkKeys;

    unsigned int uiDestSize;
    unsigned int uiInsertAt;
    if (OkayToInsert(fTime, pkLinColorKeys, uiNumKeys, uiInsertAt,
        sizeof(NiLinColorKey)))
    {
        NiLinColorKey* pkNewKeys = NiNew NiLinColorKey[uiNumKeys + 1];
        uiDestSize = (uiNumKeys + 1) * sizeof(NiLinColorKey);
        NiMemcpy(pkNewKeys, uiDestSize, pkLinColorKeys,
            uiInsertAt * sizeof(NiLinColorKey));
        if (uiNumKeys > uiInsertAt)
        {
            uiDestSize = (uiNumKeys - uiInsertAt) * sizeof(NiLinColorKey);
            NiMemcpy(&pkNewKeys[uiInsertAt + 1], &pkLinColorKeys[uiInsertAt],
                uiDestSize);
        }

        NiColorA kColor = NiColorKey::GenInterpDefault(fTime, pkLinColorKeys,
                LINKEY, uiNumKeys, sizeof(NiLinColorKey));

        NiLinColorKey* pkNewKey = &pkNewKeys[uiInsertAt];
        pkNewKey->m_fTime = fTime;
        pkNewKey->m_Color = kColor;

        uiNumKeys++;
        NiDelete[] pkLinColorKeys;
        pkKeys = pkNewKeys;
        return true;
    }
    else
    {
        return false;
    }
}
//---------------------------------------------------------------------------
void NiLinColorKey::CubicCoefs(const NiAnimationKey* pkKeys, 
#ifdef NIDEBUG
    unsigned int uiNumKeys, 
#else
    unsigned int, 
#endif 
    unsigned int uiIndex, void* pvValue0, 
    void* pvOutTangent0, void* pvA0, void* pvB0)
{
    NIASSERT(uiIndex < uiNumKeys - 1);
    const NiLinColorKey* pkLinKeys = (const NiLinColorKey*)pkKeys;
    *(NiColorA*)pvValue0 = pkLinKeys[uiIndex].m_Color;
    *(NiColorA*)pvOutTangent0 = pkLinKeys[uiIndex + 1].m_Color - 
        pkLinKeys[uiIndex].m_Color;
    *(NiColorA*)pvA0 = NiColorA(0, 0, 0, 0);
    *(NiColorA*)pvB0 = NiColorA(0, 0, 0, 0);
}
//---------------------------------------------------------------------------
bool NiLinColorKey::IsPosed(const NiAnimationKey* pkKeys, 
    unsigned int uiNumKeys)
{
    NIASSERT(pkKeys);
    NIASSERT(uiNumKeys > 0);

    if (uiNumKeys > 1)
    {
        const NiLinColorKey* pkLinKeys = (const NiLinColorKey*)pkKeys;
        NiColorA kValue = pkLinKeys[0].m_Color;
        for (unsigned int ui = 1; ui < uiNumKeys; ui++)
        {
            if (pkLinKeys[ui].m_Color != kValue)
            {
                return false;
            }
        }
    }
    return true;
}
//---------------------------------------------------------------------------
NiAnimationKey* NiLinColorKey::CreateFromStream(NiStream& kStream,
    unsigned int uiNumKeys)
{
    NiLinColorKey* pkLinColorKeys = NiNew NiLinColorKey[uiNumKeys];
    for (unsigned int ui = 0; ui < uiNumKeys; ui++)
    {
        pkLinColorKeys[ui].LoadBinary(kStream);
    }
    return pkLinColorKeys;
}
