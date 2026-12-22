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
