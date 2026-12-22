#define NIFLOODGATE_NO_STATIC_OBJECT 1
#include "NiMeshPCH.h"
#include "NiMesh.h"
#include "NiDataStreamLock.h"
#include "NiDataStreamPrimitiveLock.h"

NiDataStreamPrimitiveLock::NiDataStreamPrimitiveLock(NiMesh* pkMesh,
    NiUInt8 uiLockMask) : m_pkRef(NULL), m_uiSubmeshCount(0),
    m_eType(NiPrimitiveType::PRIMITIVE_MAX)
{
    NIASSERT(pkMesh != NULL);
    m_eType = pkMesh->GetPrimitiveType();
    m_uiSubmeshCount = pkMesh->GetSubmeshCount();

    if (pkMesh->FindStreamRefAndElementBySemantic(NiCommonSemantics::INDEX(),
        0, NiDataStreamElement::F_UNKNOWN, m_pkRef, m_kElement))
    {
        NIASSERT(m_pkRef->GetElementDescCount() == 1);

        m_bIndexed = true;
        m_uiLockType = uiLockMask;

        if (m_pkRef)
        {
            NiDataStream* pkDS = m_pkRef->GetDataStream();
            if (pkDS)
                m_pcBuffer = (char*)pkDS->Lock(m_uiLockType);
        }
    }
    else
    {
        m_pkRef = pkMesh->GetFirstUsageVertexPerVertexStreamRef();

        NIASSERT(m_pkRef && m_pkRef->GetDataStream());
        m_bIndexed = false;
        m_uiLockType = uiLockMask;
        m_pcBuffer = NULL;
    }

    NIASSERT(m_pkRef);
}
