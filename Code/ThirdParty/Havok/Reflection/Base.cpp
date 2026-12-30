#include "Reflection.h"

using namespace Reflection;

extern "C" {
#ifdef RANGE_HkReflection_TYPE_VOID
extern const char Name_TYPE_VOID[] = "TYPE_VOID";
extern const char Name_TYPE_BOOL[] = "TYPE_BOOL";
extern const char Name_TYPE_CHAR[] = "TYPE_CHAR";
extern const char Name_TYPE_INT8[] = "TYPE_INT8";
extern const char Name_TYPE_UINT8[] = "TYPE_UINT8";
extern const char Name_TYPE_INT16[] = "TYPE_INT16";
extern const char Name_TYPE_UINT16[] = "TYPE_UINT16";
extern const char Name_TYPE_INT32[] = "TYPE_INT32";
extern const char Name_TYPE_UINT32[] = "TYPE_UINT32";
extern const char Name_TYPE_INT64[] = "TYPE_INT64";
extern const char Name_TYPE_UINT64[] = "TYPE_UINT64";
extern const char Name_TYPE_REAL[] = "TYPE_REAL";
extern const char Name_TYPE_VECTOR4[] = "TYPE_VECTOR4";
extern const char Name_TYPE_QUATERNION[] = "TYPE_QUATERNION";
extern const char Name_TYPE_MATRIX3[] = "TYPE_MATRIX3";
extern const char Name_TYPE_ROTATION[] = "TYPE_ROTATION";
extern const char Name_TYPE_QSTRANSFORM[] = "TYPE_QSTRANSFORM";
extern const char Name_TYPE_MATRIX4[] = "TYPE_MATRIX4";
extern const char Name_TYPE_TRANSFORM[] = "TYPE_TRANSFORM";
extern const char Name_TYPE_ZERO[] = "TYPE_ZERO";
extern const char Name_TYPE_POINTER[] = "TYPE_POINTER";
extern const char Name_TYPE_FUNCTIONPOINTER[] = "TYPE_FUNCTIONPOINTER";
extern const char Name_TYPE_ARRAY[] = "TYPE_ARRAY";
extern const char Name_TYPE_INPLACEARRAY[] = "TYPE_INPLACEARRAY";
extern const char Name_TYPE_ENUM[] = "TYPE_ENUM";
extern const char Name_TYPE_STRUCT[] = "TYPE_STRUCT";
extern const char Name_TYPE_SIMPLEARRAY[] = "TYPE_SIMPLEARRAY";
extern const char Name_TYPE_HOMOGENEOUSARRAY[] = "TYPE_HOMOGENEOUSARRAY";
extern const char Name_TYPE_VARIANT[] = "TYPE_VARIANT";
extern const char Name_TYPE_CSTRING[] = "TYPE_CSTRING";
extern const char Name_TYPE_ULONG[] = "TYPE_ULONG";
extern const char Name_TYPE_FLAGS[] = "TYPE_FLAGS";
extern const char Name_TYPE_HALF[] = "TYPE_HALF";
extern const char Name_TYPE_STRINGPTR[] = "TYPE_STRINGPTR";
extern const char Name_TYPE_MAX[16] = "TYPE_MAX";
extern const EnumItem Items_TYPE_VOID[] = {
    {0, Name_TYPE_VOID},
    {1, Name_TYPE_BOOL},
    {2, Name_TYPE_CHAR},
    {3, Name_TYPE_INT8},
    {4, Name_TYPE_UINT8},
    {5, Name_TYPE_INT16},
    {6, Name_TYPE_UINT16},
    {7, Name_TYPE_INT32},
    {8, Name_TYPE_UINT32},
    {9, Name_TYPE_INT64},
    {10, Name_TYPE_UINT64},
    {11, Name_TYPE_REAL},
    {12, Name_TYPE_VECTOR4},
    {13, Name_TYPE_QUATERNION},
    {14, Name_TYPE_MATRIX3},
    {15, Name_TYPE_ROTATION},
    {16, Name_TYPE_QSTRANSFORM},
    {17, Name_TYPE_MATRIX4},
    {18, Name_TYPE_TRANSFORM},
    {19, Name_TYPE_ZERO},
    {20, Name_TYPE_POINTER},
    {21, Name_TYPE_FUNCTIONPOINTER},
    {22, Name_TYPE_ARRAY},
    {23, Name_TYPE_INPLACEARRAY},
    {24, Name_TYPE_ENUM},
    {25, Name_TYPE_STRUCT},
    {26, Name_TYPE_SIMPLEARRAY},
    {27, Name_TYPE_HOMOGENEOUSARRAY},
    {28, Name_TYPE_VARIANT},
    {29, Name_TYPE_CSTRING},
    {30, Name_TYPE_ULONG},
    {31, Name_TYPE_FLAGS},
    {32, Name_TYPE_HALF},
    {33, Name_TYPE_STRINGPTR},
    {34, Name_TYPE_MAX},
};
extern const char Name_FLAGS_NONE[16] = "FLAGS_NONE";
extern const char Name_ALIGN_8[] = "ALIGN_8";
extern const char Name_ALIGN_16[] = "ALIGN_16";
extern const char Name_NOT_OWNED[] = "NOT_OWNED";
extern const char Name_SERIALIZE_IGNORED[24] = "SERIALIZE_IGNORED";
extern const EnumItem Items_FLAGS_NONE[] = {
    {0, Name_FLAGS_NONE},
    {128, Name_ALIGN_8},
    {256, Name_ALIGN_16},
    {512, Name_NOT_OWNED},
    {1024, Name_SERIALIZE_IGNORED},
};
extern const char Name_DEPRECATED_SIZE_8[] = "DEPRECATED_SIZE_8";
extern const char Name_DEPRECATED_ENUM_8[] = "DEPRECATED_ENUM_8";
extern const char Name_DEPRECATED_SIZE_16[] = "DEPRECATED_SIZE_16";
extern const char Name_DEPRECATED_ENUM_16[] = "DEPRECATED_ENUM_16";
extern const char Name_DEPRECATED_SIZE_32[] = "DEPRECATED_SIZE_32";
extern const char Name_DEPRECATED_ENUM_32[] = "DEPRECATED_ENUM_32";
extern const EnumItem Items_DEPRECATED_SIZE_8[] = {
    {8, Name_DEPRECATED_SIZE_8},
    {8, Name_DEPRECATED_ENUM_8},
    {16, Name_DEPRECATED_SIZE_16},
    {16, Name_DEPRECATED_ENUM_16},
    {32, Name_DEPRECATED_SIZE_32},
    {32, Name_DEPRECATED_ENUM_32},
};
extern const char Name_Type[] = "Type";
extern const char Name_FlagValues[] = "FlagValues";
extern const char Name_DeprecatedFlagValues[] = "DeprecatedFlagValues";
extern const ClassEnum Enum_Type[] = {
    {Name_Type, Items_TYPE_VOID, 35, 0, 0},
};
extern const ClassEnum Enum_FlagValues[] = {
    {Name_FlagValues, Items_FLAGS_NONE, 5, 0, 0},
};
extern const ClassEnum Enum_DeprecatedFlagValues[] = {
    {Name_DeprecatedFlagValues, Items_DEPRECATED_SIZE_8, 6, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_TYPE_VOID_8065B6F8
extern const char Name_TYPE_VOID[] = "TYPE_VOID";
extern const char Name_TYPE_BOOL[] = "TYPE_BOOL";
extern const char Name_TYPE_CHAR[] = "TYPE_CHAR";
extern const char Name_TYPE_INT8[] = "TYPE_INT8";
extern const char Name_TYPE_UINT8[] = "TYPE_UINT8";
extern const char Name_TYPE_INT16[] = "TYPE_INT16";
extern const char Name_TYPE_UINT16[] = "TYPE_UINT16";
extern const char Name_TYPE_INT32[] = "TYPE_INT32";
extern const char Name_TYPE_UINT32[] = "TYPE_UINT32";
extern const char Name_TYPE_INT64[] = "TYPE_INT64";
extern const char Name_TYPE_UINT64[] = "TYPE_UINT64";
extern const char Name_TYPE_REAL[] = "TYPE_REAL";
extern const char Name_TYPE_VECTOR4[] = "TYPE_VECTOR4";
extern const char Name_TYPE_QUATERNION[] = "TYPE_QUATERNION";
extern const char Name_TYPE_MATRIX3[] = "TYPE_MATRIX3";
extern const char Name_TYPE_ROTATION[] = "TYPE_ROTATION";
extern const char Name_TYPE_QSTRANSFORM[] = "TYPE_QSTRANSFORM";
extern const char Name_TYPE_MATRIX4[] = "TYPE_MATRIX4";
extern const char Name_TYPE_TRANSFORM[] = "TYPE_TRANSFORM";
extern const char Name_TYPE_ZERO[] = "TYPE_ZERO";
extern const char Name_TYPE_POINTER[] = "TYPE_POINTER";
extern const char Name_TYPE_FUNCTIONPOINTER[] = "TYPE_FUNCTIONPOINTER";
extern const char Name_TYPE_ARRAY[] = "TYPE_ARRAY";
extern const char Name_TYPE_INPLACEARRAY[] = "TYPE_INPLACEARRAY";
extern const char Name_TYPE_ENUM[] = "TYPE_ENUM";
extern const char Name_TYPE_STRUCT[] = "TYPE_STRUCT";
extern const char Name_TYPE_SIMPLEARRAY[] = "TYPE_SIMPLEARRAY";
extern const char Name_TYPE_HOMOGENEOUSARRAY[] = "TYPE_HOMOGENEOUSARRAY";
extern const char Name_TYPE_VARIANT[] = "TYPE_VARIANT";
extern const char Name_TYPE_CSTRING[] = "TYPE_CSTRING";
extern const char Name_TYPE_ULONG[] = "TYPE_ULONG";
extern const char Name_TYPE_FLAGS[] = "TYPE_FLAGS";
extern const char Name_TYPE_MAX[] = "TYPE_MAX";
extern const EnumItem Items_TYPE_VOID[] = {
    {0, Name_TYPE_VOID},
    {1, Name_TYPE_BOOL},
    {2, Name_TYPE_CHAR},
    {3, Name_TYPE_INT8},
    {4, Name_TYPE_UINT8},
    {5, Name_TYPE_INT16},
    {6, Name_TYPE_UINT16},
    {7, Name_TYPE_INT32},
    {8, Name_TYPE_UINT32},
    {9, Name_TYPE_INT64},
    {10, Name_TYPE_UINT64},
    {11, Name_TYPE_REAL},
    {12, Name_TYPE_VECTOR4},
    {13, Name_TYPE_QUATERNION},
    {14, Name_TYPE_MATRIX3},
    {15, Name_TYPE_ROTATION},
    {16, Name_TYPE_QSTRANSFORM},
    {17, Name_TYPE_MATRIX4},
    {18, Name_TYPE_TRANSFORM},
    {19, Name_TYPE_ZERO},
    {20, Name_TYPE_POINTER},
    {21, Name_TYPE_FUNCTIONPOINTER},
    {22, Name_TYPE_ARRAY},
    {23, Name_TYPE_INPLACEARRAY},
    {24, Name_TYPE_ENUM},
    {25, Name_TYPE_STRUCT},
    {26, Name_TYPE_SIMPLEARRAY},
    {27, Name_TYPE_HOMOGENEOUSARRAY},
    {28, Name_TYPE_VARIANT},
    {29, Name_TYPE_CSTRING},
    {30, Name_TYPE_ULONG},
    {31, Name_TYPE_FLAGS},
    {32, Name_TYPE_MAX},
};
extern const char Name_POINTER_OPTIONAL[] = "POINTER_OPTIONAL";
extern const char Name_POINTER_VOIDSTAR[] = "POINTER_VOIDSTAR";
extern const char Name_ENUM_8[] = "ENUM_8";
extern const char Name_ENUM_16[] = "ENUM_16";
extern const char Name_ENUM_32[] = "ENUM_32";
extern const char Name_ARRAY_RAWDATA[] = "ARRAY_RAWDATA";
extern const EnumItem Items_POINTER_OPTIONAL[] = {
    {1, Name_POINTER_OPTIONAL},
    {2, Name_POINTER_VOIDSTAR},
    {8, Name_ENUM_8},
    {16, Name_ENUM_16},
    {32, Name_ENUM_32},
    {64, Name_ARRAY_RAWDATA},
};
extern const char Name_INVALID[] = "INVALID";
extern const char Name_DEFAULT[] = "DEFAULT";
extern const char Name_ABS_MIN[] = "ABS_MIN";
extern const char Name_ABS_MAX[] = "ABS_MAX";
extern const char Name_SOFT_MIN[] = "SOFT_MIN";
extern const char Name_SOFT_MAX[] = "SOFT_MAX";
extern const char Name_RANGE_MAX[16] = "RANGE_MAX";
extern const EnumItem Items_INVALID[] = {
    {0, Name_INVALID},
    {1, Name_DEFAULT},
    {2, Name_ABS_MIN},
    {4, Name_ABS_MAX},
    {8, Name_SOFT_MIN},
    {16, Name_SOFT_MAX},
    {32, Name_RANGE_MAX},
};
extern const char Name_Type[] = "Type";
extern const char Name_Flags[] = "Flags";
extern const char Name_Range[8] = "Range";
#endif

#ifdef RANGE_HkReflection_TYPE_VOID_8065BEA8
extern const char Name_TYPE_VOID[] = "TYPE_VOID";
extern const char Name_TYPE_BOOL[] = "TYPE_BOOL";
extern const char Name_TYPE_CHAR[] = "TYPE_CHAR";
extern const char Name_TYPE_INT8[] = "TYPE_INT8";
extern const char Name_TYPE_UINT8[] = "TYPE_UINT8";
extern const char Name_TYPE_INT16[] = "TYPE_INT16";
extern const char Name_TYPE_UINT16[] = "TYPE_UINT16";
extern const char Name_TYPE_INT32[] = "TYPE_INT32";
extern const char Name_TYPE_UINT32[] = "TYPE_UINT32";
extern const char Name_TYPE_INT64[] = "TYPE_INT64";
extern const char Name_TYPE_UINT64[] = "TYPE_UINT64";
extern const char Name_TYPE_REAL[] = "TYPE_REAL";
extern const char Name_TYPE_VECTOR4[] = "TYPE_VECTOR4";
extern const char Name_TYPE_QUATERNION[] = "TYPE_QUATERNION";
extern const char Name_TYPE_MATRIX3[] = "TYPE_MATRIX3";
extern const char Name_TYPE_ROTATION[] = "TYPE_ROTATION";
extern const char Name_TYPE_QSTRANSFORM[] = "TYPE_QSTRANSFORM";
extern const char Name_TYPE_MATRIX4[] = "TYPE_MATRIX4";
extern const char Name_TYPE_TRANSFORM[] = "TYPE_TRANSFORM";
extern const char Name_TYPE_ZERO[] = "TYPE_ZERO";
extern const char Name_TYPE_POINTER[] = "TYPE_POINTER";
extern const char Name_TYPE_FUNCTIONPOINTER[] = "TYPE_FUNCTIONPOINTER";
extern const char Name_TYPE_ARRAY[] = "TYPE_ARRAY";
extern const char Name_TYPE_INPLACEARRAY[] = "TYPE_INPLACEARRAY";
extern const char Name_TYPE_ENUM[] = "TYPE_ENUM";
extern const char Name_TYPE_STRUCT[] = "TYPE_STRUCT";
extern const char Name_TYPE_SIMPLEARRAY[] = "TYPE_SIMPLEARRAY";
extern const char Name_TYPE_HOMOGENEOUSARRAY[] = "TYPE_HOMOGENEOUSARRAY";
extern const char Name_TYPE_VARIANT[] = "TYPE_VARIANT";
extern const char Name_TYPE_CSTRING[] = "TYPE_CSTRING";
extern const char Name_TYPE_ULONG[] = "TYPE_ULONG";
extern const char Name_TYPE_FLAGS[] = "TYPE_FLAGS";
extern const char Name_TYPE_MAX[] = "TYPE_MAX";
extern const EnumItem Items_TYPE_VOID[] = {
    {0, Name_TYPE_VOID},
    {1, Name_TYPE_BOOL},
    {2, Name_TYPE_CHAR},
    {3, Name_TYPE_INT8},
    {4, Name_TYPE_UINT8},
    {5, Name_TYPE_INT16},
    {6, Name_TYPE_UINT16},
    {7, Name_TYPE_INT32},
    {8, Name_TYPE_UINT32},
    {9, Name_TYPE_INT64},
    {10, Name_TYPE_UINT64},
    {11, Name_TYPE_REAL},
    {12, Name_TYPE_VECTOR4},
    {13, Name_TYPE_QUATERNION},
    {14, Name_TYPE_MATRIX3},
    {15, Name_TYPE_ROTATION},
    {16, Name_TYPE_QSTRANSFORM},
    {17, Name_TYPE_MATRIX4},
    {18, Name_TYPE_TRANSFORM},
    {19, Name_TYPE_ZERO},
    {20, Name_TYPE_POINTER},
    {21, Name_TYPE_FUNCTIONPOINTER},
    {22, Name_TYPE_ARRAY},
    {23, Name_TYPE_INPLACEARRAY},
    {24, Name_TYPE_ENUM},
    {25, Name_TYPE_STRUCT},
    {26, Name_TYPE_SIMPLEARRAY},
    {27, Name_TYPE_HOMOGENEOUSARRAY},
    {28, Name_TYPE_VARIANT},
    {29, Name_TYPE_CSTRING},
    {30, Name_TYPE_ULONG},
    {31, Name_TYPE_FLAGS},
    {32, Name_TYPE_MAX},
};
extern const char Name_POINTER_OPTIONAL[] = "POINTER_OPTIONAL";
extern const char Name_POINTER_VOIDSTAR[] = "POINTER_VOIDSTAR";
extern const char Name_ENUM_8[] = "ENUM_8";
extern const char Name_ENUM_16[] = "ENUM_16";
extern const char Name_ENUM_32[] = "ENUM_32";
extern const char Name_ARRAY_RAWDATA[] = "ARRAY_RAWDATA";
extern const EnumItem Items_POINTER_OPTIONAL[] = {
    {1, Name_POINTER_OPTIONAL},
    {2, Name_POINTER_VOIDSTAR},
    {8, Name_ENUM_8},
    {16, Name_ENUM_16},
    {32, Name_ENUM_32},
    {64, Name_ARRAY_RAWDATA},
};
extern const char Name_INVALID[] = "INVALID";
extern const char Name_DEFAULT[] = "DEFAULT";
extern const char Name_ABS_MIN[] = "ABS_MIN";
extern const char Name_ABS_MAX[] = "ABS_MAX";
extern const char Name_SOFT_MIN[] = "SOFT_MIN";
extern const char Name_SOFT_MAX[] = "SOFT_MAX";
extern const char Name_RANGE_MAX[16] = "RANGE_MAX";
extern const EnumItem Items_INVALID[] = {
    {0, Name_INVALID},
    {1, Name_DEFAULT},
    {2, Name_ABS_MIN},
    {4, Name_ABS_MAX},
    {8, Name_SOFT_MIN},
    {16, Name_SOFT_MAX},
    {32, Name_RANGE_MAX},
};
extern const char Name_Type[] = "Type";
extern const char Name_Flags[] = "Flags";
extern const char Name_Range[8] = "Range";
#endif

#ifdef RANGE_HkReflection_nameMembers
extern const Class Class_hkCustomAttributesAttribute;
extern const char Name_name[] = "name";
extern const char Name_value[] = "value";
extern const ClassMember Members_hkCustomAttributesAttribute[] = {
    {Name_name, 0, 0, TypeCString, TypeVoid, 0, None, 0, 0},
    {Name_value, 0, 0, TypeVariant, TypeVoid, 0, None, 4, 0},
};
extern const char Name_attributes[16] = "attributes";
extern const ClassMember Members_attributes[] = {
    {Name_attributes, &Class_hkCustomAttributesAttribute, 0, TypeSimpleArray, TypeStruct, 0, None, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkOstream
extern const Class Class_hkStreamWriter;
extern const char Name_writer[] = "writer";
extern const ClassMember Members_hkOstream[] = {
    {Name_writer, &Class_hkStreamWriter, 0, TypePointer, TypeStruct, 0, None, 8, 0},
};
extern const char Name_hkOstream[16] = "hkOstream";
#endif

#ifdef RANGE_HkReflection_hkStreamWriter
extern const char Name_STREAM_SET[] = "STREAM_SET";
extern const char Name_STREAM_CUR[] = "STREAM_CUR";
extern const char Name_STREAM_END[16] = "STREAM_END";
extern const EnumItem Items_STREAM_SET[] = {
    {0, Name_STREAM_SET},
    {1, Name_STREAM_CUR},
    {2, Name_STREAM_END},
};
extern const char Name_SeekWhence[] = "SeekWhence";
extern const ClassEnum Enum_SeekWhence[] = {
    {Name_SeekWhence, Items_STREAM_SET, 3, 0, 0},
};
extern const char Name_hkStreamWriter[16] = "hkStreamWriter";
#endif

#ifdef RANGE_HkReflection_hkColor
extern const char Name_hkColor[] = "hkColor";
extern const char Name_min[] = "min";
extern const char Name_max[] = "max";
extern const ClassMember Members_hkAabb[] = {
    {Name_min, 0, 0, TypeVector4, TypeVoid, 0, None, 0, 0},
    {Name_max, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
};
extern const char Name_expansionMin[] = "expansionMin";
extern const char Name_expansionShift[] = "expansionShift";
extern const char Name_expansionMax[] = "expansionMax";
extern const char Name_shapeKeyByte[] = "shapeKeyByte";
extern const ClassMember Members_min[] = {
    {Name_min, 0, 0, TypeUint32, TypeVoid, 3, Align16, 0, 0},
    {Name_expansionMin, 0, 0, TypeUint8, TypeVoid, 3, None, 12, 0},
    {Name_expansionShift, 0, 0, TypeUint8, TypeVoid, 0, None, 15, 0},
    {Name_max, 0, 0, TypeUint32, TypeVoid, 3, None, 16, 0},
    {Name_expansionMax, 0, 0, TypeUint8, TypeVoid, 3, None, 28, 0},
    {Name_shapeKeyByte, 0, 0, TypeUint8, TypeVoid, 0, None, 31, 0},
};
#endif

#ifdef RANGE_HkReflection_nameMembers_8065D4F0
extern const Class Class_hkLocalFrame;
extern const Class Class_8070EBF0;
extern const char Name_name[] = "name";
extern const ClassMember Members_name[] = {
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 8, 0},
};
extern const char Name_transform[] = "transform";
extern const char Name_children[] = "children";
extern const char Name_parentFrame[] = "parentFrame";
extern const char Name_group[12] = "group";
extern const ClassMember Members_transform[] = {
    {Name_transform, 0, 0, TypeTransform, TypeVoid, 0, None, 16, 0},
    {Name_children, &Class_hkLocalFrame, 0, TypeArray, TypePointer, 0, None, 80, 0},
    {Name_parentFrame, &Class_hkLocalFrame, 0, TypePointer, TypeStruct, 0, NotOwned, 92, 0},
    {Name_group, &Class_8070EBF0, 0, TypePointer, TypeStruct, 0, None, 96, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 100, 0},
};
#endif

#ifdef RANGE_HkReflection_hkSphere
extern const Class Class_hkGeometryTriangle;
extern const char Name_pos[8] = "pos";
extern const ClassMember Members_hkSphere[] = {
    {Name_pos, 0, 0, TypeVector4, TypeVoid, 0, None, 0, 0},
};
extern const char Name_hkSphere[16] = "hkSphere";
extern const char Name_a[] = "a";
extern const char Name_b[] = "b";
extern const char Name_c[] = "c";
extern const char Name_material[] = "material";
extern const ClassMember Members_hkGeometryTriangle[] = {
    {Name_a, 0, 0, TypeInt32, TypeVoid, 0, None, 0, 0},
    {Name_b, 0, 0, TypeInt32, TypeVoid, 0, None, 4, 0},
    {Name_c, 0, 0, TypeInt32, TypeVoid, 0, None, 8, 0},
    {Name_material, 0, 0, TypeInt32, TypeVoid, 0, None, 12, 0},
};
extern const char Name_vertices[] = "vertices";
extern const char Name_triangles[] = "triangles";
extern const ClassMember Members_vertices[] = {
    {Name_vertices, 0, 0, TypeArray, TypeVector4, 0, None, 0, 0},
    {Name_triangles, &Class_hkGeometryTriangle, 0, TypeArray, TypeStruct, 0, None, 12, 0},
};
#endif

#ifdef RANGE_HkReflection_hkContactPoint
extern const char Name_position[] = "position";
extern const char Name_separatingNormal[] = "separatingNormal";
extern const ClassMember Members_hkContactPoint[] = {
    {Name_position, 0, 0, TypeVector4, TypeVoid, 0, None, 0, 0},
    {Name_separatingNormal, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
};
extern const char Name_hkContactPoint[] = "hkContactPoint";
extern const char Name_CONTACT_IS_NEW[] = "CONTACT_IS_NEW";
extern const char Name_CONTACT_USES_SOLVER_PATH2[] = "CONTACT_USES_SOLVER_PATH2";
extern const char Name_CONTACT_BREAKOFF_OBJECT_ID[] = "CONTACT_BREAKOFF_OBJECT_ID";
extern const char Name_CONTACT_IS_DISABLED[24] = "CONTACT_IS_DISABLED";
extern const EnumItem Items_CONTACT_IS_NEW[] = {
    {1, Name_CONTACT_IS_NEW},
    {2, Name_CONTACT_USES_SOLVER_PATH2},
    {4, Name_CONTACT_BREAKOFF_OBJECT_ID},
    {8, Name_CONTACT_IS_DISABLED},
};
extern const char Name_FlagEnum[] = "FlagEnum";
extern const ClassEnum Enum_FlagEnum[] = {
    {Name_FlagEnum, Items_CONTACT_IS_NEW, 4, 0, 0},
};
extern const char Name_userData[] = "userData";
extern const char Name_friction[] = "friction";
extern const char Name_restitution[] = "restitution";
extern const char Name_maxImpulse[] = "maxImpulse";
extern const char Name_flags[] = "flags";
extern const ClassMember Members_hkContactPointMaterial[] = {
    {Name_userData, 0, 0, TypeUlong, TypeVoid, 0, None, 0, 0},
    {Name_friction, 0, 0, TypeUint8, TypeVoid, 0, None, 4, 0},
    {Name_restitution, 0, 0, TypeUint8, TypeVoid, 0, None, 5, 0},
    {Name_maxImpulse, 0, 0, TypeUint8, TypeVoid, 0, None, 6, 0},
    {Name_flags, 0, 0, TypeUint8, TypeVoid, 0, None, 7, 0},
};
extern const char Name_hkContactPointMaterial[24] = "hkContactPointMaterial";
#endif

#ifdef RANGE_HkReflection_hkMotionState
extern const Class Class_hkSweptTransform;
extern const char Name_transform[] = "transform";
extern const char Name_sweptTransform[] = "sweptTransform";
extern const char Name_deltaAngle[] = "deltaAngle";
extern const char Name_objectRadius[] = "objectRadius";
extern const char Name_linearDamping[] = "linearDamping";
extern const char Name_angularDamping[] = "angularDamping";
extern const char Name_maxLinearVelocity[] = "maxLinearVelocity";
extern const char Name_maxAngularVelocity[] = "maxAngularVelocity";
extern const char Name_deactivationClass[24] = "deactivationClass";
extern const ClassMember Members_hkMotionState[] = {
    {Name_transform, 0, 0, TypeTransform, TypeVoid, 0, None, 0, 0},
    {Name_sweptTransform, &Class_hkSweptTransform, 0, TypeStruct, TypeVoid, 0, None, 64, 0},
    {Name_deltaAngle, 0, 0, TypeVector4, TypeVoid, 0, None, 144, 0},
    {Name_objectRadius, 0, 0, TypeReal, TypeVoid, 0, None, 160, 0},
    {Name_linearDamping, 0, 0, TypeReal, TypeVoid, 0, None, 164, 0},
    {Name_angularDamping, 0, 0, TypeReal, TypeVoid, 0, None, 168, 0},
    {Name_maxLinearVelocity, 0, 0, TypeUint8, TypeVoid, 0, None, 172, 0},
    {Name_maxAngularVelocity, 0, 0, TypeUint8, TypeVoid, 0, None, 173, 0},
    {Name_deactivationClass, 0, 0, TypeUint8, TypeVoid, 0, None, 174, 0},
};
extern const char Name_hkMotionState[16] = "hkMotionState";
#endif

#ifdef RANGE_HkReflection_hkMemoryMeshShape
extern const Class Class_8070EF00;
extern const char Name_sections[] = "sections";
extern const char Name_indices16[] = "indices16";
extern const char Name_indices32[] = "indices32";
extern const char Name_name[12] = "name";
extern const ClassMember Members_hkMemoryMeshShape[] = {
    {Name_sections, &Class_8070EF00, 0, TypeArray, TypeStruct, 0, None, 8, 0},
    {Name_indices16, 0, 0, TypeArray, TypeUint16, 0, None, 20, 0},
    {Name_indices32, 0, 0, TypeArray, TypeUint32, 0, None, 32, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 44, 0},
};
extern const char Name_hkMemoryMeshShape[24] = "hkMemoryMeshShape";
extern const char Name_INDEX_TYPE_NONE[] = "INDEX_TYPE_NONE";
extern const char Name_INDEX_TYPE_UINT16[] = "INDEX_TYPE_UINT16";
extern const char Name_INDEX_TYPE_UINT32[] = "INDEX_TYPE_UINT32";
extern const EnumItem Items_INDEX_TYPE_NONE[] = {
    {0, Name_INDEX_TYPE_NONE},
    {1, Name_INDEX_TYPE_UINT16},
    {2, Name_INDEX_TYPE_UINT32},
};
extern const char Name_PRIMITIVE_TYPE_UNKNOWN[] = "PRIMITIVE_TYPE_UNKNOWN";
extern const char Name_PRIMITIVE_TYPE_POINT_LIST[] = "PRIMITIVE_TYPE_POINT_LIST";
extern const char Name_PRIMITIVE_TYPE_LINE_LIST[] = "PRIMITIVE_TYPE_LINE_LIST";
extern const char Name_PRIMITIVE_TYPE_TRIANGLE_LIST[] = "PRIMITIVE_TYPE_TRIANGLE_LIST";
extern const char Name_PRIMITIVE_TYPE_TRIANGLE_STRIP[] = "PRIMITIVE_TYPE_TRIANGLE_STRIP";
extern const EnumItem Items_PRIMITIVE_TYPE_UNKNOWN[] = {
    {0, Name_PRIMITIVE_TYPE_UNKNOWN},
    {1, Name_PRIMITIVE_TYPE_POINT_LIST},
    {2, Name_PRIMITIVE_TYPE_LINE_LIST},
    {3, Name_PRIMITIVE_TYPE_TRIANGLE_LIST},
    {4, Name_PRIMITIVE_TYPE_TRIANGLE_STRIP},
};
extern const char Name_MeshSectionIndexType[] = "MeshSectionIndexType";
extern const char Name_PrimitiveType[] = "PrimitiveType";
extern const ClassEnum Enum_MeshSectionIndexType[] = {
    {Name_MeshSectionIndexType, Items_INDEX_TYPE_NONE, 3, 0, 0},
};
extern const ClassEnum Enum_PrimitiveType[] = {
    {Name_PrimitiveType, Items_PRIMITIVE_TYPE_UNKNOWN, 5, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_ACCESS_INDICES
extern const char Name_ACCESS_INDICES[];
extern const char Name_ACCESS_VERTEX_BUFFER[];
extern const EnumItem Items_ACCESS_INDICES[] = {
    {1, Name_ACCESS_INDICES},
    {2, Name_ACCESS_VERTEX_BUFFER},
};
extern const char Name_AccessFlags[] = "AccessFlags";
extern const ClassEnum Enum_AccessFlags[] = {
    {Name_AccessFlags, Items_ACCESS_INDICES, 2, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkMeshVertexBuffer
extern const char Name_ACCESS_READ[] = "ACCESS_READ";
extern const char Name_ACCESS_WRITE[] = "ACCESS_WRITE";
extern const char Name_ACCESS_READ_WRITE[] = "ACCESS_READ_WRITE";
extern const char Name_ACCESS_WRITE_DISCARD[] = "ACCESS_WRITE_DISCARD";
extern const char Name_ACCESS_ELEMENT_ARRAY[] = "ACCESS_ELEMENT_ARRAY";
extern const EnumItem Items_ACCESS_READ[] = {
    {1, Name_ACCESS_READ},
    {2, Name_ACCESS_WRITE},
    {3, Name_ACCESS_READ_WRITE},
    {4, Name_ACCESS_WRITE_DISCARD},
    {8, Name_ACCESS_ELEMENT_ARRAY},
};
extern const char Name_RESULT_FAILURE[] = "RESULT_FAILURE";
extern const char Name_RESULT_SUCCESS[] = "RESULT_SUCCESS";
extern const char Name_RESULT_IN_USE[] = "RESULT_IN_USE";
extern const EnumItem Items_RESULT_FAILURE[] = {
    {0, Name_RESULT_FAILURE},
    {1, Name_RESULT_SUCCESS},
    {2, Name_RESULT_IN_USE},
};
extern const char Name_Flags[] = "Flags";
extern const char Name_LockResult[16] = "LockResult";
extern const ClassEnum Enum_Flags[] = {
    {Name_Flags, Items_ACCESS_READ, 5, 0, 0},
    {Name_LockResult, Items_RESULT_FAILURE, 3, 0, 0},
};
extern const char Name_hkMeshVertexBuffer[24] = "hkMeshVertexBuffer";
#endif
}
