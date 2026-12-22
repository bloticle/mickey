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

void NiShadowGenerator::ReleaseAllShadowMaps()
{
    SetRenderViewsDirty(true);

    unsigned int uiSMCount = GetShadowMapCount();  
    for (unsigned int ui = 0; ui < uiSMCount; ui++)
    {
        NiShadowMap* pkShadowMap = GetOwnedShadowMap(ui);

        switch (pkShadowMap->GetTextureType())
        {
            case NiShadowMap::TT_SINGLE:
                SetShadowMapGenerator(pkShadowMap, NULL);
                NiShadowManager::MakeShadowMapAvailable(pkShadowMap);
                break;
            case NiShadowMap::TT_CUBE:
                SetShadowCubeMapGenerator((NiShadowCubeMap*) pkShadowMap,
                    NULL);
                NiShadowManager::MakeShadowCubeMapAvailable((NiShadowCubeMap*)
                    pkShadowMap);
                break;
            default:
                NIASSERT(!"Unknown shadow map texture type!");
                break;
        }
    }

    // Clean up any extra data used by the callbacks
    if (m_pfnExtraDataCleanupCallback)
        m_pfnExtraDataCleanupCallback(this);

    ForceMaterialNeedsUpdate();
}

bool NiShadowGenerator::IsUnaffectedCasterNode(const NiNode* pkPossibleNode)
{
    if (!pkPossibleNode)
        return false;

    NiTListIterator kPos = m_kUnaffectedCasterList.GetHeadPos();
    while ( kPos )
    {
        NiNode* pkNode = m_kUnaffectedCasterList.GetNext(kPos);
        if (IsUnaffectedCasterNodeHelper(pkNode, pkPossibleNode))
            return true;
    }
    return false;
}

void NiShadowGenerator::GetCasterGeometryList(NiRenderObjectList& kCasterList)
{
    kCasterList.RemoveAll();

    if (!m_pkDynEffect)
    {
        return;
    }

    // Flatten the affected node list of the shadow generator's light into a 
    // set of only NiRenderObject objects.
    const NiNodeList& kAffectedNodeList = m_pkDynEffect->GetAffectedNodeList();
    NiTListIterator kIter = kAffectedNodeList.GetHeadPos();
    while (kIter)
    {
        NiNode* pkNode = kAffectedNodeList.GetNext(kIter);
        AdditiveListHelper(pkNode, &kCasterList);
    }

    // Now remove all NiRenderObject objects from the casters list that are 
    // included in the light's unaffected node list.
    const NiNodeList& kUnaffectedNodeList = 
        m_pkDynEffect->GetUnaffectedNodeList();
    kIter = kUnaffectedNodeList.GetHeadPos();
    while (kIter)
    {
        NiNode* pkNode = kUnaffectedNodeList.GetNext(kIter);
        SubtractiveListHelper(pkNode, &kCasterList);
    }

    // Now remove all NiRenderObject objects from the casters list that are 
    // included in the generators unaffected caster list.
    kIter = m_kUnaffectedCasterList.GetHeadPos();
    while (kIter)
    {
        NiNode* pkNode = m_kUnaffectedCasterList.GetNext(kIter);
        SubtractiveListHelper(pkNode, &kCasterList);
    }

}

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

void NiShadowGenerator::ForceMaterialNeedsUpdate()
{
    NiRenderObjectList kReceiverList;
    GetReceiverGeometryList(kReceiverList);
    NiTListIterator kIter = kReceiverList.GetHeadPos();
    
    while (kIter)
    {
        NiRenderObject* pkGeom = kReceiverList.GetNext(kIter);
        pkGeom->SetMaterialNeedsUpdate(true);
    }
}

void NiShadowGenerator::MarkShadowMapsDirty()
{
    SetBit(true, DIRTY_SHADOWMAP);

    // Cycle through all the render clicks of all the assigned shadow maps
    // and mark them dirty.
    unsigned int uiSMCount = GetShadowMapCount();  
    for (unsigned int ui = 0; ui < uiSMCount; ui++)
    {
        NiShadowMap* pkShadowMap = GetOwnedShadowMap(ui);

        if (pkShadowMap->GetTextureType() == NiShadowMap::TT_SINGLE)
        {
            NiShadowRenderClick* pkRenderClick = pkShadowMap->GetRenderClick();

            if (pkRenderClick)
                pkRenderClick->MarkAsDirty();
        }
        else
        {
            NiShadowCubeMap* pkShadowCubeMap = 
                NiDynamicCast(NiShadowCubeMap, pkShadowMap);
            for (unsigned int uiIdx = 0; 
                uiIdx < pkShadowCubeMap->GetNumRenderClicks(); uiIdx++)
            {
                NiShadowRenderClick* pkRenderClick = 
                    pkShadowCubeMap->GetRenderClick((unsigned char)uiIdx);

                if (pkRenderClick)
                    pkRenderClick->MarkAsDirty();
            }
        }
    }

}

bool NiShadowGenerator::AreShadowMapsDirty()
{
    if (!GetBit(DIRTY_SHADOWMAP))
        return false;

    // Check the render clicks of all the shadow maps to see if all the clicks 
    // are clean. If this is true then the shadow generator is clean.
    unsigned int uiSMCount = GetShadowMapCount();

    if (!uiSMCount)
        return true;

    for (unsigned int ui = 0; ui < uiSMCount; ui++)
    {
        NiShadowMap* pkShadowMap = GetOwnedShadowMap(ui);

        if (pkShadowMap->GetTextureType() == NiShadowMap::TT_SINGLE)
        {
            NiShadowRenderClick* pkRenderClick = pkShadowMap->GetRenderClick();
            if (pkRenderClick && pkRenderClick->IsDirty())
                return true;
        }
        else
        {
            NiShadowCubeMap* pkShadowCubeMap = 
                NiDynamicCast(NiShadowCubeMap, pkShadowMap);
            for (unsigned int uiIdx = 0; 
                uiIdx < pkShadowCubeMap->GetNumRenderClicks(); uiIdx++)
            {
                NiShadowRenderClick* pkRenderClick = 
                    pkShadowCubeMap->GetRenderClick((unsigned char)uiIdx);
                if (pkRenderClick && pkRenderClick->IsDirty())
                    return true;
            }
        }
    }

    SetBit(false, DIRTY_SHADOWMAP);
    return false;
}

bool NiShadowGenerator::SingleShadowMapAssignmentCallback(
    NiShadowGenerator* pkGenerator, NiRenderObject*, 
    NiShadowMap* pkShadowMap, unsigned int uiSMIndex)
{
    NIASSERT(pkGenerator);
    if (uiSMIndex > 0)
        return false;

    // Directly assign the NiShadowMap to extra data since we know this is the
    // only NiShadowMap that will ever be used for the generator.
    pkGenerator->SetExtraData((void*)pkShadowMap);
    return true;
}

NiShadowMap* NiShadowGenerator::SingleShadowMapRetrievalCallback(
    NiShadowGenerator* pkGenerator, NiRenderObject*, 
    unsigned int uiSMIndex)
{
    NIASSERT(pkGenerator);

    if (uiSMIndex != AUTO_DETERMINE_SM_INDEX && uiSMIndex > 0)
        return NULL;

    // The NiShadowMap is directly stored in the extra data since we know that
    // the generator will only have one NiShadowMap.
    return (NiShadowMap*)pkGenerator->GetExtraData();
}

NiShadowMap* NiShadowGenerator::SingleShadowMapGetOwnedCallback(
    NiShadowGenerator* pkGenerator, unsigned int uiIndex)
{
    NIASSERT(pkGenerator);

    if (uiIndex > 0)
        return NULL;
    
    return (NiShadowMap*)pkGenerator->m_pvExtraData;
}

unsigned int NiShadowGenerator::SingleShadowMapCountCallback(
    NiShadowGenerator* pkGenerator)
{
    NIASSERT(pkGenerator);

    if (pkGenerator->m_pvExtraData)
        return 1;
    
    return 0;
}

void NiShadowGenerator::SingleShadowMapCleanupCallback(
    NiShadowGenerator* pkGenerator)
{
    NIASSERT(pkGenerator);

    pkGenerator->SetExtraData(NULL);
}

bool NiShadowGenerator::DefaultGetShaderConstantCallback(void* pvData, 
    unsigned int uiDataSize, 
    NiShadowGenerator* pkGenerator, 
    NiRenderObject*, unsigned int, 
    NiShaderConstantMap::ObjectMappings eMapping, 
    const NiPropertyState* pkState, const NiDynamicEffectState*, 
    const NiTransform&, const NiBound&, unsigned int)
{
    NI_UNUSED_ARG(uiDataSize);
    // Only single register shader constants supported by callback.
    NIASSERT(uiDataSize >= 4 * sizeof(float));

    float* pfData = (float*) pvData;

    switch (eMapping)    
    {
        case NiShaderConstantMap::SCM_OBJ_SHADOWBIAS:
        {
            float fDepthBias = pkGenerator->GetDepthBias();

            // If we are rendering backfaces and the stencil draw mode is set
            // to DRAW_BOTH, the default depth bias should be used as if we
            // were not rendering backfaces. If the depth bias is not the
            // default, don't change it.
            if (pkState->GetStencil()->GetDrawMode() ==
                    NiStencilProperty::DRAW_BOTH &&
                pkGenerator->GetRenderBackfaces() &&
                pkGenerator->IsDepthBiasDefault())
            {
                fDepthBias = pkGenerator->GetShadowTechnique()
                    ->GetDefaultDepthBias(ConvertLightType(
                    pkGenerator->GetAssignedDynamicEffect()->GetEffectType()),
                    false);
            }

            pfData[0] = fDepthBias;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return true;
        }
        case NiShaderConstantMap::SCM_OBJ_SHADOW_VSM_POWER_EPSILON:
        {
            pfData[0] = 10.0f;
            pfData[1] = 0.001f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return true;
        }

        default:
#ifdef NIDEBUG
        {
            char acString[256];
            NiSprintf(acString, 256, "Constant \"%d\" is not supported.\n",
                eMapping);
            NiOutputDebugString(acString);
        }
#endif
        return false;
        break;

    }
}

bool NiShadowGenerator::RegisterStreamables(NiStream& kStream)
{
    if (!NiObject::RegisterStreamables(kStream))
        return false;

    return kStream.RegisterFixedString(m_pkShadowTechnique->GetName());
}

void NiShadowGenerator::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);

    // Save Name
    kStream.SaveFixedString(m_pkShadowTechnique->GetName());

    // Save Flags
    NiStreamSaveBinary(kStream, m_uFlags);
    
    // Save unaffected shadow caster list
    unsigned int uiCasterCount = m_kUnaffectedCasterList.GetSize();
    NiStreamSaveBinary(kStream, uiCasterCount);
    NiTListIterator kIter = m_kUnaffectedCasterList.GetHeadPos();
    while (kIter)
    {
        kStream.SaveLinkID(m_kUnaffectedCasterList.GetNext(kIter));
    }

    // Save unaffected shadow receivers list
    unsigned int uiUnaffectedCount = m_kUnaffectedReceiverList.GetSize();
    NiStreamSaveBinary(kStream, uiUnaffectedCount);
    kIter = m_kUnaffectedReceiverList.GetHeadPos();
    while (kIter)
    {
        kStream.SaveLinkID(m_kUnaffectedReceiverList.GetNext(kIter));
    }

    // Save dynamic effect.
    kStream.SaveLinkID(m_pkDynEffect);

    // Save depth bias.
    NiStreamSaveBinary(kStream, m_fDepthBias);

    // Save size hint.
    NiStreamSaveBinary(kStream, m_usSizeHint);

    // Save tweakable frustum settings
    NiStreamSaveBinary(kStream, m_fNearClippingDist);
    NiStreamSaveBinary(kStream, m_fFarClippingDist);
    NiStreamSaveBinary(kStream, m_fDirLightFrustumWidth);
}
