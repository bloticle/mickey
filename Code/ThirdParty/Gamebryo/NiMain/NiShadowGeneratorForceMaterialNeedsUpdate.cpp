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
