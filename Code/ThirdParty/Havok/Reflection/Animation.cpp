#include "Reflection.h"

using namespace Reflection;

extern "C" {
#ifdef RANGE_HkReflection_hkaAnimationPreviewColorContainer
extern const char Name_previewColor[] = "previewColor";
extern const ClassMember Members_hkaAnimationPreviewColorContainer[] = {
    {Name_previewColor, 0, 0, TypeArray, TypeUint32, 0, None, 8, 0},
};
extern const char Name_hkaAnimationPreviewColorContainer[40] = "hkaAnimationPreviewColorContainer";
#endif

#ifdef RANGE_HkReflection_NORMAL
extern const char Name_NORMAL[] = "NORMAL";
extern const char Name_ADDITIVE[16] = "ADDITIVE";
extern const EnumItem Items_NORMAL[] = {
    {0, Name_NORMAL},
    {1, Name_ADDITIVE},
};
extern const char Name_BlendHint[] = "BlendHint";
extern const ClassEnum Enum_BlendHint[] = {
    {Name_BlendHint, Items_NORMAL, 2, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_HK_UNKNOWN_ANIMATION
extern const char Name_HK_UNKNOWN_ANIMATION[] = "HK_UNKNOWN_ANIMATION";
extern const char Name_HK_INTERLEAVED_ANIMATION[] = "HK_INTERLEAVED_ANIMATION";
extern const char Name_HK_DELTA_COMPRESSED_ANIMATION[36] = "HK_DELTA_COMPRESSED_ANIMATION";
extern const char Name_HK_WAVELET_COMPRESSED_ANIMATION[] = "HK_WAVELET_COMPRESSED_ANIMATION";
extern const char Name_HK_MIRRORED_ANIMATION[] = "HK_MIRRORED_ANIMATION";
extern const char Name_HK_SPLINE_COMPRESSED_ANIMATION[] = "HK_SPLINE_COMPRESSED_ANIMATION";
extern const EnumItem Items_HK_UNKNOWN_ANIMATION[] = {
    {0, Name_HK_UNKNOWN_ANIMATION},
    {1, Name_HK_INTERLEAVED_ANIMATION},
    {2, Name_HK_DELTA_COMPRESSED_ANIMATION},
    {3, Name_HK_WAVELET_COMPRESSED_ANIMATION},
    {4, Name_HK_MIRRORED_ANIMATION},
    {5, Name_HK_SPLINE_COMPRESSED_ANIMATION},
};
extern const char Name_AnimationType[16] = "AnimationType";
#endif

#ifdef RANGE_HkReflection_timeMembers_80663520
extern const Class Class_hkaAnnotationTrackAnnotation;
extern const char Name_time[] = "time";
extern const char Name_text[] = "text";
extern const ClassMember Members_hkaAnnotationTrackAnnotation[] = {
    {Name_time, 0, 0, TypeReal, TypeVoid, 0, None, 0, 0},
    {Name_text, 0, 0, TypeStringPtr, TypeVoid, 0, None, 4, 0},
};
extern const char Name_trackName[] = "trackName";
extern const char Name_annotations[] = "annotations";
extern const ClassMember Members_trackName[] = {
    {Name_trackName, 0, 0, TypeStringPtr, TypeVoid, 0, None, 0, 0},
    {Name_annotations, &Class_hkaAnnotationTrackAnnotation, 0, TypeArray, TypeStruct, 0, None, 4, 0},
};
#endif

#ifdef RANGE_HkReflection_mappingMembers
extern const Class Class_8070F910;
extern const Class Class_80710530;
extern const Class Class_hkaMeshBindingMapping;
extern const char Name_mapping[] = "mapping";
extern const ClassMember Members_hkaMeshBindingMapping[] = {
    {Name_mapping, 0, 0, TypeArray, TypeInt16, 0, None, 0, 0},
};
extern const char Name_mesh[] = "mesh";
extern const char Name_originalSkeletonName[] = "originalSkeletonName";
extern const char Name_skeleton[] = "skeleton";
extern const char Name_mappings[] = "mappings";
extern const char Name_boneFromSkinMeshTransforms[32] = "boneFromSkinMeshTransforms";
extern const ClassMember Members_mesh[] = {
    {Name_mesh, &Class_8070F910, 0, TypePointer, TypeStruct, 0, None, 8, 0},
    {Name_originalSkeletonName, 0, 0, TypeStringPtr, TypeVoid, 0, None, 12, 0},
    {Name_skeleton, &Class_80710530, 0, TypePointer, TypeStruct, 0, None, 16, 0},
    {Name_mappings, &Class_hkaMeshBindingMapping, 0, TypeArray, TypeStruct, 0, None, 20, 0},
    {Name_boneFromSkinMeshTransforms, 0, 0, TypeArray, TypeTransform, 0, None, 32, 0},
};
#endif

#ifdef RANGE_HkReflection_hkaSkeletonMapper
extern const Class Class_807103C0;
extern const char Name_NO_CONSTRAINTS[] = "NO_CONSTRAINTS";
extern const char Name_REFERENCE_POSE[] = "REFERENCE_POSE";
extern const char Name_CURRENT_POSE[] = "CURRENT_POSE";
extern const EnumItem Items_NO_CONSTRAINTS[] = {
    {0, Name_NO_CONSTRAINTS},
    {1, Name_REFERENCE_POSE},
    {2, Name_CURRENT_POSE},
};
extern const char Name_ConstraintSource[] = "ConstraintSource";
extern const ClassEnum Enum_ConstraintSource[] = {
    {Name_ConstraintSource, Items_NO_CONSTRAINTS, 3, 0, 0},
};
extern const char Name_mapping[] = "mapping";
extern const ClassMember Members_hkaSkeletonMapper[] = {
    {Name_mapping, &Class_807103C0, 0, TypeStruct, TypeVoid, 0, None, 16, 0},
};
extern const char Name_hkaSkeletonMapper[24] = "hkaSkeletonMapper";
extern const char Name_HK_RAGDOLL_MAPPING[] = "HK_RAGDOLL_MAPPING";
extern const char Name_HK_RETARGETING_MAPPING[28] = "HK_RETARGETING_MAPPING";
extern const EnumItem Items_HK_RAGDOLL_MAPPING[] = {
    {0, Name_HK_RAGDOLL_MAPPING},
    {1, Name_HK_RETARGETING_MAPPING},
};
extern const char Name_MappingType[] = "MappingType";
extern const ClassEnum Enum_MappingType[] = {
    {Name_MappingType, Items_HK_RAGDOLL_MAPPING, 2, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkaDefaultAnimatedReferenceFrame
extern const char Name_up[8] = "up";
extern const char Name_forward[] = "forward";
extern const char Name_duration[] = "duration";
extern const char Name_referenceFrameSamples[28] = "referenceFrameSamples";
extern const ClassMember Members_hkaDefaultAnimatedReferenceFrame[] = {
    {Name_up, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
    {Name_forward, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
    {Name_duration, 0, 0, TypeReal, TypeVoid, 0, None, 48, 0},
    {Name_referenceFrameSamples, 0, 0, TypeArray, TypeVector4, 0, None, 52, 0},
};
extern const char Name_hkaDefaultAnimatedReferenceFrame[40] = "hkaDefaultAnimatedReferenceFrame";
extern const char Name_hkaAnimatedReferenceFrame[32] = "hkaAnimatedReferenceFrame";
#endif

#ifdef RANGE_HkReflection_hkaBoneAttachment
extern const Class Class_hkReferencedObject;
extern const char Name_originalSkeletonName[] = "originalSkeletonName";
extern const char Name_boneFromAttachment[] = "boneFromAttachment";
extern const char Name_attachment[] = "attachment";
extern const char Name_name[] = "name";
extern const char Name_boneIndex[16] = "boneIndex";
extern const ClassMember Members_hkaBoneAttachment[] = {
    {Name_originalSkeletonName, 0, 0, TypeStringPtr, TypeVoid, 0, None, 8, 0},
    {Name_boneFromAttachment, 0, 0, TypeMatrix4, TypeVoid, 0, None, 16, 0},
    {Name_attachment, &Class_hkReferencedObject, 0, TypePointer, TypeStruct, 0, None, 80, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 84, 0},
    {Name_boneIndex, 0, 0, TypeInt16, TypeVoid, 0, None, 88, 0},
};
extern const char Name_hkaBoneAttachment[24] = "hkaBoneAttachment";
extern const char Name_name_80663FF0[] = "name";
extern const char Name_lockTranslation[] = "lockTranslation";
extern const ClassMember Members_hkaBone[] = {
    {Name_name_80663FF0, 0, 0, TypeStringPtr, TypeVoid, 0, None, 0, 0},
    {Name_lockTranslation, 0, 0, TypeBool, TypeVoid, 0, None, 4, 0},
};
extern const char Name_hkaBone[] = "hkaBone";
#endif

#ifdef RANGE_HkReflection_localFrameMembers
extern const Class Class_hkLocalFrame;
extern const Class Class_hkaBone;
extern const Class Class_hkaSkeletonLocalFrameOnBone;
extern const char Name_localFrame[] = "localFrame";
extern const char Name_boneIndex[] = "boneIndex";
extern const ClassMember Members_hkaSkeletonLocalFrameOnBone[] = {
    {Name_localFrame, &Class_hkLocalFrame, 0, TypePointer, TypeStruct, 0, None, 0, 0},
    {Name_boneIndex, 0, 0, TypeInt32, TypeVoid, 0, None, 4, 0},
};
extern const char Name_name[] = "name";
extern const char Name_parentIndices[] = "parentIndices";
extern const char Name_bones[] = "bones";
extern const char Name_referencePose[] = "referencePose";
extern const char Name_floatSlots[] = "floatSlots";
extern const char Name_localFrames[] = "localFrames";
extern const ClassMember Members_name[] = {
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 8, 0},
    {Name_parentIndices, 0, 0, TypeArray, TypeInt16, 0, None, 12, 0},
    {Name_bones, &Class_hkaBone, 0, TypeArray, TypeStruct, 0, None, 24, 0},
    {Name_referencePose, 0, 0, TypeArray, TypeQsTransform, 0, None, 36, 0},
    {Name_floatSlots, 0, 0, TypeArray, TypeStringPtr, 0, None, 48, 0},
    {Name_localFrames, &Class_hkaSkeletonLocalFrameOnBone, 0, TypeArray, TypeStruct, 0, None, 60, 0},
};
#endif

#ifdef RANGE_HkReflection_hkaAnimationContainer
extern const Class Class_80710530;
extern const Class Class_hkaAnimation;
extern const Class Class_hkaAnimationBinding;
extern const Class Class_hkaBoneAttachment;
extern const Class Class_807102B0;
extern const char Name_skeletons[] = "skeletons";
extern const char Name_animations[] = "animations";
extern const char Name_bindings[] = "bindings";
extern const char Name_attachments[] = "attachments";
extern const char Name_skins[] = "skins";
extern const ClassMember Members_hkaAnimationContainer[] = {
    {Name_skeletons, &Class_80710530, 0, TypeArray, TypePointer, 0, None, 8, 0},
    {Name_animations, &Class_hkaAnimation, 0, TypeArray, TypePointer, 0, None, 20, 0},
    {Name_bindings, &Class_hkaAnimationBinding, 0, TypeArray, TypePointer, 0, None, 32, 0},
    {Name_attachments, &Class_hkaBoneAttachment, 0, TypeArray, TypePointer, 0, None, 44, 0},
    {Name_skins, &Class_807102B0, 0, TypeArray, TypePointer, 0, None, 56, 0},
};
extern const char Name_hkaAnimationContainer[24] = "hkaAnimationContainer";
#endif

#ifdef RANGE_HkReflection_ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY
extern const char Name_ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY[] = "ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY";
extern const char Name_ATTACHMENT_TYPE_BALL_SOCKET_CONSTRAINT[] = "ATTACHMENT_TYPE_BALL_SOCKET_CONSTRAINT";
extern const char Name_ATTACHMENT_TYPE_RAGDOLL_CONSTRAINT[] = "ATTACHMENT_TYPE_RAGDOLL_CONSTRAINT";
extern const char Name_ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL[] = "ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL";
extern const char Name_ATTACHMENT_TYPE_NONE[] = "ATTACHMENT_TYPE_NONE";
extern const EnumItem Items_ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY[] = {
    {0, Name_ATTACHMENT_TYPE_KEYFRAME_RIGID_BODY},
    {1, Name_ATTACHMENT_TYPE_BALL_SOCKET_CONSTRAINT},
    {2, Name_ATTACHMENT_TYPE_RAGDOLL_CONSTRAINT},
    {3, Name_ATTACHMENT_TYPE_SET_WORLD_FROM_MODEL},
    {4, Name_ATTACHMENT_TYPE_NONE},
};
extern const char Name_AttachmentType[16] = "AttachmentType";
#endif

#ifdef RANGE_HkReflection_ROLE_DEFAULT
extern const char Name_ROLE_DEFAULT[] = "ROLE_DEFAULT";
extern const char Name_ROLE_FILE_NAME[] = "ROLE_FILE_NAME";
extern const char Name_ROLE_BONE_INDEX[] = "ROLE_BONE_INDEX";
extern const char Name_ROLE_BONE_INDEX_MAP[] = "ROLE_BONE_INDEX_MAP";
extern const char Name_ROLE_EVENT_ID[] = "ROLE_EVENT_ID";
extern const char Name_ROLE_VARIABLE_INDEX[] = "ROLE_VARIABLE_INDEX";
extern const char Name_ROLE_ATTRIBUTE_INDEX[] = "ROLE_ATTRIBUTE_INDEX";
extern const char Name_ROLE_TIME[16] = "ROLE_TIME";
extern const EnumItem Items_ROLE_DEFAULT[] = {
    {0, Name_ROLE_DEFAULT},
    {1, Name_ROLE_FILE_NAME},
    {2, Name_ROLE_BONE_INDEX},
    {3, Name_ROLE_BONE_INDEX_MAP},
    {4, Name_ROLE_EVENT_ID},
    {5, Name_ROLE_VARIABLE_INDEX},
    {6, Name_ROLE_ATTRIBUTE_INDEX},
    {7, Name_ROLE_TIME},
};
extern const char Name_FLAG_NONE[] = "FLAG_NONE";
extern const char Name_FLAG_RAGDOLL[20] = "FLAG_RAGDOLL";
extern const char Name_FLAG_NORMALIZED[] = "FLAG_NORMALIZED";
extern const char Name_FLAG_NOT_VARIABLE[] = "FLAG_NOT_VARIABLE";
extern const char Name_FLAG_HIDDEN[] = "FLAG_HIDDEN";
extern const char Name_FLAG_OUTPUT[] = "FLAG_OUTPUT";
extern const char Name_FLAG_NOT_CHARACTER_PROPERTY[] = "FLAG_NOT_CHARACTER_PROPERTY";
extern const EnumItem Items_FLAG_NONE[] = {
    {0, Name_FLAG_NONE},
    {1, Name_FLAG_RAGDOLL},
    {2, Name_FLAG_NORMALIZED},
    {4, Name_FLAG_NOT_VARIABLE},
    {8, Name_FLAG_HIDDEN},
    {16, Name_FLAG_OUTPUT},
    {32, Name_FLAG_NOT_CHARACTER_PROPERTY},
};
extern const char Name_Role[] = "Role";
extern const char Name_RoleFlags[16] = "RoleFlags";
extern const ClassEnum Enum_Role[] = {
    {Name_Role, Items_ROLE_DEFAULT, 8, 0, 0},
};
extern const ClassEnum Enum_RoleFlags[] = {
    {Name_RoleFlags, Items_FLAG_NONE, 7, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_VARIABLE_MODE_DISCARD_WHEN_INACTIVE
extern const char Name_VARIABLE_MODE_DISCARD_WHEN_INACTIVE[] = "VARIABLE_MODE_DISCARD_WHEN_INACTIVE";
extern const char Name_VARIABLE_MODE_MAINTAIN_MEMORY_WHEN_INACTIVE[] = "VARIABLE_MODE_MAINTAIN_MEMORY_WHEN_INACTIVE";
extern const char Name_VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE[48] = "VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE";
extern const EnumItem Items_VARIABLE_MODE_DISCARD_WHEN_INACTIVE[] = {
    {0, Name_VARIABLE_MODE_DISCARD_WHEN_INACTIVE},
    {1, Name_VARIABLE_MODE_MAINTAIN_MEMORY_WHEN_INACTIVE},
    {2, Name_VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE},
};
extern const char Name_VariableMode[16] = "VariableMode";
#endif

#ifdef RANGE_HkReflection_hkbBehaviorGraph
extern const Class Class_hkbVariableInfo;
extern const Class Class_hkbEventInfo;
extern const Class Class_hkbVariableValue;
extern const Class Class_hkbVariableValueSet;
extern const Class Class_hkbBehaviorGraphStringData;
extern const char Name_hkbBehaviorGraph[24] = "hkbBehaviorGraph";
extern const char Name_attributeDefaults[] = "attributeDefaults";
extern const char Name_variableInfos[] = "variableInfos";
extern const char Name_characterPropertyInfos[] = "characterPropertyInfos";
extern const char Name_eventInfos[] = "eventInfos";
extern const char Name_wordMinVariableValues[] = "wordMinVariableValues";
extern const char Name_wordMaxVariableValues[] = "wordMaxVariableValues";
extern const char Name_variableInitialValues[] = "variableInitialValues";
extern const char Name_stringData[16] = "stringData";
extern const ClassMember Members_hkbBehaviorGraphData[] = {
    {Name_attributeDefaults, 0, 0, TypeArray, TypeReal, 0, None, 8, 0},
    {Name_variableInfos, &Class_hkbVariableInfo, 0, TypeArray, TypeStruct, 0, None, 20, 0},
    {Name_characterPropertyInfos, &Class_hkbVariableInfo, 0, TypeArray, TypeStruct, 0, None, 32, 0},
    {Name_eventInfos, &Class_hkbEventInfo, 0, TypeArray, TypeStruct, 0, None, 44, 0},
    {Name_wordMinVariableValues, &Class_hkbVariableValue, 0, TypeArray, TypeStruct, 0, None, 56, 0},
    {Name_wordMaxVariableValues, &Class_hkbVariableValue, 0, TypeArray, TypeStruct, 0, None, 68, 0},
    {Name_variableInitialValues, &Class_hkbVariableValueSet, 0, TypePointer, TypeStruct, 0, None, 80, 0},
    {Name_stringData, &Class_hkbBehaviorGraphStringData, 0, TypePointer, TypeStruct, 0, None, 84, 0},
};
extern const char Name_hkbBehaviorGraphData[] = "hkbBehaviorGraphData";
extern const char Name_eventNames[] = "eventNames";
extern const char Name_attributeNames[] = "attributeNames";
extern const char Name_variableNames[] = "variableNames";
extern const char Name_characterPropertyNames[28] = "characterPropertyNames";
extern const ClassMember Members_hkbBehaviorGraphStringData[] = {
    {Name_eventNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 8, 0},
    {Name_attributeNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 20, 0},
    {Name_variableNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 32, 0},
    {Name_characterPropertyNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 44, 0},
};
extern const char Name_hkbBehaviorGraphStringData[32] = "hkbBehaviorGraphStringData";
#endif
}
