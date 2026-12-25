// Converts pre-pose-version stream controllers and recursively visits scene nodes.
// Method bodies are adapted from Gamebryo 2.6 NiOldAnimationConverter.cpp.
#include "NiAnimationPCH.h"
#include "NiOldAnimationConverter.h"

void NiOldAnimationConverter::Convert(NiStream& kStream,
    NiTLargeObjectArray<NiObjectPtr>& kTopObjects)
{
    // If this file is new enough, then it is already correct.
    // On Wii retail, NiStream::m_uiNifFileVersion sits at +0x18 (+4 vs stock 2.6 headers).
    unsigned int uiFileVersion =
        *reinterpret_cast<const unsigned int*>(
            reinterpret_cast<const unsigned char*>(&kStream) + 0x18);
    if (uiFileVersion >= NiAnimationConstants::GetPoseVersion())
    {
        return;
    }

    for (unsigned int i = 0; i < kTopObjects.GetSize(); i++)
    {
        NiObject* pkObject = kTopObjects.GetAt(i);
        if (NiIsKindOf(NiObjectNET, pkObject))
        {
            RecurseScene(kStream, (NiObjectNET*)pkObject);
        }
    }
}

void NiOldAnimationConverter::RecurseScene(NiStream& kStream,
    NiObjectNET* pkObject)
{
    if (pkObject == NULL)
    {
        return;
    }

    if (NiIsKindOf(NiAVObject, pkObject))
    {
        // Keep the next link because removing a controller can change the list.
        NiTimeController* pkController = pkObject->GetControllers();
        NiTimeController* pkNextController = NULL;
        while (pkController != NULL)
        {
            pkNextController = pkController->GetNext();
            if (NiIsKindOf(NiMultiTargetTransformController, pkController))
            {
                // Sequence pose handlers address scene nodes directly now.
                pkObject->RemoveController(pkController);

                bool bSelectiveUpdate, bRigid;
                ((NiAVObject*)pkObject)->SetSelectiveUpdateFlags(
                    bSelectiveUpdate, true, bRigid);
            }

            pkController = pkNextController;
        }

        // Property-controller traversal is not needed for stream conversion.
        // Recurse into the children of nodes to convert the full scene.
        if (NiIsKindOf(NiNode, pkObject))
        {
            NiNode* pkNode = (NiNode*)pkObject;
            for (unsigned int ui = 0; ui < pkNode->GetArrayCount(); ui++)
            {
                RecurseScene(kStream, pkNode->GetAt(ui));
            }
        }
    }
}
