#include "Reflection.h"

using namespace Reflection;

extern "C" {
#ifdef RANGE_HkReflection_hkbBoneIndexArray
extern const Attributes Attributes_806656C8;
extern const char Name_boneIndices[16] = "boneIndices";
extern const ClassMember Members_hkbBoneIndexArray[] = {
    {Name_boneIndices, 0, 0, TypeArray, TypeInt16, 0, None, 12, &Attributes_806656C8},
};
extern const char Name_hkbBoneIndexArray[24] = "hkbBoneIndexArray";
#endif

#ifdef RANGE_HkReflection_hkbBoneWeightArray
extern const Attributes Attributes_80665790;
extern const Class Class_hkbVariableInfo;
extern const Class Class_hkbVariableValueSet;
extern const Class Class_hkbCharacterStringData;
extern const Class Class_hkbMirroredSkeletonInfo;
extern const char Name_boneWeights[16] = "boneWeights";
extern const ClassMember Members_hkbBoneWeightArray[] = {
    {Name_boneWeights, 0, 0, TypeArray, TypeReal, 0, None, 12, &Attributes_80665790},
};
extern const char Name_hkbBoneWeightArray[24] = "hkbBoneWeightArray";
extern const char Name_hkbCharacter[] = "hkbCharacter";
extern const char Name_modelUpMS[] = "modelUpMS";
extern const char Name_modelForwardMS[] = "modelForwardMS";
extern const char Name_modelRightMS[] = "modelRightMS";
extern const char Name_characterPropertyInfos[] = "characterPropertyInfos";
extern const char Name_numBonesPerLod[20] = "numBonesPerLod";
extern const char Name_characterPropertyValues[] = "characterPropertyValues";
extern const char Name_scale[] = "scale";
extern const char Name_stringData[] = "stringData";
extern const char Name_mirroredSkeletonInfo[28] = "mirroredSkeletonInfo";
extern const ClassMember Members_hkbCharacterData[] = {
    {Name_modelUpMS, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
    {Name_modelForwardMS, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
    {Name_modelRightMS, 0, 0, TypeVector4, TypeVoid, 0, None, 48, 0},
    {Name_characterPropertyInfos, &Class_hkbVariableInfo, 0, TypeArray, TypeStruct, 0, None, 64, 0},
    {Name_numBonesPerLod, 0, 0, TypeArray, TypeInt32, 0, None, 76, 0},
    {Name_characterPropertyValues, &Class_hkbVariableValueSet, 0, TypePointer, TypeStruct, 0, None, 88, 0},
    {Name_scale, 0, 0, TypeReal, TypeVoid, 0, None, 92, 0},
    {Name_stringData, &Class_hkbCharacterStringData, 0, TypePointer, TypeStruct, 0, None, 96, 0},
    {Name_mirroredSkeletonInfo, &Class_hkbMirroredSkeletonInfo, 0, TypePointer, TypeStruct, 0, None, 100, 0},
};
#endif

#ifdef RANGE_HkReflection_hkbCharacterSetup
extern const Class Class_hkaSkeletonMapper;
extern const Class Class_80710530;
extern const Class Class_hkbCharacterData;
extern const char Name_retargetingSkeletonMappers[] = "retargetingSkeletonMappers";
extern const char Name_animationSkeleton[] = "animationSkeleton";
extern const char Name_ragdollSkeleton[] = "ragdollSkeleton";
extern const char Name_ragdollToAnimationSkeletonMapper[] = "ragdollToAnimationSkeletonMapper";
extern const char Name_animationToRagdollSkeletonMapper[] = "animationToRagdollSkeletonMapper";
extern const char Name_data[] = "data";
extern const char Name_mirroredSkeleton[24] = "mirroredSkeleton";
extern const ClassMember Members_hkbCharacterSetup[] = {
    {Name_retargetingSkeletonMappers, &Class_hkaSkeletonMapper, 0, TypeArray, TypePointer, 0, None, 8, 0},
    {Name_animationSkeleton, &Class_80710530, 0, TypePointer, TypeStruct, 0, None, 20, 0},
    {Name_ragdollSkeleton, &Class_80710530, 0, TypePointer, TypeStruct, 0, None, 24, 0},
    {Name_ragdollToAnimationSkeletonMapper, &Class_hkaSkeletonMapper, 0, TypePointer, TypeStruct, 0, None, 28, 0},
    {Name_animationToRagdollSkeletonMapper, &Class_hkaSkeletonMapper, 0, TypePointer, TypeStruct, 0, None, 32, 0},
    {Name_data, &Class_hkbCharacterData, 0, TypePointer, TypeStruct, 0, None, 36, 0},
    {Name_mirroredSkeleton, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 40, 0},
};
extern const char Name_hkbCharacterSetup[24] = "hkbCharacterSetup";
extern const char Name_deformableSkinNames[] = "deformableSkinNames";
extern const char Name_rigidSkinNames[] = "rigidSkinNames";
extern const char Name_animationNames[] = "animationNames";
extern const char Name_animationFilenames[] = "animationFilenames";
extern const char Name_characterPropertyNames[] = "characterPropertyNames";
extern const char Name_retargetingSkeletonMapperFilenames[] = "retargetingSkeletonMapperFilenames";
extern const char Name_lodNames[] = "lodNames";
extern const char Name_name[] = "name";
extern const char Name_rigName[] = "rigName";
extern const char Name_ragdollName[] = "ragdollName";
extern const char Name_behaviorFilename[] = "behaviorFilename";
extern const ClassMember Members_hkbCharacterStringData[] = {
    {Name_deformableSkinNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 8, 0},
    {Name_rigidSkinNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 20, 0},
    {Name_animationNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 32, 0},
    {Name_animationFilenames, 0, 0, TypeArray, TypeStringPtr, 0, None, 44, 0},
    {Name_characterPropertyNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 56, 0},
    {Name_retargetingSkeletonMapperFilenames, 0, 0, TypeArray, TypeStringPtr, 0, None, 68, 0},
    {Name_lodNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 80, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 92, 0},
    {Name_rigName, 0, 0, TypeStringPtr, TypeVoid, 0, None, 96, 0},
    {Name_ragdollName, 0, 0, TypeStringPtr, TypeVoid, 0, None, 100, 0},
    {Name_behaviorFilename, 0, 0, TypeStringPtr, TypeVoid, 0, None, 104, 0},
};
extern const char Name_hkbCharacterStringData[24] = "hkbCharacterStringData";
#endif

#ifdef RANGE_HkReflection_mirrorAxisMembers
extern const Attributes Attributes_80665D10;
extern const Attributes Attributes_80665D28;
extern const char Name_mirrorAxis[] = "mirrorAxis";
extern const char Name_bonePairMap[] = "bonePairMap";
extern const ClassMember Members_hkbMirroredSkeletonInfo[] = {
    {Name_mirrorAxis, 0, 0, TypeVector4, TypeVoid, 0, None, 16, &Attributes_80665D10},
    {Name_bonePairMap, 0, 0, TypeArray, TypeInt16, 0, None, 32, &Attributes_80665D28},
};
#endif

#ifdef RANGE_HkReflection_hkbExpressionCondition
extern const Attributes Attributes_80665E00;
extern const Class Class_80712418;
extern const char Name_expression[] = "expression";
extern const char Name_compiledExpressionSet[] = "compiledExpressionSet";
extern const char Name_compileExpression[] = "compileExpression";
extern const ClassMember Members_hkbExpressionCondition[] = {
    {Name_expression, 0, 0, TypeStringPtr, TypeVoid, 0, None, 8, &Attributes_80665E00},
    {Name_compiledExpressionSet, &Class_80712418, 0, TypePointer, TypeStruct, 0, None, 12, 0},
    {Name_compileExpression, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 16, 0},
};
extern const char Name_hkbExpressionCondition[24] = "hkbExpressionCondition";
#endif

#ifdef RANGE_HkReflection_hkbStringCondition
extern const Attributes Attributes_80665F00;
extern const Class Class_hkbGeneratorOutputListener;
extern const Class Class_hkbProjectData;
extern const char Name_conditionString[] = "conditionString";
extern const ClassMember Members_hkbStringCondition[] = {
    {Name_conditionString, 0, 0, TypeStringPtr, TypeVoid, 0, None, 8, &Attributes_80665F00},
};
extern const char Name_hkbStringCondition[24] = "hkbStringCondition";
extern const char Name_hkbCondition[] = "hkbCondition";
extern const char Name_character[] = "character";
extern const char Name_behavior[] = "behavior";
extern const char Name_nodeToIndexMap[] = "nodeToIndexMap";
extern const char Name_eventQueue[16] = "eventQueue";
extern const char Name_generatorOutputListener[] = "generatorOutputListener";
extern const char Name_updateActiveNodes[] = "updateActiveNodes";
extern const char Name_eventTriggeredTransition[] = "eventTriggeredTransition";
extern const char Name_optimizeUpdateActiveNodes[] = "optimizeUpdateActiveNodes";
extern const char Name_projectData[] = "projectData";
extern const char Name_world[] = "world";
extern const char Name_attachmentManager[] = "attachmentManager";
extern const char Name_animationCache[20] = "animationCache";
extern const ClassMember Members_hkbContext[] = {
    {Name_character, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 0, 0},
    {Name_behavior, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 4, 0},
    {Name_nodeToIndexMap, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 8, 0},
    {Name_eventQueue, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 12, 0},
    {Name_generatorOutputListener, &Class_hkbGeneratorOutputListener, 0, TypePointer, TypeStruct, 0, None, 16, 0},
    {Name_updateActiveNodes, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 20, 0},
    {Name_eventTriggeredTransition, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 21, 0},
    {Name_optimizeUpdateActiveNodes, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 22, 0},
    {Name_projectData, &Class_hkbProjectData, 0, TypePointer, TypeStruct, 0, None, 24, 0},
    {Name_world, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 28, 0},
    {Name_attachmentManager, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 32, 0},
    {Name_animationCache, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 36, 0},
};
extern const char Name_hkbContext[16] = "hkbContext";
#endif

#ifdef RANGE_HkReflection_FLAG_SILENT
extern const char Name_FLAG_SILENT[16] = "FLAG_SILENT";
extern const char Name_FLAG_SYNC_POINT[] = "FLAG_SYNC_POINT";
extern const EnumItem Items_FLAG_SILENT[] = {
    {1, Name_FLAG_SILENT},
    {2, Name_FLAG_SYNC_POINT},
};
extern const char Name_Flags[8] = "Flags";
#endif

#ifdef RANGE_HkReflection_hkbBehaviorReferenceGenerator
extern const Attributes Attributes_80666610;
extern const char Name_behaviorName[] = "behaviorName";
extern const char Name_behavior[16] = "behavior";
extern const ClassMember Members_hkbBehaviorReferenceGenerator[] = {
    {Name_behaviorName, 0, 0, TypeStringPtr, TypeVoid, 0, None, 24, &Attributes_80666610},
    {Name_behavior, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 28, 0},
};
extern const char Name_hkbBehaviorReferenceGenerator[32] = "hkbBehaviorReferenceGenerator";
#endif

#ifdef RANGE_HkReflection_MODE_SINGLE_PLAY
extern const char Name_MODE_SINGLE_PLAY[] = "MODE_SINGLE_PLAY";
extern const char Name_MODE_LOOPING[] = "MODE_LOOPING";
extern const char Name_MODE_USER_CONTROLLED[] = "MODE_USER_CONTROLLED";
extern const char Name_MODE_PING_PONG[] = "MODE_PING_PONG";
extern const char Name_MODE_COUNT[] = "MODE_COUNT";
extern const EnumItem Items_MODE_SINGLE_PLAY[] = {
    {0, Name_MODE_SINGLE_PLAY},
    {1, Name_MODE_LOOPING},
    {2, Name_MODE_USER_CONTROLLED},
    {3, Name_MODE_PING_PONG},
    {4, Name_MODE_COUNT},
};
extern const char Name_FLAG_CONTINUE_MOTION_AT_END[] = "FLAG_CONTINUE_MOTION_AT_END";
extern const char Name_FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE[] = "FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE";
extern const char Name_FLAG_MIRROR[] = "FLAG_MIRROR";
extern const char Name_FLAG_FORCE_DENSE_POSE[] = "FLAG_FORCE_DENSE_POSE";
extern const char Name_FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS[] = "FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS";
extern const char Name_FLAG_IGNORE_MOTION[] = "FLAG_IGNORE_MOTION";
extern const EnumItem Items_FLAG_CONTINUE_MOTION_AT_END[] = {
    {1, Name_FLAG_CONTINUE_MOTION_AT_END},
    {2, Name_FLAG_SYNC_HALF_CYCLE_IN_PING_PONG_MODE},
    {4, Name_FLAG_MIRROR},
    {8, Name_FLAG_FORCE_DENSE_POSE},
    {16, Name_FLAG_DONT_CONVERT_ANNOTATIONS_TO_TRIGGERS},
    {32, Name_FLAG_IGNORE_MOTION},
};
extern const char Name_PlaybackMode[] = "PlaybackMode";
extern const char Name_ClipFlags[16] = "ClipFlags";
extern const ClassEnum Enum_PlaybackMode[] = {
    {Name_PlaybackMode, Items_MODE_SINGLE_PLAY, 5, 0, 0},
    {Name_ClipFlags, Items_FLAG_CONTINUE_MOTION_AT_END, 6, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkbManualSelectorGenerator
extern const Class Class_hkbGenerator;
extern const Attributes Attributes_806674B8;
extern const Attributes Attributes_80667500;
extern const char Name_generators[] = "generators";
extern const char Name_selectedGeneratorIndex[] = "selectedGeneratorIndex";
extern const char Name_currentGeneratorIndex[28] = "currentGeneratorIndex";
extern const ClassMember Members_hkbManualSelectorGenerator[] = {
    {Name_generators, &Class_hkbGenerator, 0, TypeArray, TypePointer, 0, None, 24, &Attributes_806674B8},
    {Name_selectedGeneratorIndex, 0, 0, TypeInt8, TypeVoid, 0, None, 36, &Attributes_80667500},
    {Name_currentGeneratorIndex, 0, 0, TypeInt8, TypeVoid, 0, None, 37, 0},
};
extern const char Name_hkbManualSelectorGenerator[32] = "hkbManualSelectorGenerator";
#endif

#ifdef RANGE_HkReflection_hkbModifierGenerator
extern const Class Class_hkbModifier;
extern const Class Class_hkbGenerator;
extern const char Name_modifier[] = "modifier";
extern const char Name_generator[] = "generator";
extern const ClassMember Members_hkbModifierGenerator[] = {
    {Name_modifier, &Class_hkbModifier, 0, TypePointer, TypeStruct, 0, None, 24, 0},
    {Name_generator, &Class_hkbGenerator, 0, TypePointer, TypeStruct, 0, None, 28, 0},
};
extern const char Name_hkbModifierGenerator[24] = "hkbModifierGenerator";
#endif

#ifdef RANGE_HkReflection_registeredGeneratorsMembers
extern const Class Class_hkbRegisteredGenerator;
extern const Attributes Attributes_806679F8;
extern const Class Class_hkbGenerator;
extern const Attributes Attributes_80667AA0;
extern const Attributes Attributes_80667B38;
extern const Attributes Attributes_80667BA8;
extern const Attributes Attributes_80667C38;
extern const Attributes Attributes_80667C90;
extern const Attributes Attributes_80667D08;
extern const Attributes Attributes_80667D60;
extern const Attributes Attributes_80667DE0;
extern const Attributes Attributes_80667E40;
extern const Class Class_80710A50;
extern const Attributes Attributes_80667ED0;
extern const Attributes Attributes_80667F38;
extern const Attributes Attributes_80667FD8;
extern const Attributes Attributes_80668048;
extern const Attributes Attributes_806680A8;
extern const Attributes Attributes_80668108;
extern const char Name_registeredGenerators[] = "registeredGenerators";
extern const char Name_blendToFixPositionGenerator[] = "blendToFixPositionGenerator";
extern const char Name_autoComputeEntryPoints[] = "autoComputeEntryPoints";
extern const char Name_transitionTime[] = "transitionTime";
extern const char Name_useCharacterForward[] = "useCharacterForward";
extern const char Name_characterForward[] = "characterForward";
extern const char Name_targetPosition[] = "targetPosition";
extern const char Name_targetRotation[] = "targetRotation";
extern const char Name_positionTolerance[] = "positionTolerance";
extern const char Name_fixPositionTolerance[] = "fixPositionTolerance";
extern const char Name_fixPositionEvent[] = "fixPositionEvent";
extern const char Name_endFixPositionEventId[] = "endFixPositionEventId";
extern const char Name_useManualSelection[] = "useManualSelection";
extern const char Name_selectedGeneratorIndex[] = "selectedGeneratorIndex";
extern const char Name_entryPosition[] = "entryPosition";
extern const char Name_entryForward[] = "entryForward";
extern const char Name_currentGeneratorIndex[] = "currentGeneratorIndex";
extern const char Name_doLeadInFixup[] = "doLeadInFixup";
extern const char Name_lastTargetPos[] = "lastTargetPos";
extern const char Name_lastTargetRot[] = "lastTargetRot";
extern const char Name_targetLinearDisp[] = "targetLinearDisp";
extern const char Name_targetAngularDisp[] = "targetAngularDisp";
extern const char Name_clipTime[] = "clipTime";
extern const char Name_usingBlendToFixPositionGenerator[] = "usingBlendToFixPositionGenerator";
extern const ClassMember Members_registeredGenerators[] = {
    {Name_registeredGenerators, &Class_hkbRegisteredGenerator, 0, TypeArray, TypePointer, 0, None, 24, &Attributes_806679F8},
    {Name_blendToFixPositionGenerator, &Class_hkbGenerator, 0, TypePointer, TypeStruct, 0, None, 36, &Attributes_80667AA0},
    {Name_autoComputeEntryPoints, 0, 0, TypeBool, TypeVoid, 0, None, 40, &Attributes_80667B38},
    {Name_transitionTime, 0, 0, TypeReal, TypeVoid, 0, None, 44, &Attributes_80667BA8},
    {Name_useCharacterForward, 0, 0, TypeBool, TypeVoid, 0, None, 48, &Attributes_80667C38},
    {Name_characterForward, 0, 0, TypeVector4, TypeVoid, 0, None, 64, &Attributes_80667C90},
    {Name_targetPosition, 0, 0, TypeVector4, TypeVoid, 0, None, 80, &Attributes_80667D08},
    {Name_targetRotation, 0, 0, TypeQuaternion, TypeVoid, 0, None, 96, &Attributes_80667D60},
    {Name_positionTolerance, 0, 0, TypeReal, TypeVoid, 0, None, 112, &Attributes_80667DE0},
    {Name_fixPositionTolerance, 0, 0, TypeReal, TypeVoid, 0, None, 116, &Attributes_80667E40},
    {Name_fixPositionEvent, &Class_80710A50, 0, TypeStruct, TypeVoid, 0, None, 120, &Attributes_80667ED0},
    {Name_endFixPositionEventId, 0, 0, TypeInt32, TypeVoid, 0, None, 128, &Attributes_80667F38},
    {Name_useManualSelection, 0, 0, TypeBool, TypeVoid, 0, None, 132, &Attributes_80667FD8},
    {Name_selectedGeneratorIndex, 0, 0, TypeInt8, TypeVoid, 0, None, 133, &Attributes_80668048},
    {Name_entryPosition, 0, 0, TypeVector4, TypeVoid, 0, None, 144, &Attributes_806680A8},
    {Name_entryForward, 0, 0, TypeVector4, TypeVoid, 0, None, 160, &Attributes_80668108},
    {Name_currentGeneratorIndex, 0, 0, TypeInt8, TypeVoid, 0, SerializeIgnored, 176, 0},
    {Name_doLeadInFixup, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 177, 0},
    {Name_lastTargetPos, 0, 0, TypeVector4, TypeVoid, 0, SerializeIgnored, 192, 0},
    {Name_lastTargetRot, 0, 0, TypeQuaternion, TypeVoid, 0, SerializeIgnored, 208, 0},
    {Name_targetLinearDisp, 0, 0, TypeVector4, TypeVoid, 0, SerializeIgnored, 224, 0},
    {Name_targetAngularDisp, 0, 0, TypeQuaternion, TypeVoid, 0, SerializeIgnored, 240, 0},
    {Name_clipTime, 0, 0, TypeReal, TypeVoid, 0, SerializeIgnored, 256, 0},
    {Name_usingBlendToFixPositionGenerator, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 260, 0},
};
#endif

#ifdef RANGE_HkReflection_generatorMembers
extern const Class Class_hkbGenerator;
extern const Attributes Attributes_80668668;
extern const Attributes Attributes_806686A0;
extern const Attributes Attributes_806686D8;
extern const char Name_generator[] = "generator";
extern const char Name_relativePosition[] = "relativePosition";
extern const char Name_relativeDirection[24] = "relativeDirection";
extern const ClassMember Members_hkbRegisteredGenerator[] = {
    {Name_generator, &Class_hkbGenerator, 0, TypePointer, TypeStruct, 0, None, 12, &Attributes_80668668},
    {Name_relativePosition, 0, 0, TypeVector4, TypeVoid, 0, None, 16, &Attributes_806686A0},
    {Name_relativeDirection, 0, 0, TypeVector4, TypeVoid, 0, None, 32, &Attributes_806686D8},
};
#endif

#ifdef RANGE_HkReflection_hkbReferencePoseGenerator
extern const char Name_skeleton[16] = "skeleton";
extern const ClassMember Members_hkbReferencePoseGenerator[] = {
    {Name_skeleton, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 24, 0},
};
extern const char Name_hkbReferencePoseGenerator[32] = "hkbReferencePoseGenerator";
#endif

#ifdef RANGE_HkReflection_sendToAttacherOnAttachMembers
extern const Class Class_80710A50;
extern const Attributes Attributes_80668918;
extern const Attributes Attributes_80668978;
extern const Attributes Attributes_806689D8;
extern const Attributes Attributes_80668A38;
extern const Class Class_80710610;
extern const Attributes Attributes_80668AA8;
extern const Class Class_hkbHandle;
extern const Attributes Attributes_80668B00;
extern const Attributes Attributes_80668B58;
extern const Attributes Attributes_80668BB0;
extern const char Name_sendToAttacherOnAttach[] = "sendToAttacherOnAttach";
extern const char Name_sendToAttacheeOnAttach[] = "sendToAttacheeOnAttach";
extern const char Name_sendToAttacherOnDetach[] = "sendToAttacherOnDetach";
extern const char Name_sendToAttacheeOnDetach[] = "sendToAttacheeOnDetach";
extern const char Name_attachmentSetup[] = "attachmentSetup";
extern const char Name_attacherHandle[] = "attacherHandle";
extern const char Name_attacheeHandle[] = "attacheeHandle";
extern const char Name_attacheeLayer[] = "attacheeLayer";
extern const char Name_attacheeRB[] = "attacheeRB";
extern const char Name_oldMotionType[] = "oldMotionType";
extern const char Name_oldFilterInfo[] = "oldFilterInfo";
extern const char Name_attachment[] = "attachment";
extern const ClassMember Members_sendToAttacherOnAttach[] = {
    {Name_sendToAttacherOnAttach, &Class_80710A50, 0, TypeStruct, TypeVoid, 0, None, 28, &Attributes_80668918},
    {Name_sendToAttacheeOnAttach, &Class_80710A50, 0, TypeStruct, TypeVoid, 0, None, 36, &Attributes_80668978},
    {Name_sendToAttacherOnDetach, &Class_80710A50, 0, TypeStruct, TypeVoid, 0, None, 44, &Attributes_806689D8},
    {Name_sendToAttacheeOnDetach, &Class_80710A50, 0, TypeStruct, TypeVoid, 0, None, 52, &Attributes_80668A38},
    {Name_attachmentSetup, &Class_80710610, 0, TypePointer, TypeStruct, 0, None, 60, &Attributes_80668AA8},
    {Name_attacherHandle, &Class_hkbHandle, 0, TypePointer, TypeStruct, 0, None, 64, &Attributes_80668B00},
    {Name_attacheeHandle, &Class_hkbHandle, 0, TypePointer, TypeStruct, 0, None, 68, &Attributes_80668B58},
    {Name_attacheeLayer, 0, 0, TypeInt32, TypeVoid, 0, None, 72, &Attributes_80668BB0},
    {Name_attacheeRB, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 76, 0},
    {Name_oldMotionType, 0, 0, TypeEnum, TypeUint8, 0, SerializeIgnored, 80, 0},
    {Name_oldFilterInfo, 0, 0, TypeInt32, TypeVoid, 0, SerializeIgnored, 84, 0},
    {Name_attachment, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 88, 0},
};
#endif

#ifdef RANGE_HkReflection_translationOutMembers
extern const Attributes Attributes_80668F60;
extern const Attributes Attributes_80668FB0;
extern const Attributes Attributes_80669000;
extern const Attributes Attributes_80669050;
extern const Attributes Attributes_806690A0;
extern const Attributes Attributes_806690F0;
extern const Attributes Attributes_80669150;
extern const Attributes Attributes_806691B0;
extern const Attributes Attributes_80669210;
extern const char Name_translationOut[] = "translationOut";
extern const char Name_rotationOut[16] = "rotationOut";
extern const char Name_leftTranslation[] = "leftTranslation";
extern const char Name_leftRotation[] = "leftRotation";
extern const char Name_rightTranslation[] = "rightTranslation";
extern const char Name_rightRotation[] = "rightRotation";
extern const char Name_invertLeftTransform[] = "invertLeftTransform";
extern const char Name_invertRightTransform[] = "invertRightTransform";
extern const char Name_invertResult[] = "invertResult";
extern const ClassMember Members_hkbCombineTransformsModifier[] = {
    {Name_translationOut, 0, 0, TypeVector4, TypeVoid, 0, None, 32, &Attributes_80668F60},
    {Name_rotationOut, 0, 0, TypeQuaternion, TypeVoid, 0, None, 48, &Attributes_80668FB0},
    {Name_leftTranslation, 0, 0, TypeVector4, TypeVoid, 0, None, 64, &Attributes_80669000},
    {Name_leftRotation, 0, 0, TypeQuaternion, TypeVoid, 0, None, 80, &Attributes_80669050},
    {Name_rightTranslation, 0, 0, TypeVector4, TypeVoid, 0, None, 96, &Attributes_806690A0},
    {Name_rightRotation, 0, 0, TypeQuaternion, TypeVoid, 0, None, 112, &Attributes_806690F0},
    {Name_invertLeftTransform, 0, 0, TypeBool, TypeVoid, 0, None, 128, &Attributes_80669150},
    {Name_invertRightTransform, 0, 0, TypeBool, TypeVoid, 0, None, 129, &Attributes_806691B0},
    {Name_invertResult, 0, 0, TypeBool, TypeVoid, 0, None, 130, &Attributes_80669210},
};
#endif

#ifdef RANGE_HkReflection_EVENT_MODE_SEND_ONCE
extern const char Name_EVENT_MODE_SEND_ONCE[] = "EVENT_MODE_SEND_ONCE";
extern const char Name_EVENT_MODE_SEND_ON_TRUE[] = "EVENT_MODE_SEND_ON_TRUE";
extern const char Name_EVENT_MODE_SEND_ON_FALSE_TO_TRUE[] = "EVENT_MODE_SEND_ON_FALSE_TO_TRUE";
extern const char Name_EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE[44] = "EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE";
extern const EnumItem Items_EVENT_MODE_SEND_ONCE[] = {
    {0, Name_EVENT_MODE_SEND_ONCE},
    {1, Name_EVENT_MODE_SEND_ON_TRUE},
    {2, Name_EVENT_MODE_SEND_ON_FALSE_TO_TRUE},
    {3, Name_EVENT_MODE_SEND_EVERY_FRAME_ONCE_TRUE},
};
extern const char Name_ExpressionEventMode[] = "ExpressionEventMode";
extern const ClassEnum Enum_ExpressionEventMode[] = {
    {Name_ExpressionEventMode, Items_EVENT_MODE_SEND_ONCE, 4, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_HANDLE_CHANGE_MODE_ABRUPT
extern const char Name_HANDLE_CHANGE_MODE_ABRUPT[] = "HANDLE_CHANGE_MODE_ABRUPT";
extern const char Name_HANDLE_CHANGE_MODE_CONSTANT_VELOCITY[44] = "HANDLE_CHANGE_MODE_CONSTANT_VELOCITY";
extern const EnumItem Items_HANDLE_CHANGE_MODE_ABRUPT[] = {
    {0, Name_HANDLE_CHANGE_MODE_ABRUPT},
    {1, Name_HANDLE_CHANGE_MODE_CONSTANT_VELOCITY},
};
extern const char Name_HandleChangeMode[] = "HandleChangeMode";
extern const ClassEnum Enum_HandleChangeMode[] = {
    {Name_HandleChangeMode, Items_HANDLE_CHANGE_MODE_ABRUPT, 2, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_activateEventIdMembers
extern const Attributes Attributes_8066A2F8;
extern const Attributes Attributes_8066A350;
extern const Attributes Attributes_8066A3C0;
extern const char Name_activateEventId[] = "activateEventId";
extern const char Name_deactivateEventId[24] = "deactivateEventId";
extern const char Name_activeByDefault[] = "activeByDefault";
extern const char Name_isActive[16] = "isActive";
extern const ClassMember Members_hkbEventDrivenModifier[] = {
    {Name_activateEventId, 0, 0, TypeInt32, TypeVoid, 0, None, 32, &Attributes_8066A2F8},
    {Name_deactivateEventId, 0, 0, TypeInt32, TypeVoid, 0, None, 36, &Attributes_8066A350},
    {Name_activeByDefault, 0, 0, TypeBool, TypeVoid, 0, None, 40, &Attributes_8066A3C0},
    {Name_isActive, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 41, 0},
};
#endif

#ifdef RANGE_HkReflection_EVENT_MODE_SEND_ON_ENTER_RANGE
extern const char Name_EVENT_MODE_SEND_ON_ENTER_RANGE[] = "EVENT_MODE_SEND_ON_ENTER_RANGE";
extern const char Name_EVENT_MODE_SEND_WHEN_IN_RANGE[] = "EVENT_MODE_SEND_WHEN_IN_RANGE";
extern const EnumItem Items_EVENT_MODE_SEND_ON_ENTER_RANGE[] = {
    {0, Name_EVENT_MODE_SEND_ON_ENTER_RANGE},
    {1, Name_EVENT_MODE_SEND_WHEN_IN_RANGE},
};
extern const char Name_EventRangeMode[16] = "EventRangeMode";
#endif

#ifdef RANGE_HkReflection_hkbModifierList
extern const Class Class_hkbModifier;
extern const Attributes Attributes_8066A9A0;
extern const char Name_modifiers[16] = "modifiers";
extern const ClassMember Members_hkbModifierList[] = {
    {Name_modifiers, &Class_hkbModifier, 0, TypeArray, TypePointer, 0, None, 28, &Attributes_8066A9A0},
};
extern const char Name_hkbModifierList[] = "hkbModifierList";
#endif

#ifdef RANGE_HkReflection_hkbMirrorModifier
extern const Attributes Attributes_8066B378;
extern const char Name_isAdditive[16] = "isAdditive";
extern const ClassMember Members_hkbMirrorModifier[] = {
    {Name_isAdditive, 0, 0, TypeBool, TypeVoid, 0, None, 28, &Attributes_8066B378},
};
extern const char Name_hkbMirrorModifier[24] = "hkbMirrorModifier";
#endif

#ifdef RANGE_HkReflection_SCENE_MODIFIER_ATTACHMENT
extern const char Name_SCENE_MODIFIER_ATTACHMENT[] = "SCENE_MODIFIER_ATTACHMENT";
extern const char Name_SCENE_MODIFIER_PHYSICS[28] = "SCENE_MODIFIER_PHYSICS";
extern const char Name_SCENE_MODIFIER_ATTACHMENT_FIXUP[] = "SCENE_MODIFIER_ATTACHMENT_FIXUP";
extern const EnumItem Items_SCENE_MODIFIER_ATTACHMENT[] = {
    {0, Name_SCENE_MODIFIER_ATTACHMENT},
    {1, Name_SCENE_MODIFIER_PHYSICS},
    {2, Name_SCENE_MODIFIER_ATTACHMENT_FIXUP},
};
extern const char Name_SceneModifier[16] = "SceneModifier";
#endif

#ifdef RANGE_HkReflection_sceneModifierEntriesMembers
extern const Class Class_hkbSceneModifierListSceneModifierEntry;
extern const Attributes Attributes_8066B598;
extern const char Name_sceneModifierEntries[] = "sceneModifierEntries";
extern const ClassMember Members_sceneModifierEntries[] = {
    {Name_sceneModifierEntries, &Class_hkbSceneModifierListSceneModifierEntry, 0, TypeArray, TypeStruct, 0, None, 28, &Attributes_8066B598},
};
#endif

#ifdef RANGE_HkReflection_SENSE_IN_NEARBY_RIGID_BODIES
extern const char Name_SENSE_IN_NEARBY_RIGID_BODIES[] = "SENSE_IN_NEARBY_RIGID_BODIES";
extern const char Name_SENSE_IN_RIGID_BODIES_OUTSIDE_THIS_CHARACTER[] = "SENSE_IN_RIGID_BODIES_OUTSIDE_THIS_CHARACTER";
extern const char Name_SENSE_IN_OTHER_CHARACTER_RIGID_BODIES[] = "SENSE_IN_OTHER_CHARACTER_RIGID_BODIES";
extern const char Name_SENSE_IN_THIS_CHARACTER_RIGID_BODIES[] = "SENSE_IN_THIS_CHARACTER_RIGID_BODIES";
extern const char Name_SENSE_IN_GIVEN_CHARACTER_RIGID_BODIES[] = "SENSE_IN_GIVEN_CHARACTER_RIGID_BODIES";
extern const char Name_SENSE_IN_GIVEN_RIGID_BODY[] = "SENSE_IN_GIVEN_RIGID_BODY";
extern const char Name_SENSE_IN_OTHER_CHARACTER_SKELETON[] = "SENSE_IN_OTHER_CHARACTER_SKELETON";
extern const char Name_SENSE_IN_THIS_CHARACTER_SKELETON[] = "SENSE_IN_THIS_CHARACTER_SKELETON";
extern const char Name_SENSE_IN_GIVEN_CHARACTER_SKELETON[] = "SENSE_IN_GIVEN_CHARACTER_SKELETON";
extern const char Name_SENSE_IN_GIVEN_LOCAL_FRAME_GROUP[40] = "SENSE_IN_GIVEN_LOCAL_FRAME_GROUP";
extern const EnumItem Items_SENSE_IN_NEARBY_RIGID_BODIES[] = {
    {0, Name_SENSE_IN_NEARBY_RIGID_BODIES},
    {1, Name_SENSE_IN_RIGID_BODIES_OUTSIDE_THIS_CHARACTER},
    {2, Name_SENSE_IN_OTHER_CHARACTER_RIGID_BODIES},
    {3, Name_SENSE_IN_THIS_CHARACTER_RIGID_BODIES},
    {4, Name_SENSE_IN_GIVEN_CHARACTER_RIGID_BODIES},
    {5, Name_SENSE_IN_GIVEN_RIGID_BODY},
    {6, Name_SENSE_IN_OTHER_CHARACTER_SKELETON},
    {7, Name_SENSE_IN_THIS_CHARACTER_SKELETON},
    {8, Name_SENSE_IN_GIVEN_CHARACTER_SKELETON},
    {9, Name_SENSE_IN_GIVEN_LOCAL_FRAME_GROUP},
};
extern const char Name_SensingMode[] = "SensingMode";
extern const ClassEnum Enum_SensingMode[] = {
    {Name_SensingMode, Items_SENSE_IN_NEARBY_RIGID_BODIES, 10, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_rotationMembers
extern const Attributes Attributes_8066C6C8;
extern const Attributes Attributes_8066C718;
extern const Attributes Attributes_8066C750;
extern const Attributes Attributes_8066C7A0;
extern const Attributes Attributes_8066C7F0;
extern const Attributes Attributes_8066C838;
extern const Attributes Attributes_8066C888;
extern const Attributes Attributes_8066C8D8;
extern const char Name_rotation[] = "rotation";
extern const char Name_translation[] = "translation";
extern const char Name_vectorIn[] = "vectorIn";
extern const char Name_vectorOut[] = "vectorOut";
extern const char Name_rotateOnly[16] = "rotateOnly";
extern const char Name_inverse[] = "inverse";
extern const char Name_computeOnActivate[24] = "computeOnActivate";
extern const char Name_computeOnModify[] = "computeOnModify";
extern const ClassMember Members_hkbTransformVectorModifier[] = {
    {Name_rotation, 0, 0, TypeQuaternion, TypeVoid, 0, None, 32, &Attributes_8066C6C8},
    {Name_translation, 0, 0, TypeVector4, TypeVoid, 0, None, 48, &Attributes_8066C718},
    {Name_vectorIn, 0, 0, TypeVector4, TypeVoid, 0, None, 64, &Attributes_8066C750},
    {Name_vectorOut, 0, 0, TypeVector4, TypeVoid, 0, None, 80, &Attributes_8066C7A0},
    {Name_rotateOnly, 0, 0, TypeBool, TypeVoid, 0, None, 96, &Attributes_8066C7F0},
    {Name_inverse, 0, 0, TypeBool, TypeVoid, 0, None, 97, &Attributes_8066C838},
    {Name_computeOnActivate, 0, 0, TypeBool, TypeVoid, 0, None, 98, &Attributes_8066C888},
    {Name_computeOnModify, 0, 0, TypeBool, TypeVoid, 0, None, 99, &Attributes_8066C8D8},
};
#endif

#ifdef RANGE_HkReflection_hkbModifierWrapper
extern const Class Class_hkbModifier;
extern const Attributes Attributes_8066CEB8;
extern const char Name_modifier[16] = "modifier";
extern const ClassMember Members_hkbModifierWrapper[] = {
    {Name_modifier, &Class_hkbModifier, 0, TypePointer, TypeStruct, 0, None, 28, &Attributes_8066CEB8},
};
extern const char Name_hkbModifierWrapper[24] = "hkbModifierWrapper";
#endif

#ifdef RANGE_HkReflection_enableMembers
extern const Attributes Attributes_8066CF50;
extern const char Name_enable[] = "enable";
extern const char Name_padModifier[16] = "padModifier";
extern const ClassMember Members_hkbModifier[] = {
    {Name_enable, 0, 0, TypeBool, TypeVoid, 0, None, 24, &Attributes_8066CF50},
    {Name_padModifier, 0, 0, TypeBool, TypeVoid, 3, SerializeIgnored, 25, 0},
};
#endif

#ifdef RANGE_HkReflection_hkbBindable
extern const Class Class_80712560;
extern const char Name_variableBindingSet[24] = "variableBindingSet";
extern const ClassMember Members_hkbBindable[] = {
    {Name_variableBindingSet, &Class_80712560, 0, TypePointer, TypeStruct, 0, None, 8, 0},
};
extern const char Name_hkbBindable[16] = "hkbBindable";
extern const char Name_FLAG_ACTIVE_ONLY[] = "FLAG_ACTIVE_ONLY";
extern const char Name_FLAG_GENERATORS_ONLY[] = "FLAG_GENERATORS_ONLY";
extern const char Name_FLAG_IGNORE_REFERENCED_BEHAVIORS[] = "FLAG_IGNORE_REFERENCED_BEHAVIORS";
extern const EnumItem Items_FLAG_ACTIVE_ONLY[] = {
    {1, Name_FLAG_ACTIVE_ONLY},
    {2, Name_FLAG_GENERATORS_ONLY},
    {4, Name_FLAG_IGNORE_REFERENCED_BEHAVIORS},
};
extern const char Name_CLONE_STATE_DEFAULT[] = "CLONE_STATE_DEFAULT";
extern const char Name_CLONE_STATE_TEMPLATE[] = "CLONE_STATE_TEMPLATE";
extern const char Name_CLONE_STATE_CLONE[] = "CLONE_STATE_CLONE";
extern const char Name_CLONE_STATE_SHARABLE[] = "CLONE_STATE_SHARABLE";
extern const EnumItem Items_CLONE_STATE_DEFAULT[] = {
    {0, Name_CLONE_STATE_DEFAULT},
    {1, Name_CLONE_STATE_TEMPLATE},
    {2, Name_CLONE_STATE_CLONE},
    {3, Name_CLONE_STATE_SHARABLE},
};
extern const char Name_GetChildrenFlagBits[] = "GetChildrenFlagBits";
extern const char Name_CloneState[] = "CloneState";
extern const ClassEnum Enum_GetChildrenFlagBits[] = {
    {Name_GetChildrenFlagBits, Items_FLAG_ACTIVE_ONLY, 3, 0, 0},
    {Name_CloneState, Items_CLONE_STATE_DEFAULT, 4, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkbNode
extern const Attributes Attributes_8066D140;
extern const Attributes Attributes_8066D158;
extern const Class Class_80710610;
extern const Class Class_hkbProjectStringData;
extern const char Name_userData[] = "userData";
extern const char Name_name[] = "name";
extern const char Name_cloneState[] = "cloneState";
extern const char Name_padNode[] = "padNode";
extern const ClassMember Members_hkbNode[] = {
    {Name_userData, 0, 0, TypeUlong, TypeVoid, 0, None, 12, &Attributes_8066D140},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 16, &Attributes_8066D158},
    {Name_cloneState, 0, 0, TypeEnum, TypeInt8, 0, SerializeIgnored, 20, 0},
    {Name_padNode, 0, 0, TypeBool, TypeVoid, 3, SerializeIgnored, 21, 0},
};
extern const char Name_hkbNode[] = "hkbNode";
extern const char Name_attachmentSetups[] = "attachmentSetups";
extern const char Name_worldUpWS[] = "worldUpWS";
extern const char Name_stringData[16] = "stringData";
extern const ClassMember Members_hkbProjectData[] = {
    {Name_attachmentSetups, &Class_80710610, 0, TypeArray, TypePointer, 0, None, 8, 0},
    {Name_worldUpWS, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
    {Name_stringData, &Class_hkbProjectStringData, 0, TypePointer, TypeStruct, 0, None, 48, 0},
};
extern const char Name_hkbProjectData[] = "hkbProjectData";
extern const char Name_animationPath[] = "animationPath";
extern const char Name_behaviorPath[] = "behaviorPath";
extern const char Name_characterPath[] = "characterPath";
extern const char Name_animationFilenames[] = "animationFilenames";
extern const char Name_behaviorFilenames[] = "behaviorFilenames";
extern const char Name_characterFilenames[] = "characterFilenames";
extern const char Name_eventNames[] = "eventNames";
extern const ClassMember Members_hkbProjectStringData[] = {
    {Name_animationPath, 0, 0, TypeStringPtr, TypeVoid, 0, None, 8, 0},
    {Name_behaviorPath, 0, 0, TypeStringPtr, TypeVoid, 0, None, 12, 0},
    {Name_characterPath, 0, 0, TypeStringPtr, TypeVoid, 0, None, 16, 0},
    {Name_animationFilenames, 0, 0, TypeArray, TypeStringPtr, 0, None, 20, 0},
    {Name_behaviorFilenames, 0, 0, TypeArray, TypeStringPtr, 0, None, 32, 0},
    {Name_characterFilenames, 0, 0, TypeArray, TypeStringPtr, 0, None, 44, 0},
    {Name_eventNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 56, 0},
};
extern const char Name_hkbProjectStringData[24] = "hkbProjectStringData";
#endif

#ifdef RANGE_HkReflection_eventSequencedDataMembers
extern const Class Class_80711E78;
extern const Attributes Attributes_8066D428;
extern const Class Class_80711F18;
extern const Attributes Attributes_8066D468;
extern const Class Class_80711FB8;
extern const Attributes Attributes_8066D4A8;
extern const Class Class_80712058;
extern const Attributes Attributes_8066D4E8;
extern const Attributes Attributes_8066D588;
extern const Attributes Attributes_8066D5E8;
extern const Class Class_hkbSequenceStringData;
extern const char Name_eventSequencedData[] = "eventSequencedData";
extern const char Name_realVariableSequencedData[] = "realVariableSequencedData";
extern const char Name_boolVariableSequencedData[] = "boolVariableSequencedData";
extern const char Name_intVariableSequencedData[] = "intVariableSequencedData";
extern const char Name_enableEventId[] = "enableEventId";
extern const char Name_disableEventId[] = "disableEventId";
extern const char Name_stringData[] = "stringData";
extern const char Name_variableIdMap[] = "variableIdMap";
extern const char Name_eventIdMap[] = "eventIdMap";
extern const char Name_time[] = "time";
extern const char Name_isEnabled[16] = "isEnabled";
extern const ClassMember Members_eventSequencedData[] = {
    {Name_eventSequencedData, &Class_80711E78, 0, TypeArray, TypePointer, 0, None, 28, &Attributes_8066D428},
    {Name_realVariableSequencedData, &Class_80711F18, 0, TypeArray, TypePointer, 0, None, 40, &Attributes_8066D468},
    {Name_boolVariableSequencedData, &Class_80711FB8, 0, TypeArray, TypePointer, 0, None, 52, &Attributes_8066D4A8},
    {Name_intVariableSequencedData, &Class_80712058, 0, TypeArray, TypePointer, 0, None, 64, &Attributes_8066D4E8},
    {Name_enableEventId, 0, 0, TypeInt32, TypeVoid, 0, None, 76, &Attributes_8066D588},
    {Name_disableEventId, 0, 0, TypeInt32, TypeVoid, 0, None, 80, &Attributes_8066D5E8},
    {Name_stringData, &Class_hkbSequenceStringData, 0, TypePointer, TypeStruct, 0, None, 84, 0},
    {Name_variableIdMap, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 88, 0},
    {Name_eventIdMap, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 92, 0},
    {Name_time, 0, 0, TypeReal, TypeVoid, 0, SerializeIgnored, 96, 0},
    {Name_isEnabled, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 100, 0},
};
#endif

#ifdef RANGE_HkReflection_hkbSequenceStringData
extern const char Name_eventNames[] = "eventNames";
extern const char Name_variableNames[20] = "variableNames";
extern const ClassMember Members_hkbSequenceStringData[] = {
    {Name_eventNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 8, 0},
    {Name_variableNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 20, 0},
};
extern const char Name_hkbSequenceStringData[24] = "hkbSequenceStringData";
#endif

#ifdef RANGE_HkReflection_START_STATE_MODE_SET_ON_ACTIVATE
extern const char Name_START_STATE_MODE_SET_ON_ACTIVATE[] = "START_STATE_MODE_SET_ON_ACTIVATE";
extern const char Name_START_STATE_MODE_SET_ONCE[] = "START_STATE_MODE_SET_ONCE";
extern const char Name_START_STATE_MODE_SYNC[] = "START_STATE_MODE_SYNC";
extern const char Name_START_STATE_MODE_RANDOM[] = "START_STATE_MODE_RANDOM";
extern const EnumItem Items_START_STATE_MODE_SET_ON_ACTIVATE[] = {
    {0, Name_START_STATE_MODE_SET_ON_ACTIVATE},
    {1, Name_START_STATE_MODE_SET_ONCE},
    {2, Name_START_STATE_MODE_SYNC},
    {3, Name_START_STATE_MODE_RANDOM},
};
extern const char Name_SELF_TRANSITION_MODE_NO_TRANSITION[] = "SELF_TRANSITION_MODE_NO_TRANSITION";
extern const char Name_SELF_TRANSITION_MODE_TRANSITION_TO_START_STATE[] = "SELF_TRANSITION_MODE_TRANSITION_TO_START_STATE";
extern const char Name_SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE[60] = "SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE";
extern const EnumItem Items_SELF_TRANSITION_MODE_NO_TRANSITION[] = {
    {0, Name_SELF_TRANSITION_MODE_NO_TRANSITION},
    {1, Name_SELF_TRANSITION_MODE_TRANSITION_TO_START_STATE},
    {2, Name_SELF_TRANSITION_MODE_FORCE_TRANSITION_TO_START_STATE},
};
extern const char Name_StartStateMode[] = "StartStateMode";
extern const char Name_StateMachineSelfTransitionMode[] = "StateMachineSelfTransitionMode";
extern const ClassEnum Enum_StartStateMode[] = {
    {Name_StartStateMode, Items_START_STATE_MODE_SET_ON_ACTIVATE, 4, 0, 0},
};
extern const ClassEnum Enum_StateMachineSelfTransitionMode[] = {
    {Name_StateMachineSelfTransitionMode, Items_SELF_TRANSITION_MODE_NO_TRANSITION, 3, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_FLAG_USE_TRIGGER_INTERVAL
extern const char Name_FLAG_USE_TRIGGER_INTERVAL[] = "FLAG_USE_TRIGGER_INTERVAL";
extern const char Name_FLAG_USE_INITIATE_INTERVAL[] = "FLAG_USE_INITIATE_INTERVAL";
extern const char Name_FLAG_UNINTERRUPTIBLE_WHILE_PLAYING[] = "FLAG_UNINTERRUPTIBLE_WHILE_PLAYING";
extern const char Name_FLAG_UNINTERRUPTIBLE_WHILE_DELAYED[] = "FLAG_UNINTERRUPTIBLE_WHILE_DELAYED";
extern const char Name_FLAG_DELAY_STATE_CHANGE[] = "FLAG_DELAY_STATE_CHANGE";
extern const char Name_FLAG_DISABLED[] = "FLAG_DISABLED";
extern const char Name_FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE[] = "FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE";
extern const char Name_FLAG_DISALLOW_RANDOM_TRANSITION[] = "FLAG_DISALLOW_RANDOM_TRANSITION";
extern const char Name_FLAG_DISABLE_CONDITION[] = "FLAG_DISABLE_CONDITION";
extern const char Name_FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE[] = "FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE";
extern const char Name_FLAG_IS_GLOBAL_WILDCARD[] = "FLAG_IS_GLOBAL_WILDCARD";
extern const char Name_FLAG_IS_LOCAL_WILDCARD[] = "FLAG_IS_LOCAL_WILDCARD";
extern const char Name_FLAG_FROM_NESTED_STATE_ID_IS_VALID[] = "FLAG_FROM_NESTED_STATE_ID_IS_VALID";
extern const char Name_FLAG_TO_NESTED_STATE_ID_IS_VALID[] = "FLAG_TO_NESTED_STATE_ID_IS_VALID";
extern const char Name_FLAG_ABUT_AT_END_OF_FROM_GENERATOR[40] = "FLAG_ABUT_AT_END_OF_FROM_GENERATOR";
extern const EnumItem Items_FLAG_USE_TRIGGER_INTERVAL[] = {
    {1, Name_FLAG_USE_TRIGGER_INTERVAL},
    {2, Name_FLAG_USE_INITIATE_INTERVAL},
    {4, Name_FLAG_UNINTERRUPTIBLE_WHILE_PLAYING},
    {8, Name_FLAG_UNINTERRUPTIBLE_WHILE_DELAYED},
    {16, Name_FLAG_DELAY_STATE_CHANGE},
    {32, Name_FLAG_DISABLED},
    {64, Name_FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE},
    {128, Name_FLAG_DISALLOW_RANDOM_TRANSITION},
    {256, Name_FLAG_DISABLE_CONDITION},
    {512, Name_FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE},
    {1024, Name_FLAG_IS_GLOBAL_WILDCARD},
    {2048, Name_FLAG_IS_LOCAL_WILDCARD},
    {4096, Name_FLAG_FROM_NESTED_STATE_ID_IS_VALID},
    {8192, Name_FLAG_TO_NESTED_STATE_ID_IS_VALID},
    {16384, Name_FLAG_ABUT_AT_END_OF_FROM_GENERATOR},
};
extern const char Name_FLAG_INTERNAL_IN_TRIGGER_INTERVAL[] = "FLAG_INTERNAL_IN_TRIGGER_INTERVAL";
extern const char Name_FLAG_INTERNAL_IN_INITIATE_INTERVAL[] = "FLAG_INTERNAL_IN_INITIATE_INTERVAL";
extern const EnumItem Items_FLAG_INTERNAL_IN_TRIGGER_INTERVAL[] = {
    {1, Name_FLAG_INTERNAL_IN_TRIGGER_INTERVAL},
    {2, Name_FLAG_INTERNAL_IN_INITIATE_INTERVAL},
};
extern const char Name_TransitionFlags[] = "TransitionFlags";
extern const char Name_InternalFlagBits[24] = "InternalFlagBits";
extern const ClassEnum Enum_TransitionFlags[] = {
    {Name_TransitionFlags, Items_FLAG_USE_TRIGGER_INTERVAL, 15, 0, 0},
};
extern const ClassEnum Enum_InternalFlagBits[] = {
    {Name_InternalFlagBits, Items_FLAG_INTERNAL_IN_TRIGGER_INTERVAL, 2, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkbExtrapolatingTransitionEffect
extern const char Name_fromGeneratorOutput[] = "fromGeneratorOutput";
extern const char Name_fromGeneratorSyncInfo[] = "fromGeneratorSyncInfo";
extern const char Name_additivePose[] = "additivePose";
extern const char Name_motion[] = "motion";
extern const char Name_toGeneratorDuration[] = "toGeneratorDuration";
extern const char Name_isFromGeneratorActive[] = "isFromGeneratorActive";
extern const ClassMember Members_hkbExtrapolatingTransitionEffect[] = {
    {Name_fromGeneratorOutput, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 60, 0},
    {Name_fromGeneratorSyncInfo, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 64, 0},
    {Name_additivePose, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 68, 0},
    {Name_motion, 0, 0, TypeQsTransform, TypeVoid, 0, SerializeIgnored, 80, 0},
    {Name_toGeneratorDuration, 0, 0, TypeReal, TypeVoid, 0, SerializeIgnored, 128, 0},
    {Name_isFromGeneratorActive, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 132, 0},
};
extern const char Name_hkbExtrapolatingTransitionEffect[40] = "hkbExtrapolatingTransitionEffect";
#endif

#ifdef RANGE_HkReflection_FLAG_NONE
extern const char Name_FLAG_NONE[] = "FLAG_NONE";
extern const char Name_FLAG_IGNORE_FROM_WORLD_FROM_MODEL[] = "FLAG_IGNORE_FROM_WORLD_FROM_MODEL";
extern const char Name_FLAG_SYNC[16] = "FLAG_SYNC";
extern const EnumItem Items_FLAG_NONE[] = {
    {0, Name_FLAG_NONE},
    {1, Name_FLAG_IGNORE_FROM_WORLD_FROM_MODEL},
    {2, Name_FLAG_SYNC},
};
extern const char Name_END_MODE_NONE[] = "END_MODE_NONE";
extern const char Name_END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR[] = "END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR";
extern const char Name_END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR[] = "END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR";
extern const EnumItem Items_END_MODE_NONE[] = {
    {0, Name_END_MODE_NONE},
    {1, Name_END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR},
    {2, Name_END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR},
};
extern const char Name_FlagBits[16] = "FlagBits";
extern const char Name_EndMode[] = "EndMode";
extern const ClassEnum Enum_FlagBits[] = {
    {Name_FlagBits, Items_FLAG_NONE, 3, 0, 0},
};
extern const ClassEnum Enum_EndMode[] = {
    {Name_EndMode, Items_END_MODE_NONE, 3, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC
extern const char Name_SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC[] = "SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC";
extern const char Name_SELF_TRANSITION_MODE_CONTINUE[] = "SELF_TRANSITION_MODE_CONTINUE";
extern const char Name_SELF_TRANSITION_MODE_RESET[] = "SELF_TRANSITION_MODE_RESET";
extern const char Name_SELF_TRANSITION_MODE_BLEND[32] = "SELF_TRANSITION_MODE_BLEND";
extern const EnumItem Items_SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC[] = {
    {0, Name_SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC},
    {1, Name_SELF_TRANSITION_MODE_CONTINUE},
    {2, Name_SELF_TRANSITION_MODE_RESET},
    {3, Name_SELF_TRANSITION_MODE_BLEND},
};
extern const char Name_EVENT_MODE_DEFAULT[] = "EVENT_MODE_DEFAULT";
extern const char Name_EVENT_MODE_PROCESS_ALL[] = "EVENT_MODE_PROCESS_ALL";
extern const char Name_EVENT_MODE_IGNORE_FROM_GENERATOR[] = "EVENT_MODE_IGNORE_FROM_GENERATOR";
extern const char Name_EVENT_MODE_IGNORE_TO_GENERATOR[] = "EVENT_MODE_IGNORE_TO_GENERATOR";
extern const EnumItem Items_EVENT_MODE_DEFAULT[] = {
    {0, Name_EVENT_MODE_DEFAULT},
    {1, Name_EVENT_MODE_PROCESS_ALL},
    {2, Name_EVENT_MODE_IGNORE_FROM_GENERATOR},
    {3, Name_EVENT_MODE_IGNORE_TO_GENERATOR},
};
extern const char Name_SelfTransitionMode[] = "SelfTransitionMode";
extern const char Name_EventMode[] = "EventMode";
extern const ClassEnum Enum_SelfTransitionMode[] = {
    {Name_SelfTransitionMode, Items_SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC, 4, 0, 0},
};
extern const ClassEnum Enum_EventMode[] = {
    {Name_EventMode, Items_EVENT_MODE_DEFAULT, 4, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkbBlendCurveUtils
extern const char Name_BLEND_CURVE_SMOOTH[] = "BLEND_CURVE_SMOOTH";
extern const char Name_BLEND_CURVE_LINEAR[] = "BLEND_CURVE_LINEAR";
extern const char Name_BLEND_CURVE_LINEAR_TO_SMOOTH[] = "BLEND_CURVE_LINEAR_TO_SMOOTH";
extern const char Name_BLEND_CURVE_SMOOTH_TO_LINEAR[] = "BLEND_CURVE_SMOOTH_TO_LINEAR";
extern const EnumItem Items_BLEND_CURVE_SMOOTH[] = {
    {0, Name_BLEND_CURVE_SMOOTH},
    {1, Name_BLEND_CURVE_LINEAR},
    {2, Name_BLEND_CURVE_LINEAR_TO_SMOOTH},
    {3, Name_BLEND_CURVE_SMOOTH_TO_LINEAR},
};
extern const char Name_BlendCurve[] = "BlendCurve";
extern const ClassEnum Enum_BlendCurve[] = {
    {Name_BlendCurve, Items_BLEND_CURVE_SMOOTH, 4, 0, 0},
};
extern const char Name_hkbBlendCurveUtils[24] = "hkbBlendCurveUtils";
#endif

#ifdef RANGE_HkReflection_TOKEN_TYPE_NONE
extern const char Name_TOKEN_TYPE_NONE[] = "TOKEN_TYPE_NONE";
extern const char Name_TOKEN_TYPE_OPERATOR[] = "TOKEN_TYPE_OPERATOR";
extern const char Name_TOKEN_TYPE_NUMBER[] = "TOKEN_TYPE_NUMBER";
extern const char Name_TOKEN_TYPE_VARIABLE_INDEX[] = "TOKEN_TYPE_VARIABLE_INDEX";
extern const char Name_TOKEN_TYPE_OPENING_PAREN[] = "TOKEN_TYPE_OPENING_PAREN";
extern const char Name_TOKEN_TYPE_CLOSING_PAREN[] = "TOKEN_TYPE_CLOSING_PAREN";
extern const char Name_TOKEN_TYPE_COMMA[] = "TOKEN_TYPE_COMMA";
extern const EnumItem Items_TOKEN_TYPE_NONE[] = {
    {0, Name_TOKEN_TYPE_NONE},
    {1, Name_TOKEN_TYPE_OPERATOR},
    {2, Name_TOKEN_TYPE_NUMBER},
    {3, Name_TOKEN_TYPE_VARIABLE_INDEX},
    {4, Name_TOKEN_TYPE_OPENING_PAREN},
    {5, Name_TOKEN_TYPE_CLOSING_PAREN},
    {6, Name_TOKEN_TYPE_COMMA},
};
extern const char Name_OP_NOP[] = "OP_NOP";
extern const char Name_OP_RAND01[] = "OP_RAND01";
extern const char Name_OP_LOGICAL_NOT[] = "OP_LOGICAL_NOT";
extern const char Name_OP_UNARY_MINUS[] = "OP_UNARY_MINUS";
extern const char Name_OP_UNARY_PLUS[] = "OP_UNARY_PLUS";
extern const char Name_OP_SIN[] = "OP_SIN";
extern const char Name_OP_COS[12] = "OP_COS";
extern const char Name_OP_ASIN[] = "OP_ASIN";
extern const char Name_OP_ACOS[] = "OP_ACOS";
extern const char Name_OP_SQRT[] = "OP_SQRT";
extern const char Name_OP_FABS[] = "OP_FABS";
extern const char Name_OP_CEIL[] = "OP_CEIL";
extern const char Name_OP_FLOOR[] = "OP_FLOOR";
extern const char Name_OP_SQRTINV[] = "OP_SQRTINV";
extern const char Name_OP_MUL[] = "OP_MUL";
extern const char Name_OP_DIV[] = "OP_DIV";
extern const char Name_OP_ADD[] = "OP_ADD";
extern const char Name_OP_SUB[] = "OP_SUB";
extern const char Name_OP_LOGICAL_OR[] = "OP_LOGICAL_OR";
extern const char Name_OP_LOGICAL_AND[] = "OP_LOGICAL_AND";
extern const char Name_OP_EQ[] = "OP_EQ";
extern const char Name_OP_NEQ[] = "OP_NEQ";
extern const char Name_OP_LT[] = "OP_LT";
extern const char Name_OP_GT[] = "OP_GT";
extern const char Name_OP_LEQ[] = "OP_LEQ";
extern const char Name_OP_GEQ[] = "OP_GEQ";
extern const char Name_OP_POW[] = "OP_POW";
extern const char Name_OP_MAX2[] = "OP_MAX2";
extern const char Name_OP_MIN2[] = "OP_MIN2";
extern const char Name_OP_RANDRANGE[] = "OP_RANDRANGE";
extern const char Name_OP_ATAN2APPROX[] = "OP_ATAN2APPROX";
extern const char Name_OP_CLAMP[] = "OP_CLAMP";
extern const char Name_OP_MOD[] = "OP_MOD";
extern const char Name_OP_DEG2RAD[] = "OP_DEG2RAD";
extern const char Name_OP_RAD2DEG[16] = "OP_RAD2DEG";
extern const char Name_OP_COSD[] = "OP_COSD";
extern const char Name_OP_SIND[] = "OP_SIND";
extern const char Name_OP_ACOSD[] = "OP_ACOSD";
extern const char Name_OP_ASIND[] = "OP_ASIND";
extern const char Name_OP_ATAN2APPROXD[] = "OP_ATAN2APPROXD";
extern const char Name_OP_SIGN[] = "OP_SIGN";
extern const char Name_OP_LERP[] = "OP_LERP";
extern const char Name_OP_CLERP[16] = "OP_CLERP";
extern const char Name_OP_COND[] = "OP_COND";
extern const EnumItem Items_OP_NOP[] = {
    {0, Name_OP_NOP},
    {1, Name_OP_RAND01},
    {2, Name_OP_LOGICAL_NOT},
    {3, Name_OP_UNARY_MINUS},
    {4, Name_OP_UNARY_PLUS},
    {5, Name_OP_SIN},
    {6, Name_OP_COS},
    {7, Name_OP_ASIN},
    {8, Name_OP_ACOS},
    {9, Name_OP_SQRT},
    {10, Name_OP_FABS},
    {11, Name_OP_CEIL},
    {12, Name_OP_FLOOR},
    {13, Name_OP_SQRTINV},
    {14, Name_OP_MUL},
    {15, Name_OP_DIV},
    {16, Name_OP_ADD},
    {17, Name_OP_SUB},
    {18, Name_OP_LOGICAL_OR},
    {19, Name_OP_LOGICAL_AND},
    {20, Name_OP_EQ},
    {21, Name_OP_NEQ},
    {22, Name_OP_LT},
    {23, Name_OP_GT},
    {24, Name_OP_LEQ},
    {25, Name_OP_GEQ},
    {26, Name_OP_POW},
    {27, Name_OP_MAX2},
    {28, Name_OP_MIN2},
    {29, Name_OP_RANDRANGE},
    {30, Name_OP_ATAN2APPROX},
    {31, Name_OP_CLAMP},
    {32, Name_OP_MOD},
    {33, Name_OP_DEG2RAD},
    {34, Name_OP_RAD2DEG},
    {35, Name_OP_COSD},
    {36, Name_OP_SIND},
    {37, Name_OP_ACOSD},
    {38, Name_OP_ASIND},
    {39, Name_OP_ATAN2APPROXD},
    {40, Name_OP_SIGN},
    {41, Name_OP_LERP},
    {42, Name_OP_CLERP},
    {43, Name_OP_COND},
};
extern const char Name_TokenType[] = "TokenType";
extern const char Name_Operator[] = "Operator";
extern const ClassEnum Enum_TokenType[] = {
    {Name_TokenType, Items_TOKEN_TYPE_NONE, 7, 0, 0},
};
extern const ClassEnum Enum_Operator[] = {
    {Name_Operator, Items_OP_NOP, 44, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_rpnMembers
extern const char Name_rpn[];
extern const Class Class_hkbCompiledExpressionSetToken;
extern const char Name_expressionToRpnIndex[] = "expressionToRpnIndex";
extern const char Name_numExpressions[] = "numExpressions";
extern const ClassMember Members_rpn[] = {
    {Name_rpn, &Class_hkbCompiledExpressionSetToken, 0, TypeArray, TypeStruct, 0, None, 8, 0},
    {Name_expressionToRpnIndex, 0, 0, TypeArray, TypeInt32, 0, None, 20, 0},
    {Name_numExpressions, 0, 0, TypeInt8, TypeVoid, 0, None, 32, 0},
};
#endif

#ifdef RANGE_HkReflection_frameMembers
extern const Class Class_hkLocalFrame;
extern const Attributes Attributes_80670508;
extern const Class Class_hkpRigidBody;
extern const Attributes Attributes_80670598;
extern const Class Class_hkbCharacter;
extern const Attributes Attributes_80670630;
extern const Attributes Attributes_80670698;
extern const char Name_frame[] = "frame";
extern const char Name_rigidBody[] = "rigidBody";
extern const char Name_character[] = "character";
extern const char Name_animationBoneIndex[24] = "animationBoneIndex";
extern const ClassMember Members_hkbHandle[] = {
    {Name_frame, &Class_hkLocalFrame, 0, TypePointer, TypeStruct, 0, None, 8, &Attributes_80670508},
    {Name_rigidBody, &Class_hkpRigidBody, 0, TypePointer, TypeStruct, 0, None, 12, &Attributes_80670598},
    {Name_character, &Class_hkbCharacter, 0, TypePointer, TypeStruct, 0, None, 16, &Attributes_80670630},
    {Name_animationBoneIndex, 0, 0, TypeInt16, TypeVoid, 0, None, 20, &Attributes_80670698},
};
#endif

#ifdef RANGE_HkReflection_hkbMessageLog
extern const char Name_messages[] = "messages";
extern const char Name_maxMessages[] = "maxMessages";
extern const ClassMember Members_hkbMessageLog[] = {
    {Name_messages, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 0, 0},
    {Name_maxMessages, 0, 0, TypeInt32, TypeVoid, 0, SerializeIgnored, 4, 0},
};
extern const char Name_hkbMessageLog[16] = "hkbMessageLog";
#endif

#ifdef RANGE_HkReflection_BINDING_TYPE_VARIABLE
extern const char Name_BINDING_TYPE_VARIABLE[] = "BINDING_TYPE_VARIABLE";
extern const char Name_BINDING_TYPE_CHARACTER_PROPERTY[] = "BINDING_TYPE_CHARACTER_PROPERTY";
extern const EnumItem Items_BINDING_TYPE_VARIABLE[] = {
    {0, Name_BINDING_TYPE_VARIABLE},
    {1, Name_BINDING_TYPE_CHARACTER_PROPERTY},
};
extern const char Name_FLAG_NONE[] = "FLAG_NONE";
extern const char Name_FLAG_OUTPUT[] = "FLAG_OUTPUT";
extern const EnumItem Items_FLAG_NONE[] = {
    {0, Name_FLAG_NONE},
    {1, Name_FLAG_OUTPUT},
};
extern const char Name_BindingType[] = "BindingType";
extern const char Name_InternalBindingFlags[28] = "InternalBindingFlags";
extern const ClassEnum Enum_BindingType[] = {
    {Name_BindingType, Items_BINDING_TYPE_VARIABLE, 2, 0, 0},
    {Name_InternalBindingFlags, Items_FLAG_NONE, 2, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_VARIABLE_TYPE_INVALID
extern const char Name_VARIABLE_TYPE_INVALID[] = "VARIABLE_TYPE_INVALID";
extern const char Name_VARIABLE_TYPE_BOOL[] = "VARIABLE_TYPE_BOOL";
extern const char Name_VARIABLE_TYPE_INT8[] = "VARIABLE_TYPE_INT8";
extern const char Name_VARIABLE_TYPE_INT16[] = "VARIABLE_TYPE_INT16";
extern const char Name_VARIABLE_TYPE_INT32[] = "VARIABLE_TYPE_INT32";
extern const char Name_VARIABLE_TYPE_REAL[] = "VARIABLE_TYPE_REAL";
extern const char Name_VARIABLE_TYPE_POINTER[] = "VARIABLE_TYPE_POINTER";
extern const char Name_VARIABLE_TYPE_VECTOR3[] = "VARIABLE_TYPE_VECTOR3";
extern const char Name_VARIABLE_TYPE_VECTOR4[] = "VARIABLE_TYPE_VECTOR4";
extern const char Name_VARIABLE_TYPE_QUATERNION[] = "VARIABLE_TYPE_QUATERNION";
extern const EnumItem Items_VARIABLE_TYPE_INVALID[] = {
    {-1, Name_VARIABLE_TYPE_INVALID},
    {0, Name_VARIABLE_TYPE_BOOL},
    {1, Name_VARIABLE_TYPE_INT8},
    {2, Name_VARIABLE_TYPE_INT16},
    {3, Name_VARIABLE_TYPE_INT32},
    {4, Name_VARIABLE_TYPE_REAL},
    {5, Name_VARIABLE_TYPE_POINTER},
    {6, Name_VARIABLE_TYPE_VECTOR3},
    {7, Name_VARIABLE_TYPE_VECTOR4},
    {8, Name_VARIABLE_TYPE_QUATERNION},
};
extern const char Name_VariableType[16] = "VariableType";
#endif

#ifdef RANGE_HkReflection_hkbVariableInfo
extern const Class Class_hkbVariableValue;
extern const Class Class_hkReferencedObject;
extern const char Name_hkbVariableInfo[] = "hkbVariableInfo";
extern const char Name_value[] = "value";
extern const ClassMember Members_hkbVariableValue[] = {
    {Name_value, 0, 0, TypeInt32, TypeVoid, 0, None, 0, 0},
};
extern const char Name_hkbVariableValue[24] = "hkbVariableValue";
extern const char Name_wordVariableValues[] = "wordVariableValues";
extern const char Name_quadVariableValues[] = "quadVariableValues";
extern const char Name_variantVariableValues[] = "variantVariableValues";
extern const ClassMember Members_hkbVariableValueSet[] = {
    {Name_wordVariableValues, &Class_hkbVariableValue, 0, TypeArray, TypeStruct, 0, None, 8, 0},
    {Name_quadVariableValues, 0, 0, TypeArray, TypeVector4, 0, None, 20, 0},
    {Name_variantVariableValues, &Class_hkReferencedObject, 0, TypeArray, TypePointer, 0, None, 32, 0},
};
extern const char Name_hkbVariableValueSet[24] = "hkbVariableValueSet";
#endif

#ifdef RANGE_HkReflection_hkpCdBody
extern const Class Class_hkpShape;
extern const Class Class_hkpCdBody;
extern const char Name_shape[] = "shape";
extern const char Name_shapeKey[] = "shapeKey";
extern const char Name_motion[] = "motion";
extern const char Name_parent[12] = "parent";
extern const ClassMember Members_hkpCdBody[] = {
    {Name_shape, &Class_hkpShape, 0, TypePointer, TypeStruct, 0, None, 0, 0},
    {Name_shapeKey, 0, 0, TypeUint32, TypeVoid, 0, None, 4, 0},
    {Name_motion, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 8, 0},
    {Name_parent, &Class_hkpCdBody, 0, TypePointer, TypeStruct, 0, SerializeIgnored, 12, 0},
};
extern const char Name_hkpCdBody[16] = "hkpCdBody";
#endif
}
