#include "Reflection.h"

using namespace Reflection;

extern "C" {
#ifdef RANGE_HkReflection_hkAlignSceneToNodeOptions
extern const char Name_invert[] = "invert";
extern const char Name_transformPositionX[] = "transformPositionX";
extern const char Name_transformPositionY[] = "transformPositionY";
extern const char Name_transformPositionZ[] = "transformPositionZ";
extern const char Name_transformRotation[] = "transformRotation";
extern const char Name_transformScale[] = "transformScale";
extern const char Name_transformSkew[] = "transformSkew";
extern const char Name_keyframe[] = "keyframe";
extern const char Name_nodeName[] = "nodeName";
extern const ClassMember Members_hkAlignSceneToNodeOptions[] = {
    {Name_invert, 0, 0, TypeBool, TypeVoid, 0, None, 8, 0},
    {Name_transformPositionX, 0, 0, TypeBool, TypeVoid, 0, None, 9, 0},
    {Name_transformPositionY, 0, 0, TypeBool, TypeVoid, 0, None, 10, 0},
    {Name_transformPositionZ, 0, 0, TypeBool, TypeVoid, 0, None, 11, 0},
    {Name_transformRotation, 0, 0, TypeBool, TypeVoid, 0, None, 12, 0},
    {Name_transformScale, 0, 0, TypeBool, TypeVoid, 0, None, 13, 0},
    {Name_transformSkew, 0, 0, TypeBool, TypeVoid, 0, None, 14, 0},
    {Name_keyframe, 0, 0, TypeInt32, TypeVoid, 0, None, 16, 0},
    {Name_nodeName, 0, 0, TypeStringPtr, TypeVoid, 0, None, 20, 0},
};
extern const char Name_hkAlignSceneToNodeOptions[32] = "hkAlignSceneToNodeOptions";
#endif

#ifdef RANGE_HkReflection_hkxAnimatedQuaternion
extern const char Name_quaternions[16] = "quaternions";
extern const ClassMember Members_hkxAnimatedQuaternion[] = {
    {Name_quaternions, 0, 0, TypeArray, TypeQuaternion, 0, None, 8, 0},
};
extern const char Name_hkxAnimatedQuaternion[24] = "hkxAnimatedQuaternion";
#endif

#ifdef RANGE_HkReflection_hkxAnimatedVector
extern const Class Class_hkReferencedObject;
extern const Class Class_hkxAttribute;
extern const Class Class_hkxAttributeGroup;
extern const char Name_hkxAnimatedVector[24] = "hkxAnimatedVector";
extern const char Name_HINT_NONE[] = "HINT_NONE";
extern const char Name_HINT_IGNORE[] = "HINT_IGNORE";
extern const char Name_HINT_TRANSFORM[] = "HINT_TRANSFORM";
extern const char Name_HINT_SCALE[] = "HINT_SCALE";
extern const char Name_HINT_TRANSFORM_AND_SCALE[] = "HINT_TRANSFORM_AND_SCALE";
extern const char Name_HINT_FLIP[16] = "HINT_FLIP";
extern const EnumItem Items_HINT_NONE[] = {
    {0, Name_HINT_NONE},
    {1, Name_HINT_IGNORE},
    {2, Name_HINT_TRANSFORM},
    {4, Name_HINT_SCALE},
    {6, Name_HINT_TRANSFORM_AND_SCALE},
    {8, Name_HINT_FLIP},
};
extern const char Name_Hint[] = "Hint";
extern const ClassEnum Enum_Hint[] = {
    {Name_Hint, Items_HINT_NONE, 6, 0, 0},
};
extern const char Name_name[] = "name";
extern const char Name_value[12] = "value";
extern const ClassMember Members_hkxAttribute[] = {
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 0, 0},
    {Name_value, &Class_hkReferencedObject, 0, TypePointer, TypeStruct, 0, None, 4, 0},
};
extern const char Name_hkxAttribute[] = "hkxAttribute";
extern const char Name_name_8065EE78[] = "name";
extern const char Name_attributes[16] = "attributes";
extern const ClassMember Members_hkxAttributeGroup[] = {
    {Name_name_8065EE78, 0, 0, TypeStringPtr, TypeVoid, 0, None, 0, 0},
    {Name_attributes, &Class_hkxAttribute, 0, TypeArray, TypeStruct, 0, None, 4, 0},
};
extern const char Name_hkxAttributeGroup[24] = "hkxAttributeGroup";
extern const char Name_attributeGroups[] = "attributeGroups";
extern const ClassMember Members_hkxAttributeHolder[] = {
    {Name_attributeGroups, &Class_hkxAttributeGroup, 0, TypeArray, TypeStruct, 0, None, 8, 0},
};
extern const char Name_hkxAttributeHolder[24] = "hkxAttributeHolder";
extern const char Name_bools[] = "bools";
extern const char Name_times[] = "times";
extern const ClassMember Members_hkxSparselyAnimatedBool[] = {
    {Name_bools, 0, 0, TypeArray, TypeBool, 0, None, 8, 0},
    {Name_times, 0, 0, TypeArray, TypeReal, 0, None, 20, 0},
};
extern const char Name_hkxSparselyAnimatedBool[] = "hkxSparselyAnimatedBool";
#endif

#ifdef RANGE_HkReflection_hkxSparselyAnimatedInt
extern const Class Class_hkxEnvironmentVariable;
extern const char Name_ints[] = "ints";
extern const char Name_times[] = "times";
extern const ClassMember Members_hkxSparselyAnimatedInt[] = {
    {Name_ints, 0, 0, TypeArray, TypeInt32, 0, None, 8, 0},
    {Name_times, 0, 0, TypeArray, TypeReal, 0, None, 20, 0},
};
extern const char Name_hkxSparselyAnimatedInt[] = "hkxSparselyAnimatedInt";
extern const char Name_strings[] = "strings";
extern const char Name_times_8065F080[] = "times";
extern const ClassMember Members_hkxSparselyAnimatedString[] = {
    {Name_strings, 0, 0, TypeArray, TypeStringPtr, 0, None, 8, 0},
    {Name_times_8065F080, 0, 0, TypeArray, TypeReal, 0, None, 20, 0},
};
extern const char Name_hkxSparselyAnimatedString[32] = "hkxSparselyAnimatedString";
extern const char Name_from[] = "from";
extern const char Name_focus[] = "focus";
extern const char Name_up[] = "up";
extern const char Name_fov[] = "fov";
extern const char Name_far[] = "far";
extern const char Name_near[] = "near";
extern const char Name_leftHanded[] = "leftHanded";
extern const ClassMember Members_hkxCamera[] = {
    {Name_from, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
    {Name_focus, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
    {Name_up, 0, 0, TypeVector4, TypeVoid, 0, None, 48, 0},
    {Name_fov, 0, 0, TypeReal, TypeVoid, 0, None, 64, 0},
    {Name_far, 0, 0, TypeReal, TypeVoid, 0, None, 68, 0},
    {Name_near, 0, 0, TypeReal, TypeVoid, 0, None, 72, 0},
    {Name_leftHanded, 0, 0, TypeBool, TypeVoid, 0, None, 76, 0},
};
extern const char Name_hkxCamera[16] = "hkxCamera";
extern const char Name_name[] = "name";
extern const char Name_value[] = "value";
extern const ClassMember Members_hkxEnvironmentVariable[] = {
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 0, 0},
    {Name_value, 0, 0, TypeStringPtr, TypeVoid, 0, None, 4, 0},
};
extern const char Name_variables[16] = "variables";
extern const ClassMember Members_variables[] = {
    {Name_variables, &Class_hkxEnvironmentVariable, 0, TypeArray, TypeStruct, 0, None, 8, 0},
};
#endif

#ifdef RANGE_HkReflection_timeMembers
extern const Class Class_hkReferencedObject;
extern const Class Class_8070F4D0;
extern const Class Class_hkxNodeAnnotationData;
extern const char Name_time[] = "time";
extern const char Name_description[16] = "description";
extern const ClassMember Members_hkxNodeAnnotationData[] = {
    {Name_time, 0, 0, TypeReal, TypeVoid, 0, None, 0, 0},
    {Name_description, 0, 0, TypeStringPtr, TypeVoid, 0, None, 4, 0},
};
extern const char Name_name[] = "name";
extern const char Name_object[] = "object";
extern const char Name_keyFrames[] = "keyFrames";
extern const char Name_children[] = "children";
extern const char Name_annotations[] = "annotations";
extern const char Name_userProperties[] = "userProperties";
extern const char Name_selected[] = "selected";
extern const ClassMember Members_name[] = {
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 20, 0},
    {Name_object, &Class_hkReferencedObject, 0, TypePointer, TypeStruct, 0, None, 24, 0},
    {Name_keyFrames, 0, 0, TypeArray, TypeMatrix4, 0, None, 28, 0},
    {Name_children, &Class_8070F4D0, 0, TypeArray, TypePointer, 0, None, 40, 0},
    {Name_annotations, &Class_hkxNodeAnnotationData, 0, TypeArray, TypeStruct, 0, None, 52, 0},
    {Name_userProperties, 0, 0, TypeStringPtr, TypeVoid, 0, None, 64, 0},
    {Name_selected, 0, 0, TypeBool, TypeVoid, 0, None, 68, 0},
};
#endif

#ifdef RANGE_HkReflection_POINT_LIGHT
extern const char Name_POINT_LIGHT[] = "POINT_LIGHT";
extern const char Name_DIRECTIONAL_LIGHT[] = "DIRECTIONAL_LIGHT";
extern const char Name_SPOT_LIGHT[16] = "SPOT_LIGHT";
extern const EnumItem Items_POINT_LIGHT[] = {
    {0, Name_POINT_LIGHT},
    {1, Name_DIRECTIONAL_LIGHT},
    {2, Name_SPOT_LIGHT},
};
extern const char Name_LightType[] = "LightType";
extern const ClassEnum Enum_LightType[] = {
    {Name_LightType, Items_POINT_LIGHT, 3, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkxLight
extern const char Name_hkxLight[16] = "hkxLight";
extern const char Name_TEX_UNKNOWN[] = "TEX_UNKNOWN";
extern const char Name_TEX_DIFFUSE[] = "TEX_DIFFUSE";
extern const char Name_TEX_REFLECTION[] = "TEX_REFLECTION";
extern const char Name_TEX_BUMP[] = "TEX_BUMP";
extern const char Name_TEX_NORMAL[] = "TEX_NORMAL";
extern const char Name_TEX_DISPLACEMENT[] = "TEX_DISPLACEMENT";
extern const char Name_TEX_SPECULAR[] = "TEX_SPECULAR";
extern const char Name_TEX_SPECULARANDGLOSS[] = "TEX_SPECULARANDGLOSS";
extern const char Name_TEX_OPACITY[] = "TEX_OPACITY";
extern const char Name_TEX_EMISSIVE[] = "TEX_EMISSIVE";
extern const char Name_TEX_REFRACTION[] = "TEX_REFRACTION";
extern const char Name_TEX_GLOSS[16] = "TEX_GLOSS";
extern const char Name_TEX_NOTEXPORTED[] = "TEX_NOTEXPORTED";
extern const EnumItem Items_TEX_UNKNOWN[] = {
    {0, Name_TEX_UNKNOWN},
    {1, Name_TEX_DIFFUSE},
    {2, Name_TEX_REFLECTION},
    {3, Name_TEX_BUMP},
    {4, Name_TEX_NORMAL},
    {5, Name_TEX_DISPLACEMENT},
    {6, Name_TEX_SPECULAR},
    {7, Name_TEX_SPECULARANDGLOSS},
    {8, Name_TEX_OPACITY},
    {9, Name_TEX_EMISSIVE},
    {10, Name_TEX_REFRACTION},
    {11, Name_TEX_GLOSS},
    {12, Name_TEX_NOTEXPORTED},
};
extern const char Name_TextureType[] = "TextureType";
extern const ClassEnum Enum_TextureType[] = {
    {Name_TextureType, Items_TEX_UNKNOWN, 13, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_EFFECT_TYPE_INVALID
extern const char Name_EFFECT_TYPE_INVALID[] = "EFFECT_TYPE_INVALID";
extern const char Name_EFFECT_TYPE_UNKNOWN[] = "EFFECT_TYPE_UNKNOWN";
extern const char Name_EFFECT_TYPE_HLSL_FX_INLINE[] = "EFFECT_TYPE_HLSL_FX_INLINE";
extern const char Name_EFFECT_TYPE_CG_FX_INLINE[] = "EFFECT_TYPE_CG_FX_INLINE";
extern const char Name_EFFECT_TYPE_HLSL_FX_FILENAME[] = "EFFECT_TYPE_HLSL_FX_FILENAME";
extern const char Name_EFFECT_TYPE_CG_FX_FILENAME[] = "EFFECT_TYPE_CG_FX_FILENAME";
extern const char Name_EFFECT_TYPE_MAX_ID[] = "EFFECT_TYPE_MAX_ID";
extern const EnumItem Items_EFFECT_TYPE_INVALID[] = {
    {0, Name_EFFECT_TYPE_INVALID},
    {1, Name_EFFECT_TYPE_UNKNOWN},
    {2, Name_EFFECT_TYPE_HLSL_FX_INLINE},
    {3, Name_EFFECT_TYPE_CG_FX_INLINE},
    {4, Name_EFFECT_TYPE_HLSL_FX_FILENAME},
    {5, Name_EFFECT_TYPE_CG_FX_FILENAME},
    {6, Name_EFFECT_TYPE_MAX_ID},
};
extern const char Name_EffectType[] = "EffectType";
extern const ClassEnum Enum_EffectType[] = {
    {Name_EffectType, Items_EFFECT_TYPE_INVALID, 7, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkxMaterialEffect
extern const char Name_hkxMaterialEffect[24] = "hkxMaterialEffect";
extern const char Name_EFFECT_TYPE_INVALID[] = "EFFECT_TYPE_INVALID";
extern const char Name_EFFECT_TYPE_UNKNOWN[] = "EFFECT_TYPE_UNKNOWN";
extern const char Name_EFFECT_TYPE_HLSL_INLINE[] = "EFFECT_TYPE_HLSL_INLINE";
extern const char Name_EFFECT_TYPE_CG_INLINE[] = "EFFECT_TYPE_CG_INLINE";
extern const char Name_EFFECT_TYPE_HLSL_FILENAME[32] = "EFFECT_TYPE_HLSL_FILENAME";
extern const char Name_EFFECT_TYPE_CG_FILENAME[] = "EFFECT_TYPE_CG_FILENAME";
extern const char Name_EFFECT_TYPE_MAX_ID[24] = "EFFECT_TYPE_MAX_ID";
extern const EnumItem Items_EFFECT_TYPE_INVALID[] = {
    {0, Name_EFFECT_TYPE_INVALID},
    {1, Name_EFFECT_TYPE_UNKNOWN},
    {2, Name_EFFECT_TYPE_HLSL_INLINE},
    {3, Name_EFFECT_TYPE_CG_INLINE},
    {4, Name_EFFECT_TYPE_HLSL_FILENAME},
    {5, Name_EFFECT_TYPE_CG_FILENAME},
    {6, Name_EFFECT_TYPE_MAX_ID},
};
extern const char Name_ShaderType[] = "ShaderType";
extern const ClassEnum Enum_ShaderType[] = {
    {Name_ShaderType, Items_EFFECT_TYPE_INVALID, 7, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkxMaterialShader
extern const Class Class_hkxMaterialShader;
extern const char Name_hkxMaterialShader[24] = "hkxMaterialShader";
extern const char Name_shaders[] = "shaders";
extern const ClassMember Members_hkxMaterialShaderSet[] = {
    {Name_shaders, &Class_hkxMaterialShader, 0, TypeArray, TypePointer, 0, None, 8, 0},
};
extern const char Name_hkxMaterialShaderSet[] = "hkxMaterialShaderSet";
extern const char Name_filename[] = "filename";
extern const char Name_name[] = "name";
extern const char Name_originalFilename[] = "originalFilename";
extern const ClassMember Members_hkxTextureFile[] = {
    {Name_filename, 0, 0, TypeStringPtr, TypeVoid, 0, None, 8, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 12, 0},
    {Name_originalFilename, 0, 0, TypeStringPtr, TypeVoid, 0, None, 16, 0},
};
extern const char Name_hkxTextureFile[] = "hkxTextureFile";
extern const char Name_fileType[] = "fileType";
extern const char Name_data[] = "data";
extern const char Name_name_8065FA9C[] = "name";
extern const char Name_originalFilename_8065FAA4[] = "originalFilename";
extern const ClassMember Members_hkxTextureInplace[] = {
    {Name_fileType, 0, 0, TypeChar, TypeVoid, 4, None, 8, 0},
    {Name_data, 0, 0, TypeArray, TypeUint8, 0, None, 12, 0},
    {Name_name_8065FA9C, 0, 0, TypeStringPtr, TypeVoid, 0, None, 24, 0},
    {Name_originalFilename_8065FAA4, 0, 0, TypeStringPtr, TypeVoid, 0, None, 28, 0},
};
extern const char Name_hkxTextureInplace[24] = "hkxTextureInplace";
extern const char Name_selectedEdges[] = "selectedEdges";
extern const ClassMember Members_hkxEdgeSelectionChannel[] = {
    {Name_selectedEdges, 0, 0, TypeArray, TypeInt32, 0, None, 8, 0},
};
extern const char Name_hkxEdgeSelectionChannel[] = "hkxEdgeSelectionChannel";
extern const char Name_selectedTriangles[24] = "selectedTriangles";
extern const ClassMember Members_hkxTriangleSelectionChannel[] = {
    {Name_selectedTriangles, 0, 0, TypeArray, TypeInt32, 0, None, 8, 0},
};
extern const char Name_hkxTriangleSelectionChannel[32] = "hkxTriangleSelectionChannel";
#endif

#ifdef RANGE_HkReflection_hkxVertexIntDataChannel
extern const char Name_perVertexInts[] = "perVertexInts";
extern const ClassMember Members_hkxVertexIntDataChannel[] = {
    {Name_perVertexInts, 0, 0, TypeArray, TypeInt32, 0, None, 8, 0},
};
extern const char Name_hkxVertexIntDataChannel[] = "hkxVertexIntDataChannel";
extern const char Name_selectedVertices[24] = "selectedVertices";
extern const ClassMember Members_hkxVertexSelectionChannel[] = {
    {Name_selectedVertices, 0, 0, TypeArray, TypeInt32, 0, None, 8, 0},
};
extern const char Name_hkxVertexSelectionChannel[32] = "hkxVertexSelectionChannel";
extern const char Name_perVertexVectors[24] = "perVertexVectors";
extern const ClassMember Members_hkxVertexVectorDataChannel[] = {
    {Name_perVertexVectors, 0, 0, TypeArray, TypeVector4, 0, None, 8, 0},
};
extern const char Name_hkxVertexVectorDataChannel[32] = "hkxVertexVectorDataChannel";
extern const char Name_INDEX_TYPE_INVALID[] = "INDEX_TYPE_INVALID";
extern const char Name_INDEX_TYPE_TRI_LIST[] = "INDEX_TYPE_TRI_LIST";
extern const char Name_INDEX_TYPE_TRI_STRIP[] = "INDEX_TYPE_TRI_STRIP";
extern const char Name_INDEX_TYPE_TRI_FAN[] = "INDEX_TYPE_TRI_FAN";
extern const char Name_INDEX_TYPE_MAX_ID[] = "INDEX_TYPE_MAX_ID";
extern const EnumItem Items_INDEX_TYPE_INVALID[] = {
    {0, Name_INDEX_TYPE_INVALID},
    {1, Name_INDEX_TYPE_TRI_LIST},
    {2, Name_INDEX_TYPE_TRI_STRIP},
    {3, Name_INDEX_TYPE_TRI_FAN},
    {4, Name_INDEX_TYPE_MAX_ID},
};
extern const char Name_IndexType[] = "IndexType";
extern const ClassEnum Enum_IndexType[] = {
    {Name_IndexType, Items_INDEX_TYPE_INVALID, 5, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkxIndexBuffer
extern const Class Class_hkxMeshSection;
extern const Class Class_hkxMeshUserChannelInfo;
extern const char Name_hkxIndexBuffer[] = "hkxIndexBuffer";
extern const char Name_name[] = "name";
extern const char Name_className[16] = "className";
extern const ClassMember Members_hkxMeshUserChannelInfo[] = {
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 20, 0},
    {Name_className, 0, 0, TypeStringPtr, TypeVoid, 0, None, 24, 0},
};
extern const char Name_sections[] = "sections";
extern const char Name_userChannelInfos[] = "userChannelInfos";
extern const ClassMember Members_sections[] = {
    {Name_sections, &Class_hkxMeshSection, 0, TypeArray, TypePointer, 0, None, 8, 0},
    {Name_userChannelInfos, &Class_hkxMeshUserChannelInfo, 0, TypeArray, TypePointer, 0, None, 20, 0},
};
#endif

#ifdef RANGE_HkReflection_hkxMeshSection
extern const Class Class_8070F9D0;
extern const Class Class_hkxIndexBuffer;
extern const Class Class_8070F590;
extern const Class Class_hkReferencedObject;
extern const Class Class_hkxVertexBufferVertexData;
extern const Class Class_8070FA50;
extern const char Name_vertexBuffer[] = "vertexBuffer";
extern const char Name_indexBuffers[] = "indexBuffers";
extern const char Name_material[] = "material";
extern const char Name_userChannels[20] = "userChannels";
extern const ClassMember Members_hkxMeshSection[] = {
    {Name_vertexBuffer, &Class_8070F9D0, 0, TypePointer, TypeStruct, 0, None, 8, 0},
    {Name_indexBuffers, &Class_hkxIndexBuffer, 0, TypeArray, TypePointer, 0, None, 12, 0},
    {Name_material, &Class_8070F590, 0, TypePointer, TypeStruct, 0, None, 24, 0},
    {Name_userChannels, &Class_hkReferencedObject, 0, TypeArray, TypePointer, 0, None, 28, 0},
};
extern const char Name_hkxMeshSection[] = "hkxMeshSection";
extern const char Name_vectorData[] = "vectorData";
extern const char Name_floatData[] = "floatData";
extern const char Name_uint32Data[] = "uint32Data";
extern const char Name_uint16Data[] = "uint16Data";
extern const char Name_uint8Data[] = "uint8Data";
extern const char Name_numVerts[] = "numVerts";
extern const char Name_vectorStride[] = "vectorStride";
extern const char Name_floatStride[] = "floatStride";
extern const char Name_uint32Stride[] = "uint32Stride";
extern const char Name_uint16Stride[] = "uint16Stride";
extern const char Name_uint8Stride[] = "uint8Stride";
extern const ClassMember Members_hkxVertexBufferVertexData[] = {
    {Name_vectorData, 0, 0, TypeArray, TypeVector4, 0, None, 0, 0},
    {Name_floatData, 0, 0, TypeArray, TypeReal, 0, None, 12, 0},
    {Name_uint32Data, 0, 0, TypeArray, TypeUint32, 0, None, 24, 0},
    {Name_uint16Data, 0, 0, TypeArray, TypeUint16, 0, None, 36, 0},
    {Name_uint8Data, 0, 0, TypeArray, TypeUint8, 0, None, 48, 0},
    {Name_numVerts, 0, 0, TypeUint32, TypeVoid, 0, None, 60, 0},
    {Name_vectorStride, 0, 0, TypeUint32, TypeVoid, 0, None, 64, 0},
    {Name_floatStride, 0, 0, TypeUint32, TypeVoid, 0, None, 68, 0},
    {Name_uint32Stride, 0, 0, TypeUint32, TypeVoid, 0, None, 72, 0},
    {Name_uint16Stride, 0, 0, TypeUint32, TypeVoid, 0, None, 76, 0},
    {Name_uint8Stride, 0, 0, TypeUint32, TypeVoid, 0, None, 80, 0},
};
extern const char Name_data[] = "data";
extern const char Name_desc[] = "desc";
extern const ClassMember Members_data[] = {
    {Name_data, &Class_hkxVertexBufferVertexData, 0, TypeStruct, TypeVoid, 0, None, 8, 0},
    {Name_desc, &Class_8070FA50, 0, TypeStruct, TypeVoid, 0, None, 92, 0},
};
#endif

#ifdef RANGE_HkReflection_HKX_DT_NONE
extern const char Name_HKX_DT_NONE[] = "HKX_DT_NONE";
extern const char Name_HKX_DT_UINT8[] = "HKX_DT_UINT8";
extern const char Name_HKX_DT_INT16[] = "HKX_DT_INT16";
extern const char Name_HKX_DT_UINT32[] = "HKX_DT_UINT32";
extern const char Name_HKX_DT_FLOAT[] = "HKX_DT_FLOAT";
extern const char Name_HKX_DT_FLOAT2[] = "HKX_DT_FLOAT2";
extern const char Name_HKX_DT_FLOAT3[] = "HKX_DT_FLOAT3";
extern const char Name_HKX_DT_FLOAT4[20] = "HKX_DT_FLOAT4";
extern const EnumItem Items_HKX_DT_NONE[] = {
    {0, Name_HKX_DT_NONE},
    {1, Name_HKX_DT_UINT8},
    {2, Name_HKX_DT_INT16},
    {3, Name_HKX_DT_UINT32},
    {4, Name_HKX_DT_FLOAT},
    {5, Name_HKX_DT_FLOAT2},
    {6, Name_HKX_DT_FLOAT3},
    {7, Name_HKX_DT_FLOAT4},
};
extern const char Name_HKX_DU_NONE[16] = "HKX_DU_NONE";
extern const char Name_HKX_DU_POSITION[] = "HKX_DU_POSITION";
extern const char Name_HKX_DU_COLOR[] = "HKX_DU_COLOR";
extern const char Name_HKX_DU_NORMAL[] = "HKX_DU_NORMAL";
extern const char Name_HKX_DU_TANGENT[] = "HKX_DU_TANGENT";
extern const char Name_HKX_DU_BINORMAL[] = "HKX_DU_BINORMAL";
extern const char Name_HKX_DU_TEXCOORD[] = "HKX_DU_TEXCOORD";
extern const char Name_HKX_DU_BLENDWEIGHTS[] = "HKX_DU_BLENDWEIGHTS";
extern const char Name_HKX_DU_BLENDINDICES[] = "HKX_DU_BLENDINDICES";
extern const char Name_HKX_DU_USERDATA[] = "HKX_DU_USERDATA";
extern const EnumItem Items_HKX_DU_NONE[] = {
    {0, Name_HKX_DU_NONE},
    {1, Name_HKX_DU_POSITION},
    {2, Name_HKX_DU_COLOR},
    {4, Name_HKX_DU_NORMAL},
    {8, Name_HKX_DU_TANGENT},
    {16, Name_HKX_DU_BINORMAL},
    {32, Name_HKX_DU_TEXCOORD},
    {64, Name_HKX_DU_BLENDWEIGHTS},
    {128, Name_HKX_DU_BLENDINDICES},
    {256, Name_HKX_DU_USERDATA},
};
extern const char Name_DataType[] = "DataType";
extern const char Name_DataUsage[] = "DataUsage";
extern const ClassEnum Enum_DataType[] = {
    {Name_DataType, Items_HKX_DT_NONE, 8, 0, 0},
};
extern const ClassEnum Enum_DataUsage[] = {
    {Name_DataUsage, Items_HKX_DU_NONE, 10, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_declsMembers
extern const Class Class_hkxVertexDescriptionElementDecl;
extern const char Name_decls[] = "decls";
extern const ClassMember Members_decls[] = {
    {Name_decls, &Class_hkxVertexDescriptionElementDecl, 0, TypeArray, TypeStruct, 0, None, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_modellerMembers
extern const Class Class_8070F4D0;
extern const Class Class_hkxNodeSelectionSet;
extern const Class Class_hkxCamera;
extern const Class Class_hkxLight;
extern const Class Class_8070F910;
extern const Class Class_8070F590;
extern const Class Class_hkxTextureInplace;
extern const Class Class_hkxTextureFile;
extern const Class Class_hkxSkinBinding;
extern const char Name_modeller[] = "modeller";
extern const char Name_asset[] = "asset";
extern const char Name_sceneLength[] = "sceneLength";
extern const char Name_rootNode[] = "rootNode";
extern const char Name_selectionSets[20] = "selectionSets";
extern const char Name_cameras[] = "cameras";
extern const char Name_lights[] = "lights";
extern const char Name_meshes[] = "meshes";
extern const char Name_materials[16] = "materials";
extern const char Name_inplaceTextures[] = "inplaceTextures";
extern const char Name_externalTextures[] = "externalTextures";
extern const char Name_skinBindings[] = "skinBindings";
extern const char Name_appliedTransform[] = "appliedTransform";
extern const ClassMember Members_hkxScene[] = {
    {Name_modeller, 0, 0, TypeStringPtr, TypeVoid, 0, None, 8, 0},
    {Name_asset, 0, 0, TypeStringPtr, TypeVoid, 0, None, 12, 0},
    {Name_sceneLength, 0, 0, TypeReal, TypeVoid, 0, None, 16, 0},
    {Name_rootNode, &Class_8070F4D0, 0, TypePointer, TypeStruct, 0, None, 20, 0},
    {Name_selectionSets, &Class_hkxNodeSelectionSet, 0, TypeArray, TypePointer, 0, None, 24, 0},
    {Name_cameras, &Class_hkxCamera, 0, TypeArray, TypePointer, 0, None, 36, 0},
    {Name_lights, &Class_hkxLight, 0, TypeArray, TypePointer, 0, None, 48, 0},
    {Name_meshes, &Class_8070F910, 0, TypeArray, TypePointer, 0, None, 60, 0},
    {Name_materials, &Class_8070F590, 0, TypeArray, TypePointer, 0, None, 72, 0},
    {Name_inplaceTextures, &Class_hkxTextureInplace, 0, TypeArray, TypePointer, 0, None, 84, 0},
    {Name_externalTextures, &Class_hkxTextureFile, 0, TypeArray, TypePointer, 0, None, 96, 0},
    {Name_skinBindings, &Class_hkxSkinBinding, 0, TypeArray, TypePointer, 0, None, 108, 0},
    {Name_appliedTransform, 0, 0, TypeMatrix3, TypeVoid, 0, None, 128, 0},
};
#endif

#ifdef RANGE_HkReflection_hkxNodeSelectionSet
extern const Class Class_8070F4D0;
extern const Class Class_8070F910;
extern const char Name_selectedNodes[] = "selectedNodes";
extern const char Name_name[] = "name";
extern const ClassMember Members_hkxNodeSelectionSet[] = {
    {Name_selectedNodes, &Class_8070F4D0, 0, TypeArray, TypePointer, 0, None, 20, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 32, 0},
};
extern const char Name_hkxNodeSelectionSet[24] = "hkxNodeSelectionSet";
extern const char Name_mesh[] = "mesh";
extern const char Name_mapping[] = "mapping";
extern const char Name_bindPose[] = "bindPose";
extern const char Name_initSkinTransform[] = "initSkinTransform";
extern const ClassMember Members_hkxSkinBinding[] = {
    {Name_mesh, &Class_8070F910, 0, TypePointer, TypeStruct, 0, None, 8, 0},
    {Name_mapping, &Class_8070F4D0, 0, TypeArray, TypePointer, 0, None, 12, 0},
    {Name_bindPose, 0, 0, TypeArray, TypeMatrix4, 0, None, 24, 0},
    {Name_initSkinTransform, 0, 0, TypeMatrix4, TypeVoid, 0, None, 48, 0},
};
extern const char Name_hkxSkinBinding[] = "hkxSkinBinding";
extern const char Name_hkObjectCopier[16] = "hkObjectCopier";
#endif

#ifdef RANGE_HkReflection_hkStreamWriter_806610B8
extern const char Name_magic[];
extern const char Name_userTag[];
extern const char Name_fileVersion[];
extern const char Name_layoutRules[];
extern const char Name_numSections[];
extern const char Name_contentsSectionIndex[];
extern const char Name_contentsSectionOffset[];
extern const char Name_contentsClassNameSectionIndex[];
extern const char Name_contentsClassNameSectionOffset[];
extern const char Name_contentsVersion[];
extern const char Name_pad[];
extern const char Name_hkStreamWriter[] = "hkStreamWriter";
extern const ClassMember Members_magic[] = {
    {Name_magic, 0, 0, TypeInt32, TypeVoid, 2, None, 0, 0},
    {Name_userTag, 0, 0, TypeInt32, TypeVoid, 0, None, 8, 0},
    {Name_fileVersion, 0, 0, TypeInt32, TypeVoid, 0, None, 12, 0},
    {Name_layoutRules, 0, 0, TypeUint8, TypeVoid, 4, None, 16, 0},
    {Name_numSections, 0, 0, TypeInt32, TypeVoid, 0, None, 20, 0},
    {Name_contentsSectionIndex, 0, 0, TypeInt32, TypeVoid, 0, None, 24, 0},
    {Name_contentsSectionOffset, 0, 0, TypeInt32, TypeVoid, 0, None, 28, 0},
    {Name_contentsClassNameSectionIndex, 0, 0, TypeInt32, TypeVoid, 0, None, 32, 0},
    {Name_contentsClassNameSectionOffset, 0, 0, TypeInt32, TypeVoid, 0, None, 36, 0},
    {Name_contentsVersion, 0, 0, TypeChar, TypeVoid, 16, None, 40, 0},
    {Name_pad, 0, 0, TypeInt32, TypeVoid, 2, None, 56, 0},
};
#endif

#ifdef RANGE_HkReflection_sectionTagMembers
extern const char Name_sectionTag[];
extern const char Name_nullByte[];
extern const char Name_absoluteDataStart[];
extern const char Name_localFixupsOffset[];
extern const char Name_globalFixupsOffset[];
extern const char Name_virtualFixupsOffset[];
extern const char Name_exportsOffset[];
extern const char Name_importsOffset[];
extern const char Name_endOffset[];
extern const ClassMember Members_sectionTag[] = {
    {Name_sectionTag, 0, 0, TypeChar, TypeVoid, 19, None, 0, 0},
    {Name_nullByte, 0, 0, TypeChar, TypeVoid, 0, None, 19, 0},
    {Name_absoluteDataStart, 0, 0, TypeInt32, TypeVoid, 0, None, 20, 0},
    {Name_localFixupsOffset, 0, 0, TypeInt32, TypeVoid, 0, None, 24, 0},
    {Name_globalFixupsOffset, 0, 0, TypeInt32, TypeVoid, 0, None, 28, 0},
    {Name_virtualFixupsOffset, 0, 0, TypeInt32, TypeVoid, 0, None, 32, 0},
    {Name_exportsOffset, 0, 0, TypeInt32, TypeVoid, 0, None, 36, 0},
    {Name_importsOffset, 0, 0, TypeInt32, TypeVoid, 0, None, 40, 0},
    {Name_endOffset, 0, 0, TypeInt32, TypeVoid, 0, None, 44, 0},
};
#endif

#ifdef RANGE_HkReflection_nameMembers_80662250
extern const char Name_name[];
extern const char Name_className[];
extern const char Name_variant[];
extern const Class Class_hkReferencedObject;
extern const char Name_namedVariants[];
extern const Class Class_8070FE40;
extern const ClassMember Members_name[] = {
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 0, 0},
    {Name_className, 0, 0, TypeStringPtr, TypeVoid, 0, None, 4, 0},
    {Name_variant, &Class_hkReferencedObject, 0, TypePointer, TypeStruct, 0, None, 8, 0},
};
extern const ClassMember Members_namedVariants[] = {
    {Name_namedVariants, &Class_8070FE40, 0, TypeArray, TypeStruct, 0, None, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_POLAR32
extern const char Name_POLAR32[] = "POLAR32";
extern const char Name_THREECOMP40[] = "THREECOMP40";
extern const char Name_THREECOMP48[] = "THREECOMP48";
extern const char Name_THREECOMP24[] = "THREECOMP24";
extern const char Name_STRAIGHT16[] = "STRAIGHT16";
extern const char Name_UNCOMPRESSED[] = "UNCOMPRESSED";
extern const EnumItem Items_POLAR32[] = {
    {0, Name_POLAR32},
    {1, Name_THREECOMP40},
    {2, Name_THREECOMP48},
    {3, Name_THREECOMP24},
    {4, Name_STRAIGHT16},
    {5, Name_UNCOMPRESSED},
};
extern const char Name_BITS8[] = "BITS8";
extern const char Name_BITS16[] = "BITS16";
extern const EnumItem Items_BITS8[] = {
    {0, Name_BITS8},
    {1, Name_BITS16},
};
extern const char Name_RotationQuantization[] = "RotationQuantization";
extern const char Name_ScalarQuantization[24] = "ScalarQuantization";
extern const ClassEnum Enum_RotationQuantization[] = {
    {Name_RotationQuantization, Items_POLAR32, 6, 0, 0},
};
extern const ClassEnum Enum_ScalarQuantization[] = {
    {Name_ScalarQuantization, Items_BITS8, 2, 0, 0},
};
#endif
}
