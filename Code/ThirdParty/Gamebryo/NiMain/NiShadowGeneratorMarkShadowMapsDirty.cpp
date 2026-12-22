// Recovered from the Gamebryo 2.6 NiMain implementation.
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
