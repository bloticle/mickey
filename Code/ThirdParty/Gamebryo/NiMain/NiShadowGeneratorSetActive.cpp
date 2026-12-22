// Recovered from the Gamebryo 2.6 NiMain implementation.
// The method bodies are kept in source form and verified against retail PPC.
#include "NiMainPCH.h"
#include "NiCloningProcess.h"
#include "NiNode.h"
#include "NiRenderObject.h"
#include "NiShadowMap.h"
#include "NiShadowTechnique.h"
#define virtual
#include "NiShadowGenerator.h"
#undef virtual
#include "NiShaderConstantMap.h"
#include "NiStencilProperty.h"

bool NiShadowGenerator::SetActive(bool bActive, bool bForceMaterialUpdate,
    bool bRetainShadowMaps)
{
    if (!m_pkDynEffect)
        return false;
    
    bool bRetVal = true;

    if (bActive != GetBit(ACTIVE))
    {
        if (!m_pkDynEffect->GetSwitch() && bActive)
            bRetVal = false;

        if (bRetVal && (!NiShadowManager::GetShadowManager() || 
            !NiShadowManager::SetShadowGeneratorActiveState(this, bActive)))
            bRetVal = false;

        if (bRetVal)
        {
            SetBit(bActive, ACTIVE);

            if (bActive == false && bRetainShadowMaps == false)
                ReleaseAllShadowMaps();

            if (bForceMaterialUpdate)
                ForceMaterialNeedsUpdate();
        }
    }

    // This ensures that the light type for the NiDynamicEffect is up-to-date.
    // This code requires the EffectType enum in NiDynamicEffect to be proved
    // the indexing diff between shadow casting and non-shadow casting lights
    if (GetBit(ACTIVE) &&
        m_pkDynEffect->GetEffectType() < NiDynamicEffect::SHADOWLIGHT_INDEX)
    {
        m_pkDynEffect->SetEffectType(static_cast<unsigned char>(
            m_pkDynEffect->GetEffectType() + 
            NiDynamicEffect::SHADOW_INDEX_DIFF));
    }
    else if (!GetBit(ACTIVE) &&
        m_pkDynEffect->GetEffectType() >= NiDynamicEffect::SHADOWLIGHT_INDEX)

    {
        m_pkDynEffect->SetEffectType(static_cast<unsigned char>(
            m_pkDynEffect->GetEffectType() -
            NiDynamicEffect::SHADOW_INDEX_DIFF));
    }

    return bRetVal;
}
