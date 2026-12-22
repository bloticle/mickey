#define NIFLOODGATE_NO_STATIC_OBJECT 1
#include "NiMeshPCH.h"
#include "NiMesh.h"
#include "NiDataStreamElementLock.h"

NiDataStreamElementLock::NiDataStreamElementLock(NiMesh* pkMesh,
    const NiFixedString& kSemantic, NiUInt32 uiSemanticIndex,
    NiDataStreamElement::Format eFormat, NiUInt8 uiLockMask) :
    m_pkRef(NULL), m_uiSubmeshCount(0), m_pcBuffer(NULL), m_uiLockType(0)
{
    if (pkMesh && pkMesh->FindStreamRefAndElementBySemantic(
        kSemantic, uiSemanticIndex, eFormat, m_pkRef, m_kElement))
    {
        m_uiSubmeshCount = pkMesh->GetSubmeshCount();
        m_uiLockType = uiLockMask;
        if (m_pkRef)
        {
            NiDataStream* pkDS = m_pkRef->GetDataStream();
            if (pkDS)
                m_pcBuffer = (char*)pkDS->Lock(m_uiLockType);
        }
    }
}

NiDataStreamElementLock& NiDataStreamElementLock::operator=(
    const NiDataStreamElementLock& kRHS)
{
    if (this != &kRHS)
    {
        Unlock();

        m_pkRef = kRHS.m_pkRef;
        m_kElement = kRHS.m_kElement;
        m_uiSubmeshCount = kRHS.m_uiSubmeshCount;
        m_pcBuffer = NULL;
        m_uiLockType = kRHS.m_uiLockType;

        if (m_pkRef)
        {
            NiDataStream* pkDS = m_pkRef->GetDataStream();
            if (pkDS)
                m_pcBuffer = (char*)pkDS->Lock(m_uiLockType);
        }
    }
    return *this;
}
