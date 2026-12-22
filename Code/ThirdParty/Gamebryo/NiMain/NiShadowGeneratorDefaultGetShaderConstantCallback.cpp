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
