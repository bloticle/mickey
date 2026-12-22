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
