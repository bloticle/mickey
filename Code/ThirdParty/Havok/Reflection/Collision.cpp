#include "Reflection.h"

using namespace Reflection;

extern "C" {
#ifdef RANGE_HkReflection_hkpAgent1nSector
extern const char Name_bytesAllocated[] = "bytesAllocated";
extern const char Name_pad0[] = "pad0";
extern const char Name_pad1[] = "pad1";
extern const char Name_pad2[] = "pad2";
extern const char Name_data[] = "data";
extern const ClassMember Members_hkpAgent1nSector[] = {
    {Name_bytesAllocated, 0, 0, TypeUint32, TypeVoid, 0, None, 0, 0},
    {Name_pad0, 0, 0, TypeUint32, TypeVoid, 0, None, 4, 0},
    {Name_pad1, 0, 0, TypeUint32, TypeVoid, 0, None, 8, 0},
    {Name_pad2, 0, 0, TypeUint32, TypeVoid, 0, None, 12, 0},
    {Name_data, 0, 0, TypeUint8, TypeVoid, 496, None, 16, 0},
};
extern const char Name_hkpAgent1nSector[24] = "hkpAgent1nSector";
#endif

#ifdef RANGE_HkReflection_hkpLinkedCollidable
extern const char Name_collisionEntries[24] = "collisionEntries";
extern const ClassMember Members_hkpLinkedCollidable[] = {
    {Name_collisionEntries, 0, 0, TypeArray, TypeVoid, 0, SerializeIgnored, 80, 0},
};
extern const char Name_hkpLinkedCollidable[24] = "hkpLinkedCollidable";
#endif

#ifdef RANGE_HkReflection_hkpBroadPhaseHandle
extern const char Name_id[8] = "id";
extern const ClassMember Members_hkpBroadPhaseHandle[] = {
    {Name_id, 0, 0, TypeUint32, TypeVoid, 0, SerializeIgnored, 0, 0},
};
extern const char Name_hkpBroadPhaseHandle[24] = "hkpBroadPhaseHandle";
#endif

#ifdef RANGE_HkReflection_hkpTypedBroadPhaseHandle
extern const char Name_type[] = "type";
extern const char Name_ownerOffset[] = "ownerOffset";
extern const char Name_objectQualityType[] = "objectQualityType";
extern const char Name_collisionFilterInfo[24] = "collisionFilterInfo";
extern const ClassMember Members_hkpTypedBroadPhaseHandle[] = {
    {Name_type, 0, 0, TypeInt8, TypeVoid, 0, None, 4, 0},
    {Name_ownerOffset, 0, 0, TypeInt8, TypeVoid, 0, SerializeIgnored, 5, 0},
    {Name_objectQualityType, 0, 0, TypeInt8, TypeVoid, 0, None, 6, 0},
    {Name_collisionFilterInfo, 0, 0, TypeUint32, TypeVoid, 0, None, 8, 0},
};
extern const char Name_hkpTypedBroadPhaseHandle[32] = "hkpTypedBroadPhaseHandle";
#endif

#ifdef RANGE_HkReflection_hkpDefaultConvexListFilter
extern const Class Class_hkpCollisionFilter;
extern const char Name_hkpDefaultConvexListFilter[32] = "hkpDefaultConvexListFilter";
extern const char Name_nextFreeSystemGroup[] = "nextFreeSystemGroup";
extern const char Name_collisionLookupTable[] = "collisionLookupTable";
extern const char Name_pad256[12] = "pad256";
extern const ClassMember Members_hkpGroupFilter[] = {
    {Name_nextFreeSystemGroup, 0, 0, TypeInt32, TypeVoid, 0, None, 48, 0},
    {Name_collisionLookupTable, 0, 0, TypeUint32, TypeVoid, 32, None, 52, 0},
    {Name_pad256, 0, 0, TypeVector4, TypeVoid, 4, None, 192, 0},
};
extern const char Name_hkpGroupFilter[] = "hkpGroupFilter";
extern const char Name_collisionFilters[24] = "collisionFilters";
extern const ClassMember Members_hkpCollisionFilterList[] = {
    {Name_collisionFilters, &Class_hkpCollisionFilter, 0, TypeArray, TypePointer, 0, None, 48, 0},
};
extern const char Name_hkpCollisionFilterList[] = "hkpCollisionFilterList";
extern const char Name_hkpNullCollisionFilter[] = "hkpNullCollisionFilter";
extern const char Name_hkpCollidableCollidableFilter[] = "hkpCollidableCollidableFilter";
extern const char Name_HK_FILTER_UNKNOWN[] = "HK_FILTER_UNKNOWN";
extern const char Name_HK_FILTER_NULL[20] = "HK_FILTER_NULL";
extern const char Name_HK_FILTER_GROUP[] = "HK_FILTER_GROUP";
extern const char Name_HK_FILTER_LIST[] = "HK_FILTER_LIST";
extern const char Name_HK_FILTER_CUSTOM[] = "HK_FILTER_CUSTOM";
extern const char Name_HK_FILTER_PAIR[] = "HK_FILTER_PAIR";
extern const char Name_HK_FILTER_CONSTRAINT[28] = "HK_FILTER_CONSTRAINT";
extern const EnumItem Items_HK_FILTER_UNKNOWN[] = {
    {0, Name_HK_FILTER_UNKNOWN},
    {1, Name_HK_FILTER_NULL},
    {2, Name_HK_FILTER_GROUP},
    {3, Name_HK_FILTER_LIST},
    {4, Name_HK_FILTER_CUSTOM},
    {5, Name_HK_FILTER_PAIR},
    {6, Name_HK_FILTER_CONSTRAINT},
};
extern const char Name_hkpFilterType[16] = "hkpFilterType";
#endif

#ifdef RANGE_HkReflection_hkpCollisionFilter
extern const char Name_hkpCollisionFilter[24] = "hkpCollisionFilter";
extern const char Name_TREAT_CONVEX_LIST_AS_NORMAL[] = "TREAT_CONVEX_LIST_AS_NORMAL";
extern const char Name_TREAT_CONVEX_LIST_AS_LIST[] = "TREAT_CONVEX_LIST_AS_LIST";
extern const char Name_TREAT_CONVEX_LIST_AS_CONVEX[32] = "TREAT_CONVEX_LIST_AS_CONVEX";
extern const EnumItem Items_TREAT_CONVEX_LIST_AS_NORMAL[] = {
    {0, Name_TREAT_CONVEX_LIST_AS_NORMAL},
    {1, Name_TREAT_CONVEX_LIST_AS_LIST},
    {2, Name_TREAT_CONVEX_LIST_AS_CONVEX},
};
extern const char Name_ConvexListCollisionType[] = "ConvexListCollisionType";
extern const ClassEnum Enum_ConvexListCollisionType[] = {
    {Name_ConvexListCollisionType, Items_TREAT_CONVEX_LIST_AS_NORMAL, 3, 0, 0},
};
extern const char Name_hkpConvexListFilter[] = "hkpConvexListFilter";
extern const char Name_hkpShapeCollectionFilter[32] = "hkpShapeCollectionFilter";
#endif

#ifdef RANGE_HkReflection_MATERIAL_NONE
extern const char Name_MATERIAL_NONE[] = "MATERIAL_NONE";
extern const char Name_MATERIAL_SINGLE_VALUE_PER_CHUNK[] = "MATERIAL_SINGLE_VALUE_PER_CHUNK";
extern const char Name_MATERIAL_ONE_BYTE_PER_TRIANGLE[] = "MATERIAL_ONE_BYTE_PER_TRIANGLE";
extern const char Name_MATERIAL_TWO_BYTES_PER_TRIANGLE[] = "MATERIAL_TWO_BYTES_PER_TRIANGLE";
extern const char Name_MATERIAL_FOUR_BYTES_PER_TRIANGLE[40] = "MATERIAL_FOUR_BYTES_PER_TRIANGLE";
extern const EnumItem Items_MATERIAL_NONE[] = {
    {0, Name_MATERIAL_NONE},
    {1, Name_MATERIAL_SINGLE_VALUE_PER_CHUNK},
    {2, Name_MATERIAL_ONE_BYTE_PER_TRIANGLE},
    {3, Name_MATERIAL_TWO_BYTES_PER_TRIANGLE},
    {4, Name_MATERIAL_FOUR_BYTES_PER_TRIANGLE},
};
extern const char Name_MaterialType[16] = "MaterialType";
#endif

#ifdef RANGE_HkReflection_INDICES_INVALID
extern const char Name_INDICES_INVALID[] = "INDICES_INVALID";
extern const char Name_INDICES_INT8[] = "INDICES_INT8";
extern const char Name_INDICES_INT16[] = "INDICES_INT16";
extern const char Name_INDICES_INT32[] = "INDICES_INT32";
extern const char Name_INDICES_MAX_ID[] = "INDICES_MAX_ID";
extern const EnumItem Items_INDICES_INVALID[] = {
    {0, Name_INDICES_INVALID},
    {1, Name_INDICES_INT8},
    {2, Name_INDICES_INT16},
    {3, Name_INDICES_INT32},
    {4, Name_INDICES_MAX_ID},
};
extern const char Name_MATERIAL_INDICES_INVALID[] = "MATERIAL_INDICES_INVALID";
extern const char Name_MATERIAL_INDICES_INT8[] = "MATERIAL_INDICES_INT8";
extern const char Name_MATERIAL_INDICES_INT16[28] = "MATERIAL_INDICES_INT16";
extern const char Name_MATERIAL_INDICES_MAX_ID[] = "MATERIAL_INDICES_MAX_ID";
extern const EnumItem Items_MATERIAL_INDICES_INVALID[] = {
    {0, Name_MATERIAL_INDICES_INVALID},
    {1, Name_MATERIAL_INDICES_INT8},
    {2, Name_MATERIAL_INDICES_INT16},
    {3, Name_MATERIAL_INDICES_MAX_ID},
};
extern const char Name_SUBPART_TRIANGLES[] = "SUBPART_TRIANGLES";
extern const char Name_SUBPART_SHAPE[20] = "SUBPART_SHAPE";
extern const EnumItem Items_SUBPART_TRIANGLES[] = {
    {0, Name_SUBPART_TRIANGLES},
    {1, Name_SUBPART_SHAPE},
};
extern const char Name_IndexStridingType[] = "IndexStridingType";
extern const char Name_MaterialIndexStridingType[] = "MaterialIndexStridingType";
extern const char Name_SubpartType[] = "SubpartType";
extern const ClassEnum Enum_IndexStridingType[] = {
    {Name_IndexStridingType, Items_INDICES_INVALID, 5, 0, 0},
};
extern const ClassEnum Enum_MaterialIndexStridingType[] = {
    {Name_MaterialIndexStridingType, Items_MATERIAL_INDICES_INVALID, 4, 0, 0},
};
extern const ClassEnum Enum_SubpartType[] = {
    {Name_SubpartType, Items_SUBPART_TRIANGLES, 2, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpMeshMaterial
extern const char Name_filterInfo[16] = "filterInfo";
extern const ClassMember Members_hkpMeshMaterial[] = {
    {Name_filterInfo, 0, 0, TypeUint32, TypeVoid, 0, None, 0, 0},
};
extern const char Name_hkpMeshMaterial[] = "hkpMeshMaterial";
extern const char Name_name[] = "name";
extern const ClassMember Members_hkpNamedMeshMaterial[] = {
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 4, 0},
};
extern const char Name_hkpNamedMeshMaterial[24] = "hkpNamedMeshMaterial";
#endif

#ifdef RANGE_HkReflection_aMembers
extern const char Name_a[] = "a";
extern const char Name_b[] = "b";
extern const char Name_c[] = "c";
extern const char Name_weldingInfo[] = "weldingInfo";
extern const ClassMember Members_hkpSimpleMeshShapeTriangle[] = {
    {Name_a, 0, 0, TypeInt32, TypeVoid, 0, None, 0, 0},
    {Name_b, 0, 0, TypeInt32, TypeVoid, 0, None, 4, 0},
    {Name_c, 0, 0, TypeInt32, TypeVoid, 0, None, 8, 0},
    {Name_weldingInfo, 0, 0, TypeUint16, TypeVoid, 0, None, 12, 0},
};
#endif

#ifdef RANGE_HkReflection_COLLECTION_LIST
extern const char Name_COLLECTION_LIST[] = "COLLECTION_LIST";
extern const char Name_COLLECTION_EXTENDED_MESH[] = "COLLECTION_EXTENDED_MESH";
extern const char Name_COLLECTION_TRISAMPLED_HEIGHTFIELD[] = "COLLECTION_TRISAMPLED_HEIGHTFIELD";
extern const char Name_COLLECTION_USER[] = "COLLECTION_USER";
extern const char Name_COLLECTION_SIMPLE_MESH[] = "COLLECTION_SIMPLE_MESH";
extern const char Name_COLLECTION_MESH_SHAPE[] = "COLLECTION_MESH_SHAPE";
extern const char Name_COLLECTION_COMPRESSED_MESH[] = "COLLECTION_COMPRESSED_MESH";
extern const char Name_COLLECTION_MAX[20] = "COLLECTION_MAX";
extern const EnumItem Items_COLLECTION_LIST[] = {
    {0, Name_COLLECTION_LIST},
    {1, Name_COLLECTION_EXTENDED_MESH},
    {2, Name_COLLECTION_TRISAMPLED_HEIGHTFIELD},
    {3, Name_COLLECTION_USER},
    {4, Name_COLLECTION_SIMPLE_MESH},
    {5, Name_COLLECTION_MESH_SHAPE},
    {6, Name_COLLECTION_COMPRESSED_MESH},
    {7, Name_COLLECTION_MAX},
};
extern const char Name_CollectionType[16] = "CollectionType";
#endif

#ifdef RANGE_HkReflection_codeMembers
extern const Class Class_80715950;
extern const Class Class_80713910;
extern const char Name_code[] = "code";
extern const char Name_moppData[] = "moppData";
extern const char Name_moppDataSize[] = "moppDataSize";
extern const char Name_codeInfoCopy[20] = "codeInfoCopy";
extern const ClassMember Members_hkMoppBvTreeShapeBase[] = {
    {Name_code, &Class_80715950, 0, TypePointer, TypeStruct, 0, None, 20, 0},
    {Name_moppData, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 24, 0},
    {Name_moppDataSize, 0, 0, TypeUint32, TypeVoid, 0, SerializeIgnored, 28, 0},
    {Name_codeInfoCopy, 0, 0, TypeVector4, TypeVoid, 0, SerializeIgnored, 32, 0},
};
extern const char Name_child[] = "child";
extern const char Name_childSize[16] = "childSize";
extern const ClassMember Members_child[] = {
    {Name_child, &Class_80713910, 0, TypeStruct, TypeVoid, 0, None, 48, 0},
    {Name_childSize, 0, 0, TypeInt32, TypeVoid, 0, SerializeIgnored, 56, 0},
};
#endif

#ifdef RANGE_HkReflection_BVTREE_MOPP
extern const char Name_BVTREE_MOPP[] = "BVTREE_MOPP";
extern const char Name_BVTREE_TRISAMPLED_HEIGHTFIELD[] = "BVTREE_TRISAMPLED_HEIGHTFIELD";
extern const char Name_BVTREE_USER[] = "BVTREE_USER";
extern const char Name_BVTREE_MAX[16] = "BVTREE_MAX";
extern const EnumItem Items_BVTREE_MOPP[] = {
    {0, Name_BVTREE_MOPP},
    {1, Name_BVTREE_TRISAMPLED_HEIGHTFIELD},
    {2, Name_BVTREE_USER},
    {3, Name_BVTREE_MAX},
};
extern const char Name_BvTreeType[] = "BvTreeType";
extern const ClassEnum Enum_BvTreeType[] = {
    {Name_BvTreeType, Items_BVTREE_MOPP, 4, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpBoxShape
extern const char Name_halfExtents[16] = "halfExtents";
extern const ClassMember Members_hkpBoxShape[] = {
    {Name_halfExtents, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
};
extern const char Name_hkpBoxShape[16] = "hkpBoxShape";
#endif

#ifdef RANGE_HkReflection_hkpCapsuleShape
extern const char Name_HIT_CAP0[] = "HIT_CAP0";
extern const char Name_HIT_CAP1[] = "HIT_CAP1";
extern const char Name_HIT_BODY[16] = "HIT_BODY";
extern const EnumItem Items_HIT_CAP0[] = {
    {0, Name_HIT_CAP0},
    {1, Name_HIT_CAP1},
    {2, Name_HIT_BODY},
};
extern const char Name_RayHitType[] = "RayHitType";
extern const ClassEnum Enum_RayHitType[] = {
    {Name_RayHitType, Items_HIT_CAP0, 3, 0, 0},
};
extern const char Name_vertexA[] = "vertexA";
extern const char Name_vertexB[] = "vertexB";
extern const ClassMember Members_hkpCapsuleShape[] = {
    {Name_vertexA, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
    {Name_vertexB, 0, 0, TypeVector4, TypeVoid, 0, None, 48, 0},
};
extern const char Name_hkpCapsuleShape[] = "hkpCapsuleShape";
#endif

#ifdef RANGE_HkReflection_hkpConvexTransformShape
extern const char Name_transform[16] = "transform";
extern const ClassMember Members_hkpConvexTransformShape[] = {
    {Name_transform, 0, 0, TypeTransform, TypeVoid, 0, None, 32, 0},
};
extern const char Name_hkpConvexTransformShape[] = "hkpConvexTransformShape";
#endif

#ifdef RANGE_HkReflection_hkpConvexTranslateShape
extern const char Name_translation[16] = "translation";
extern const ClassMember Members_hkpConvexTranslateShape[] = {
    {Name_translation, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
};
extern const char Name_hkpConvexTranslateShape[] = "hkpConvexTranslateShape";
extern const char Name_vertexIndices[] = "vertexIndices";
extern const char Name_numVerticesPerFace[24] = "numVerticesPerFace";
extern const ClassMember Members_hkpConvexVerticesConnectivity[] = {
    {Name_vertexIndices, 0, 0, TypeArray, TypeUint16, 0, None, 8, 0},
    {Name_numVerticesPerFace, 0, 0, TypeArray, TypeUint8, 0, None, 20, 0},
};
extern const char Name_hkpConvexVerticesConnectivity[32] = "hkpConvexVerticesConnectivity";
#endif

#ifdef RANGE_HkReflection_xMembers
extern const Class Class_hkpConvexVerticesShapeFourVectors;
extern const Class Class_80712E10;
extern const Class Class_hkpConvexVerticesConnectivity;
extern const char Name_x[] = "x";
extern const char Name_y[] = "y";
extern const char Name_z[8] = "z";
extern const ClassMember Members_hkpConvexVerticesShapeFourVectors[] = {
    {Name_x, 0, 0, TypeVector4, TypeVoid, 0, None, 0, 0},
    {Name_y, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
    {Name_z, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
};
extern const char Name_aabbHalfExtents[] = "aabbHalfExtents";
extern const char Name_aabbCenter[16] = "aabbCenter";
extern const char Name_rotatedVertices[] = "rotatedVertices";
extern const char Name_numVertices[] = "numVertices";
extern const char Name_convexPiece[] = "convexPiece";
extern const char Name_planeEquations[] = "planeEquations";
extern const char Name_connectivity[] = "connectivity";
extern const ClassMember Members_aabbHalfExtents[] = {
    {Name_aabbHalfExtents, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
    {Name_aabbCenter, 0, 0, TypeVector4, TypeVoid, 0, None, 48, 0},
    {Name_rotatedVertices, &Class_hkpConvexVerticesShapeFourVectors, 0, TypeArray, TypeStruct, 0, None, 64, 0},
    {Name_numVertices, 0, 0, TypeInt32, TypeVoid, 0, None, 76, 0},
    {Name_convexPiece, &Class_80712E10, 0, TypePointer, TypeStruct, 0, None, 80, 0},
    {Name_planeEquations, 0, 0, TypeArray, TypeVector4, 0, None, 84, 0},
    {Name_connectivity, &Class_hkpConvexVerticesConnectivity, 0, TypePointer, TypeStruct, 0, None, 96, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpSphereShape
extern const char Name_pad16[] = "pad16";
extern const ClassMember Members_hkpSphereShape[] = {
    {Name_pad16, 0, 0, TypeUint32, TypeVoid, 3, SerializeIgnored, 20, 0},
};
extern const char Name_hkpSphereShape[16] = "hkpSphereShape";
#endif

#ifdef RANGE_HkReflection_hkpConvexPieceMeshShape
extern const Class Class_80715808;
extern const Class Class_hkpShapeCollection;
extern const char Name_convexPieceStream[] = "convexPieceStream";
extern const char Name_displayMesh[] = "displayMesh";
extern const char Name_radius[] = "radius";
extern const ClassMember Members_hkpConvexPieceMeshShape[] = {
    {Name_convexPieceStream, &Class_80715808, 0, TypePointer, TypeStruct, 0, None, 24, 0},
    {Name_displayMesh, &Class_hkpShapeCollection, 0, TypePointer, TypeStruct, 0, None, 28, 0},
    {Name_radius, 0, 0, TypeReal, TypeVoid, 0, None, 32, 0},
};
extern const char Name_hkpConvexPieceMeshShape[] = "hkpConvexPieceMeshShape";
#endif

#ifdef RANGE_HkReflection_INDICES_INVALID_80674100
extern const char Name_INDICES_INVALID[] = "INDICES_INVALID";
extern const char Name_INDICES_INT16[] = "INDICES_INT16";
extern const char Name_INDICES_INT32[] = "INDICES_INT32";
extern const char Name_INDICES_MAX_ID[] = "INDICES_MAX_ID";
extern const EnumItem Items_INDICES_INVALID[] = {
    {0, Name_INDICES_INVALID},
    {1, Name_INDICES_INT16},
    {2, Name_INDICES_INT32},
    {3, Name_INDICES_MAX_ID},
};
extern const char Name_MATERIAL_INDICES_INVALID[] = "MATERIAL_INDICES_INVALID";
extern const char Name_MATERIAL_INDICES_INT8[] = "MATERIAL_INDICES_INT8";
extern const char Name_MATERIAL_INDICES_INT16[28] = "MATERIAL_INDICES_INT16";
extern const char Name_MATERIAL_INDICES_MAX_ID[] = "MATERIAL_INDICES_MAX_ID";
extern const EnumItem Items_MATERIAL_INDICES_INVALID[] = {
    {0, Name_MATERIAL_INDICES_INVALID},
    {1, Name_MATERIAL_INDICES_INT8},
    {2, Name_MATERIAL_INDICES_INT16},
    {3, Name_MATERIAL_INDICES_MAX_ID},
};
extern const char Name_MeshShapeIndexStridingType[] = "MeshShapeIndexStridingType";
extern const char Name_MeshShapeMaterialIndexStridingType[] = "MeshShapeMaterialIndexStridingType";
extern const ClassEnum Enum_MeshShapeIndexStridingType[] = {
    {Name_MeshShapeIndexStridingType, Items_INDICES_INVALID, 4, 0, 0},
};
extern const ClassEnum Enum_MeshShapeMaterialIndexStridingType[] = {
    {Name_MeshShapeMaterialIndexStridingType, Items_MATERIAL_INDICES_INVALID, 4, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_verticesMembers
extern const Class Class_hkpStorageMeshShapeSubpartStorage;
extern const char Name_vertices[] = "vertices";
extern const char Name_indices16[] = "indices16";
extern const char Name_indices32[16] = "indices32";
extern const char Name_materialIndices[] = "materialIndices";
extern const char Name_materials[] = "materials";
extern const char Name_materialIndices16[] = "materialIndices16";
extern const ClassMember Members_hkpStorageMeshShapeSubpartStorage[] = {
    {Name_vertices, 0, 0, TypeArray, TypeReal, 0, None, 8, 0},
    {Name_indices16, 0, 0, TypeArray, TypeUint16, 0, None, 20, 0},
    {Name_indices32, 0, 0, TypeArray, TypeUint32, 0, None, 32, 0},
    {Name_materialIndices, 0, 0, TypeArray, TypeUint8, 0, None, 44, 0},
    {Name_materials, 0, 0, TypeArray, TypeUint32, 0, None, 56, 0},
    {Name_materialIndices16, 0, 0, TypeArray, TypeUint16, 0, None, 68, 0},
};
extern const char Name_storage[] = "storage";
extern const ClassMember Members_storage[] = {
    {Name_storage, &Class_hkpStorageMeshShapeSubpartStorage, 0, TypeArray, TypePointer, 0, None, 96, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpBvShape
extern const Class Class_hkpShape;
extern const Class Class_80713910;
extern const char Name_boundingVolumeShape[] = "boundingVolumeShape";
extern const char Name_childShape[] = "childShape";
extern const ClassMember Members_hkpBvShape[] = {
    {Name_boundingVolumeShape, &Class_hkpShape, 0, TypePointer, TypeStruct, 0, None, 16, 0},
    {Name_childShape, &Class_80713910, 0, TypeStruct, TypeVoid, 0, None, 20, 0},
};
extern const char Name_hkpBvShape[16] = "hkpBvShape";
#endif

#ifdef RANGE_HkReflection_hkpConvexListShape
extern const Class Class_hkpConvexShape;
extern const char Name_minDistanceToUseConvexHullForGetClosestPoints[] = "minDistanceToUseConvexHullForGetClosestPoints";
extern const char Name_aabbHalfExtents[] = "aabbHalfExtents";
extern const char Name_aabbCenter[] = "aabbCenter";
extern const char Name_useCachedAabb[] = "useCachedAabb";
extern const char Name_childShapes[] = "childShapes";
extern const ClassMember Members_hkpConvexListShape[] = {
    {Name_minDistanceToUseConvexHullForGetClosestPoints, 0, 0, TypeReal, TypeVoid, 0, None, 24, 0},
    {Name_aabbHalfExtents, 0, 0, TypeVector4, TypeVoid, 0, None, 32, 0},
    {Name_aabbCenter, 0, 0, TypeVector4, TypeVoid, 0, None, 48, 0},
    {Name_useCachedAabb, 0, 0, TypeBool, TypeVoid, 0, None, 64, 0},
    {Name_childShapes, &Class_hkpConvexShape, 0, TypeArray, TypePointer, 0, None, 68, 0},
};
extern const char Name_hkpConvexListShape[24] = "hkpConvexListShape";
#endif

#ifdef RANGE_HkReflection_hkpTransformShape
extern const Class Class_80713910;
extern const char Name_childShape[] = "childShape";
extern const char Name_childShapeSize[] = "childShapeSize";
extern const char Name_rotation[] = "rotation";
extern const char Name_transform[16] = "transform";
extern const ClassMember Members_hkpTransformShape[] = {
    {Name_childShape, &Class_80713910, 0, TypeStruct, TypeVoid, 0, None, 16, 0},
    {Name_childShapeSize, 0, 0, TypeInt32, TypeVoid, 0, SerializeIgnored, 24, 0},
    {Name_rotation, 0, 0, TypeQuaternion, TypeVoid, 0, None, 32, 0},
    {Name_transform, 0, 0, TypeTransform, TypeVoid, 0, None, 48, 0},
};
extern const char Name_hkpTransformShape[24] = "hkpTransformShape";
#endif

#ifdef RANGE_HkReflection_hkpShape
extern const Class Class_hkpShape;
extern const char Name_userData[] = "userData";
extern const char Name_type[12] = "type";
extern const ClassMember Members_hkpShape[] = {
    {Name_userData, 0, 0, TypeUlong, TypeVoid, 0, None, 8, 0},
    {Name_type, 0, 0, TypeEnum, TypeUint32, 0, SerializeIgnored, 12, 0},
};
extern const char Name_hkpShape[16] = "hkpShape";
extern const char Name_childShape[16] = "childShape";
extern const ClassMember Members_childShape[] = {
    {Name_childShape, &Class_hkpShape, 0, TypePointer, TypeStruct, 0, None, 4, 0},
};
#endif

#ifdef RANGE_HkReflection_hkdShapesCollected
extern const Class Class_hkpShape;
extern const char Name_shape[] = "shape";
extern const char Name_isHierarchicalCompound[] = "isHierarchicalCompound";
extern const char Name_hkdShapesCollected[24] = "hkdShapesCollected";
extern const char Name_childShapeNames[] = "childShapeNames";
extern const char Name_childTransforms[] = "childTransforms";
extern const char Name_transform[16] = "transform";
extern const ClassMember Members_hkpShapeInfo[] = {
    {Name_shape, &Class_hkpShape, 0, TypePointer, TypeStruct, 0, None, 8, 0},
    {Name_isHierarchicalCompound, 0, 0, TypeBool, TypeVoid, 0, None, 12, 0},
    {Name_hkdShapesCollected, 0, 0, TypeBool, TypeVoid, 0, None, 13, 0},
    {Name_childShapeNames, 0, 0, TypeArray, TypeStringPtr, 0, None, 16, 0},
    {Name_childTransforms, 0, 0, TypeArray, TypeTransform, 0, None, 28, 0},
    {Name_transform, 0, 0, TypeTransform, TypeVoid, 0, None, 48, 0},
};
extern const char Name_hkpShapeInfo[16] = "hkpShapeInfo";
#endif

#ifdef RANGE_HkReflection_hkpWeldingUtility
extern const char Name_WELDING_TYPE_ANTICLOCKWISE[] = "WELDING_TYPE_ANTICLOCKWISE";
extern const char Name_WELDING_TYPE_CLOCKWISE[] = "WELDING_TYPE_CLOCKWISE";
extern const char Name_WELDING_TYPE_TWO_SIDED[] = "WELDING_TYPE_TWO_SIDED";
extern const char Name_WELDING_TYPE_NONE[] = "WELDING_TYPE_NONE";
extern const EnumItem Items_WELDING_TYPE_ANTICLOCKWISE[] = {
    {0, Name_WELDING_TYPE_ANTICLOCKWISE},
    {4, Name_WELDING_TYPE_CLOCKWISE},
    {5, Name_WELDING_TYPE_TWO_SIDED},
    {6, Name_WELDING_TYPE_NONE},
};
extern const char Name_ACCEPT_0[] = "ACCEPT_0";
extern const char Name_SNAP_0[] = "SNAP_0";
extern const char Name_REJECT[] = "REJECT";
extern const char Name_SNAP_1[] = "SNAP_1";
extern const char Name_ACCEPT_1[] = "ACCEPT_1";
extern const EnumItem Items_ACCEPT_0[] = {
    {1, Name_ACCEPT_0},
    {0, Name_SNAP_0},
    {2, Name_REJECT},
    {4, Name_SNAP_1},
    {3, Name_ACCEPT_1},
};
extern const char Name_NUM_ANGLES[16] = "NUM_ANGLES";
extern const EnumItem Items_NUM_ANGLES[] = {
    {31, Name_NUM_ANGLES},
};
extern const char Name_WeldingType[] = "WeldingType";
extern const char Name_SectorType[] = "SectorType";
extern const char Name_NumAngles[] = "NumAngles";
extern const ClassEnum Enum_WeldingType[] = {
    {Name_WeldingType, Items_WELDING_TYPE_ANTICLOCKWISE, 4, 0, 0},
    {Name_SectorType, Items_ACCEPT_0, 5, 0, 0},
    {Name_NumAngles, Items_NUM_ANGLES, 1, 0, 0},
};
extern const char Name_hkpWeldingUtility[24] = "hkpWeldingUtility";
#endif

#ifdef RANGE_HkReflection_hkpAction
extern const char Name_world[] = "world";
extern const char Name_island[] = "island";
extern const char Name_userData[] = "userData";
extern const char Name_name[12] = "name";
extern const ClassMember Members_hkpAction[] = {
    {Name_world, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 8, 0},
    {Name_island, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 12, 0},
    {Name_userData, 0, 0, TypeUlong, TypeVoid, 0, None, 16, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 20, 0},
};
extern const char Name_hkpAction[16] = "hkpAction";
#endif

#ifdef RANGE_HkReflection_RESPONSE_INVALID
extern const char Name_RESPONSE_INVALID[24] = "RESPONSE_INVALID";
extern const char Name_RESPONSE_SIMPLE_CONTACT[] = "RESPONSE_SIMPLE_CONTACT";
extern const char Name_RESPONSE_REPORTING[] = "RESPONSE_REPORTING";
extern const char Name_RESPONSE_NONE[20] = "RESPONSE_NONE";
extern const char Name_RESPONSE_MAX_ID[] = "RESPONSE_MAX_ID";
extern const EnumItem Items_RESPONSE_INVALID[] = {
    {0, Name_RESPONSE_INVALID},
    {1, Name_RESPONSE_SIMPLE_CONTACT},
    {2, Name_RESPONSE_REPORTING},
    {3, Name_RESPONSE_NONE},
    {4, Name_RESPONSE_MAX_ID},
};
extern const char Name_ResponseType[16] = "ResponseType";
#endif

#ifdef RANGE_HkReflection_dataMembers
extern const Class Class_hkpPropertyValue;
extern const char Name_data[] = "data";
extern const ClassMember Members_hkpPropertyValue[] = {
    {Name_data, 0, 0, TypeUint64, TypeVoid, 0, None, 0, 0},
};
extern const char Name_key[] = "key";
extern const char Name_alignmentPadding[] = "alignmentPadding";
extern const char Name_value[] = "value";
extern const ClassMember Members_key[] = {
    {Name_key, 0, 0, TypeUint32, TypeVoid, 0, None, 0, 0},
    {Name_alignmentPadding, 0, 0, TypeUint32, TypeVoid, 0, None, 4, 0},
    {Name_value, &Class_hkpPropertyValue, 0, TypeStruct, TypeVoid, 0, None, 8, 0},
};
#endif

#ifdef RANGE_HkReflection_TYPE_INVALID
extern const char Name_TYPE_INVALID[] = "TYPE_INVALID";
extern const char Name_TYPE_BRIDGE[] = "TYPE_BRIDGE";
extern const char Name_TYPE_SET_LOCAL_TRANSFORMS[] = "TYPE_SET_LOCAL_TRANSFORMS";
extern const char Name_TYPE_SET_LOCAL_TRANSLATIONS[] = "TYPE_SET_LOCAL_TRANSLATIONS";
extern const char Name_TYPE_SET_LOCAL_ROTATIONS[] = "TYPE_SET_LOCAL_ROTATIONS";
extern const char Name_TYPE_BALL_SOCKET[] = "TYPE_BALL_SOCKET";
extern const char Name_TYPE_STIFF_SPRING[] = "TYPE_STIFF_SPRING";
extern const char Name_TYPE_LIN[] = "TYPE_LIN";
extern const char Name_TYPE_LIN_SOFT[] = "TYPE_LIN_SOFT";
extern const char Name_TYPE_LIN_LIMIT[] = "TYPE_LIN_LIMIT";
extern const char Name_TYPE_LIN_FRICTION[] = "TYPE_LIN_FRICTION";
extern const char Name_TYPE_LIN_MOTOR[] = "TYPE_LIN_MOTOR";
extern const char Name_TYPE_2D_ANG[] = "TYPE_2D_ANG";
extern const char Name_TYPE_ANG[] = "TYPE_ANG";
extern const char Name_TYPE_ANG_LIMIT[] = "TYPE_ANG_LIMIT";
extern const char Name_TYPE_TWIST_LIMIT[24] = "TYPE_TWIST_LIMIT";
extern const char Name_TYPE_CONE_LIMIT[] = "TYPE_CONE_LIMIT";
extern const char Name_TYPE_ANG_FRICTION[] = "TYPE_ANG_FRICTION";
extern const char Name_TYPE_ANG_MOTOR[] = "TYPE_ANG_MOTOR";
extern const char Name_TYPE_RAGDOLL_MOTOR[] = "TYPE_RAGDOLL_MOTOR";
extern const char Name_TYPE_PULLEY[] = "TYPE_PULLEY";
extern const char Name_TYPE_OVERWRITE_PIVOT[] = "TYPE_OVERWRITE_PIVOT";
extern const char Name_TYPE_CONTACT[] = "TYPE_CONTACT";
extern const char Name_TYPE_MODIFIER_SOFT_CONTACT[] = "TYPE_MODIFIER_SOFT_CONTACT";
extern const char Name_TYPE_MODIFIER_MASS_CHANGER[] = "TYPE_MODIFIER_MASS_CHANGER";
extern const char Name_TYPE_MODIFIER_VISCOUS_SURFACE[] = "TYPE_MODIFIER_VISCOUS_SURFACE";
extern const char Name_TYPE_MODIFIER_MOVING_SURFACE[36] = "TYPE_MODIFIER_MOVING_SURFACE";
extern const char Name_TYPE_MODIFIER_IGNORE_CONSTRAINT[] = "TYPE_MODIFIER_IGNORE_CONSTRAINT";
extern const char Name_TYPE_MODIFIER_CENTER_OF_MASS_CHANGER[] = "TYPE_MODIFIER_CENTER_OF_MASS_CHANGER";
extern const char Name_TYPE_MAX[16] = "TYPE_MAX";
extern const EnumItem Items_TYPE_INVALID[] = {
    {0, Name_TYPE_INVALID},
    {1, Name_TYPE_BRIDGE},
    {2, Name_TYPE_SET_LOCAL_TRANSFORMS},
    {3, Name_TYPE_SET_LOCAL_TRANSLATIONS},
    {4, Name_TYPE_SET_LOCAL_ROTATIONS},
    {5, Name_TYPE_BALL_SOCKET},
    {6, Name_TYPE_STIFF_SPRING},
    {7, Name_TYPE_LIN},
    {8, Name_TYPE_LIN_SOFT},
    {9, Name_TYPE_LIN_LIMIT},
    {10, Name_TYPE_LIN_FRICTION},
    {11, Name_TYPE_LIN_MOTOR},
    {12, Name_TYPE_2D_ANG},
    {13, Name_TYPE_ANG},
    {14, Name_TYPE_ANG_LIMIT},
    {15, Name_TYPE_TWIST_LIMIT},
    {16, Name_TYPE_CONE_LIMIT},
    {17, Name_TYPE_ANG_FRICTION},
    {18, Name_TYPE_ANG_MOTOR},
    {19, Name_TYPE_RAGDOLL_MOTOR},
    {20, Name_TYPE_PULLEY},
    {21, Name_TYPE_OVERWRITE_PIVOT},
    {22, Name_TYPE_CONTACT},
    {23, Name_TYPE_MODIFIER_SOFT_CONTACT},
    {24, Name_TYPE_MODIFIER_MASS_CHANGER},
    {25, Name_TYPE_MODIFIER_VISCOUS_SURFACE},
    {26, Name_TYPE_MODIFIER_MOVING_SURFACE},
    {27, Name_TYPE_MODIFIER_IGNORE_CONSTRAINT},
    {28, Name_TYPE_MODIFIER_CENTER_OF_MASS_CHANGER},
    {29, Name_TYPE_MAX},
};
extern const char Name_CALLBACK_REQUEST_NONE[] = "CALLBACK_REQUEST_NONE";
extern const char Name_CALLBACK_REQUEST_NEW_CONTACT_POINT[40] = "CALLBACK_REQUEST_NEW_CONTACT_POINT";
extern const char Name_CALLBACK_REQUEST_SETUP_PPU_ONLY[] = "CALLBACK_REQUEST_SETUP_PPU_ONLY";
extern const char Name_CALLBACK_REQUEST_SETUP_CALLBACK[] = "CALLBACK_REQUEST_SETUP_CALLBACK";
extern const char Name_CALLBACK_REQUEST_CONTACT_POINT_CALLBACK[] = "CALLBACK_REQUEST_CONTACT_POINT_CALLBACK";
extern const EnumItem Items_CALLBACK_REQUEST_NONE[] = {
    {0, Name_CALLBACK_REQUEST_NONE},
    {1, Name_CALLBACK_REQUEST_NEW_CONTACT_POINT},
    {2, Name_CALLBACK_REQUEST_SETUP_PPU_ONLY},
    {4, Name_CALLBACK_REQUEST_SETUP_CALLBACK},
    {8, Name_CALLBACK_REQUEST_CONTACT_POINT_CALLBACK},
};
extern const char Name_AtomType[16] = "AtomType";
extern const char Name_CallbackRequest[] = "CallbackRequest";
extern const ClassEnum Enum_AtomType[] = {
    {Name_AtomType, Items_TYPE_INVALID, 30, 0, 0},
};
extern const ClassEnum Enum_CallbackRequest[] = {
    {Name_CallbackRequest, Items_CALLBACK_REQUEST_NONE, 5, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_ZERO_WHEN_VECTORS_ALIGNED
extern const char Name_ZERO_WHEN_VECTORS_ALIGNED[];
extern const char Name_ZERO_WHEN_VECTORS_PERPENDICULAR[] = "ZERO_WHEN_VECTORS_PERPENDICULAR";
extern const EnumItem Items_ZERO_WHEN_VECTORS_ALIGNED[] = {
    {0, Name_ZERO_WHEN_VECTORS_ALIGNED},
    {1, Name_ZERO_WHEN_VECTORS_PERPENDICULAR},
};
extern const char Name_MeasurementMode[] = "MeasurementMode";
#endif

#ifdef RANGE_HkReflection_pivotsMembers
extern const Class Class_80714108;
extern const Class Class_80714048;
extern const Class Class_hkpBallAndSocketConstraintDataAtoms;
extern const char Name_pivots[] = "pivots";
extern const char Name_ballSocket[16] = "ballSocket";
extern const ClassMember Members_hkpBallAndSocketConstraintDataAtoms[] = {
    {Name_pivots, &Class_80714108, 0, TypeStruct, TypeVoid, 0, None, 0, 0},
    {Name_ballSocket, &Class_80714048, 0, TypeStruct, TypeVoid, 0, None, 48, 0},
};
extern const char Name_atoms[] = "atoms";
extern const ClassMember Members_atoms[] = {
    {Name_atoms, &Class_hkpBallAndSocketConstraintDataAtoms, 0, TypeStruct, TypeVoid, 0, Align16, 16, 0},
};
#endif

#ifdef RANGE_HkReflection_transformsMembers
extern const Class Class_807140C8;
extern const Class Class_807141C8;
extern const Class Class_hkpPointToPlaneConstraintDataAtoms;
extern const char Name_transforms[] = "transforms";
extern const char Name_lin[] = "lin";
extern const ClassMember Members_hkpPointToPlaneConstraintDataAtoms[] = {
    {Name_transforms, &Class_807140C8, 0, TypeStruct, TypeVoid, 0, None, 0, 0},
    {Name_lin, &Class_807141C8, 0, TypeStruct, TypeVoid, 0, None, 144, 0},
};
extern const char Name_atoms[] = "atoms";
extern const ClassMember Members_atoms[] = {
    {Name_atoms, &Class_hkpPointToPlaneConstraintDataAtoms, 0, TypeStruct, TypeVoid, 0, Align16, 16, 0},
};
#endif
}
