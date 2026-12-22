// Modding-relevant logic for changing and sampling the animated light dimmer.
// Method names and class relationships are confirmed by retail Gamebryo matches.
#include "NiAnimationPCH.h"
#include "NiLightDimmerController.h"
#include "NiFloatInterpolator.h"

void NiLightDimmerController::Update(float fTime)
{
    if (GetManagerControlled())
    {
        return;
    }

    if (DontDoUpdate(fTime) &&
        (!m_spInterpolator || !m_spInterpolator->AlwaysUpdate()))
    {
        return;
    }

    if (m_spInterpolator)
    {
        float fValue;
        if (m_spInterpolator->Update(m_fScaledTime, m_pkTarget, fValue))
        {
            if (m_pkTarget)
            {
                NiLight* pLight = NiDynamicCast(NiLight, m_pkTarget);
                pLight->SetDimmer(fValue);
            }
        }
    }
    
}
//---------------------------------------------------------------------------
bool NiLightDimmerController::UpdateValue(float, float fFloat, 
    unsigned short)
{
    NIASSERT(GetManagerControlled());
    if (m_pkTarget)
    {
        NiLight* pLight = NiDynamicCast(NiLight, m_pkTarget);
        pLight->SetDimmer(fFloat);
    }
    return true;
}
//---------------------------------------------------------------------------
void NiLightDimmerController::GetTargetFloatValue(float& fValue)
{
    if (m_pkTarget)
    {
        NiLight* pLight = NiSmartPointerCast(NiLight, m_pkTarget);
        fValue = pLight->GetDimmer();
    }
        
}
