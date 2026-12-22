#include "NiMeshPCH.h"
#include "NiDataStreamFactory.h"
#include "NiToolDataStream.h"

NiDataStream* NiDataStreamFactory::CreateDataStream(
    const NiDataStreamElementSet& kElements,
    NiUInt32 uiCount,
    NiUInt8 uiAccessMask,
    NiDataStream::Usage eUsage,
    bool bForceCreateToolDS)
{
    NiDataStreamFactory* pkFactory = NiDataStream::GetFactory();

    if (pkFactory && pkFactory->GetCallback())
        (*pkFactory->GetCallback())(uiAccessMask, eUsage);

    if (NiDataStream::IsAccessRequestValid(uiAccessMask, eUsage))
    {
        if (pkFactory && !bForceCreateToolDS)
        {
            return pkFactory->CreateDataStreamImpl(
                kElements, uiCount, uiAccessMask, eUsage);
        }

        return NiNew NiToolDataStream(
            kElements, uiCount, uiAccessMask, eUsage);
    }

    return NULL;
}

NiDataStream* NiDataStreamFactory::CreateDataStream(
    NiUInt8 uiAccessMask,
    NiDataStream::Usage eUsage,
    bool bForceCreateToolDS,
    bool bCanOverrideAccessMask)
{
    NiDataStreamFactory* pkFactory = NiDataStream::GetFactory();

    if (bCanOverrideAccessMask && pkFactory && pkFactory->GetCallback())
        (*pkFactory->GetCallback())(uiAccessMask, eUsage);

    if (NiDataStream::IsAccessRequestValid(uiAccessMask, eUsage))
    {
        if (pkFactory && !bForceCreateToolDS)
        {
            return pkFactory->CreateDataStreamImpl(
                uiAccessMask, eUsage, bCanOverrideAccessMask);
        }

        return NiNew NiToolDataStream(uiAccessMask, eUsage);
    }

    return NULL;
}
