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
