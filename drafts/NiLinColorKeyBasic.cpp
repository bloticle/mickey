#include "NiAnimationPCH.h"
#include "NiLinColorKey.h"

//---------------------------------------------------------------------------
void NiLinColorKey::RegisterSupportedFunctions(KeyContent eContent,
    KeyType eType)
{
    SetCurvatureFunction(eContent, eType, NULL);
    SetInterpFunction(eContent, eType, Interpolate);
    SetInterpD1Function(eContent, eType, NULL);
    SetInterpD2Function(eContent, eType, NULL);
    SetEqualFunction(eContent, eType, Equal);
    SetFillDerivedValsFunction(eContent, eType, NULL);
    SetInsertFunction(eContent, eType, Insert);
    SetCubicCoefsFunction(eContent, eType, CubicCoefs);
    SetIsPosedFunction(eContent, eType, IsPosed);
}
//---------------------------------------------------------------------------
void NiLinColorKey::Copy(NiAnimationKey* pkNewKey,
    const NiAnimationKey* pkOrigKey)
{
    NiLinColorKey* pkNewColor = (NiLinColorKey*) pkNewKey;
    NiLinColorKey* pkOrigColor = (NiLinColorKey*) pkOrigKey;

    pkNewColor->m_fTime = pkOrigColor->m_fTime;
    pkNewColor->m_Color = pkOrigColor->m_Color;
}
//---------------------------------------------------------------------------
NiAnimationKey* NiLinColorKey::CreateArray(unsigned int uiNumKeys)
{
    return NiNew NiLinColorKey[uiNumKeys];
}
