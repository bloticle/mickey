#include "Reflection.h"

using namespace Reflection;

extern "C" {
#ifdef RANGE_HkReflection_pivotsMembers_80677250
extern const Class Class_80714108;
extern const Class Class_80714088;
extern const Class Class_hkpStiffSpringConstraintDataAtoms;
extern const char Name_pivots[] = "pivots";
extern const char Name_spring[] = "spring";
extern const ClassMember Members_hkpStiffSpringConstraintDataAtoms[] = {
    {Name_pivots, &Class_80714108, 0, TypeStruct, TypeVoid, 0, None, 0, 0},
    {Name_spring, &Class_80714088, 0, TypeStruct, TypeVoid, 0, None, 48, 0},
};
extern const char Name_atoms[] = "atoms";
extern const ClassMember Members_atoms[] = {
    {Name_atoms, &Class_hkpStiffSpringConstraintDataAtoms, 0, TypeStruct, TypeVoid, 0, Align16, 16, 0},
};
#endif

#ifdef RANGE_HkReflection_rotationsMembers
extern const Class Class_80714148;
extern const Class Class_807142C8;
extern const Class Class_hkpRotationalConstraintDataAtoms;
extern const char Name_rotations[] = "rotations";
extern const char Name_ang[] = "ang";
extern const ClassMember Members_hkpRotationalConstraintDataAtoms[] = {
    {Name_rotations, &Class_80714148, 0, TypeStruct, TypeVoid, 0, None, 0, 0},
    {Name_ang, &Class_807142C8, 0, TypeStruct, TypeVoid, 0, None, 112, 0},
};
extern const char Name_atoms[] = "atoms";
extern const ClassMember Members_atoms[] = {
    {Name_atoms, &Class_hkpRotationalConstraintDataAtoms, 0, TypeStruct, TypeVoid, 0, Align16, 16, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpBreakableConstraintData
extern const Class Class_80713FC8;
extern const Class Class_hkpConstraintData;
extern const char Name_atoms[] = "atoms";
extern const char Name_constraintData[] = "constraintData";
extern const char Name_childRuntimeSize[] = "childRuntimeSize";
extern const char Name_childNumSolverResults[] = "childNumSolverResults";
extern const char Name_solverResultLimit[] = "solverResultLimit";
extern const char Name_removeWhenBroken[] = "removeWhenBroken";
extern const char Name_revertBackVelocityOnBreak[] = "revertBackVelocityOnBreak";
extern const ClassMember Members_hkpBreakableConstraintData[] = {
    {Name_atoms, &Class_80713FC8, 0, TypeStruct, TypeVoid, 0, None, 12, 0},
    {Name_constraintData, &Class_hkpConstraintData, 0, TypePointer, TypeStruct, 0, None, 24, 0},
    {Name_childRuntimeSize, 0, 0, TypeUint16, TypeVoid, 0, None, 28, 0},
    {Name_childNumSolverResults, 0, 0, TypeUint16, TypeVoid, 0, None, 30, 0},
    {Name_solverResultLimit, 0, 0, TypeReal, TypeVoid, 0, None, 32, 0},
    {Name_removeWhenBroken, 0, 0, TypeBool, TypeVoid, 0, None, 36, 0},
    {Name_revertBackVelocityOnBreak, 0, 0, TypeBool, TypeVoid, 0, None, 37, 0},
};
extern const char Name_hkpBreakableConstraintData[32] = "hkpBreakableConstraintData";
#endif

#ifdef RANGE_HkReflection_pivotInAMembers
extern const Class Class_80713FC8;
extern const Class Class_hkpBallSocketChainDataConstraintInfo;
extern const char Name_pivotInA[] = "pivotInA";
extern const char Name_pivotInB[] = "pivotInB";
extern const ClassMember Members_hkpBallSocketChainDataConstraintInfo[] = {
    {Name_pivotInA, 0, 0, TypeVector4, TypeVoid, 0, None, 0, 0},
    {Name_pivotInB, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
};
extern const char Name_atoms[] = "atoms";
extern const char Name_infos[] = "infos";
extern const char Name_tau[8] = "tau";
extern const char Name_damping[] = "damping";
extern const char Name_cfm[] = "cfm";
extern const char Name_maxErrorDistance[] = "maxErrorDistance";
extern const ClassMember Members_atoms[] = {
    {Name_atoms, &Class_80713FC8, 0, TypeStruct, TypeVoid, 0, None, 12, 0},
    {Name_infos, &Class_hkpBallSocketChainDataConstraintInfo, 0, TypeArray, TypeStruct, 0, None, 24, 0},
    {Name_tau, 0, 0, TypeReal, TypeVoid, 0, None, 36, 0},
    {Name_damping, 0, 0, TypeReal, TypeVoid, 0, None, 40, 0},
    {Name_cfm, 0, 0, TypeReal, TypeVoid, 0, None, 44, 0},
    {Name_maxErrorDistance, 0, 0, TypeReal, TypeVoid, 0, None, 48, 0},
};
#endif

#ifdef RANGE_HkReflection_pivotInAMembers_80677AC8
extern const Class Class_80713FC8;
extern const Class Class_hkpStiffSpringChainDataConstraintInfo;
extern const char Name_pivotInA[] = "pivotInA";
extern const char Name_pivotInB[] = "pivotInB";
extern const char Name_springLength[] = "springLength";
extern const ClassMember Members_hkpStiffSpringChainDataConstraintInfo[] = {
    {Name_pivotInA, 0, 0, TypeVector4, TypeVoid, 0, None, 0, 0},
    {Name_pivotInB, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
    {Name_springLength, 0, 0, TypeReal, TypeVoid, 0, None, 32, 0},
};
extern const char Name_atoms[] = "atoms";
extern const char Name_infos[] = "infos";
extern const char Name_tau[8] = "tau";
extern const char Name_damping[] = "damping";
extern const char Name_cfm[8] = "cfm";
extern const ClassMember Members_atoms[] = {
    {Name_atoms, &Class_80713FC8, 0, TypeStruct, TypeVoid, 0, None, 12, 0},
    {Name_infos, &Class_hkpStiffSpringChainDataConstraintInfo, 0, TypeArray, TypeStruct, 0, None, 24, 0},
    {Name_tau, 0, 0, TypeReal, TypeVoid, 0, None, 36, 0},
    {Name_damping, 0, 0, TypeReal, TypeVoid, 0, None, 40, 0},
    {Name_cfm, 0, 0, TypeReal, TypeVoid, 0, None, 44, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpConstraintChainData
extern const Class Class_hkpConstraintChainInstance;
extern const Class Class_80715230;
extern const Class Class_hkpConstraintChainInstanceAction;
extern const char Name_hkpConstraintChainData[] = "hkpConstraintChainData";
extern const char Name_constraintInstance[24] = "constraintInstance";
extern const ClassMember Members_hkpConstraintChainInstanceAction[] = {
    {Name_constraintInstance, &Class_hkpConstraintChainInstance, 0, TypePointer, TypeStruct, 0, None, 24, 0},
};
extern const char Name_hkpConstraintChainInstanceAction[40] = "hkpConstraintChainInstanceAction";
extern const char Name_chainedEntities[] = "chainedEntities";
extern const char Name_action[] = "action";
extern const ClassMember Members_hkpConstraintChainInstance[] = {
    {Name_chainedEntities, &Class_80715230, 0, TypeArray, TypePointer, 0, None, 56, 0},
    {Name_action, &Class_hkpConstraintChainInstanceAction, 0, TypePointer, TypeStruct, 0, None, 68, 0},
};
extern const char Name_hkpConstraintChainInstance[32] = "hkpConstraintChainInstance";
#endif

#ifdef RANGE_HkReflection_hkpSimpleContactConstraintDataInfo
extern const char Name_flags[] = "flags";
extern const char Name_index[] = "index";
extern const char Name_data[] = "data";
extern const ClassMember Members_hkpSimpleContactConstraintDataInfo[] = {
    {Name_flags, 0, 0, TypeUint16, TypeVoid, 0, Align16, 0, 0},
    {Name_index, 0, 0, TypeUint16, TypeVoid, 0, None, 2, 0},
    {Name_data, 0, 0, TypeUint32, TypeVoid, 7, None, 4, 0},
};
extern const char Name_hkpSimpleContactConstraintDataInfo[40] = "hkpSimpleContactConstraintDataInfo";
#endif

#ifdef RANGE_HkReflection_hkpMalleableConstraintData
extern const Class Class_hkpConstraintData;
extern const Class Class_80713FC8;
extern const char Name_constraintData[] = "constraintData";
extern const char Name_atoms[] = "atoms";
extern const char Name_strength[16] = "strength";
extern const ClassMember Members_hkpMalleableConstraintData[] = {
    {Name_constraintData, &Class_hkpConstraintData, 0, TypePointer, TypeStruct, 0, None, 12, 0},
    {Name_atoms, &Class_80713FC8, 0, TypeStruct, TypeVoid, 0, None, 16, 0},
    {Name_strength, 0, 0, TypeReal, TypeVoid, 0, None, 28, 0},
};
extern const char Name_hkpMalleableConstraintData[32] = "hkpMalleableConstraintData";
extern const char Name_CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER[] = "CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER";
extern const char Name_CALLBACK_MOTOR_TYPE_USER_0[] = "CALLBACK_MOTOR_TYPE_USER_0";
extern const char Name_CALLBACK_MOTOR_TYPE_USER_1[] = "CALLBACK_MOTOR_TYPE_USER_1";
extern const char Name_CALLBACK_MOTOR_TYPE_USER_2[] = "CALLBACK_MOTOR_TYPE_USER_2";
extern const char Name_CALLBACK_MOTOR_TYPE_USER_3[] = "CALLBACK_MOTOR_TYPE_USER_3";
extern const EnumItem Items_CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER[] = {
    {0, Name_CALLBACK_MOTOR_TYPE_HAVOK_DEMO_SPRING_DAMPER},
    {1, Name_CALLBACK_MOTOR_TYPE_USER_0},
    {2, Name_CALLBACK_MOTOR_TYPE_USER_1},
    {3, Name_CALLBACK_MOTOR_TYPE_USER_2},
    {4, Name_CALLBACK_MOTOR_TYPE_USER_3},
};
extern const char Name_CallbackType[16] = "CallbackType";
#endif

#ifdef RANGE_HkReflection_hkpCallbackConstraintMotor
extern const char Name_hkpCallbackConstraintMotor[32] = "hkpCallbackConstraintMotor";
extern const char Name_tau[8] = "tau";
extern const char Name_damping[] = "damping";
extern const char Name_proportionalRecoveryVelocity[] = "proportionalRecoveryVelocity";
extern const char Name_constantRecoveryVelocity[32] = "constantRecoveryVelocity";
extern const ClassMember Members_hkpPositionConstraintMotor[] = {
    {Name_tau, 0, 0, TypeReal, TypeVoid, 0, None, 20, 0},
    {Name_damping, 0, 0, TypeReal, TypeVoid, 0, None, 24, 0},
    {Name_proportionalRecoveryVelocity, 0, 0, TypeReal, TypeVoid, 0, None, 28, 0},
    {Name_constantRecoveryVelocity, 0, 0, TypeReal, TypeVoid, 0, None, 32, 0},
};
extern const char Name_hkpPositionConstraintMotor[32] = "hkpPositionConstraintMotor";
extern const char Name_springConstant[] = "springConstant";
extern const char Name_springDamping[] = "springDamping";
extern const ClassMember Members_hkpSpringDamperConstraintMotor[] = {
    {Name_springConstant, 0, 0, TypeReal, TypeVoid, 0, None, 20, 0},
    {Name_springDamping, 0, 0, TypeReal, TypeVoid, 0, None, 24, 0},
};
extern const char Name_hkpSpringDamperConstraintMotor[] = "hkpSpringDamperConstraintMotor";
extern const char Name_tau_806780D8[] = "tau";
extern const char Name_velocityTarget[] = "velocityTarget";
extern const char Name_useVelocityTargetFromConstraintTargets[44] = "useVelocityTargetFromConstraintTargets";
extern const ClassMember Members_hkpVelocityConstraintMotor[] = {
    {Name_tau_806780D8, 0, 0, TypeReal, TypeVoid, 0, None, 20, 0},
    {Name_velocityTarget, 0, 0, TypeReal, TypeVoid, 0, None, 24, 0},
    {Name_useVelocityTargetFromConstraintTargets, 0, 0, TypeBool, TypeVoid, 0, None, 28, 0},
};
extern const char Name_hkpVelocityConstraintMotor[32] = "hkpVelocityConstraintMotor";
extern const char Name_TYPE_INVALID[] = "TYPE_INVALID";
extern const char Name_TYPE_POSITION[] = "TYPE_POSITION";
extern const char Name_TYPE_VELOCITY[] = "TYPE_VELOCITY";
extern const char Name_TYPE_SPRING_DAMPER[] = "TYPE_SPRING_DAMPER";
extern const char Name_TYPE_CALLBACK[] = "TYPE_CALLBACK";
extern const char Name_TYPE_MAX[] = "TYPE_MAX";
extern const EnumItem Items_TYPE_INVALID[] = {
    {0, Name_TYPE_INVALID},
    {1, Name_TYPE_POSITION},
    {2, Name_TYPE_VELOCITY},
    {3, Name_TYPE_SPRING_DAMPER},
    {4, Name_TYPE_CALLBACK},
    {5, Name_TYPE_MAX},
};
extern const char Name_MotorType[] = "MotorType";
extern const ClassEnum Enum_MotorType[] = {
    {Name_MotorType, Items_TYPE_INVALID, 6, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpConstraintMotor
extern const char Name_hkpConstraintMotor[24] = "hkpConstraintMotor";
extern const char Name_minForce[] = "minForce";
extern const char Name_maxForce[] = "maxForce";
extern const ClassMember Members_hkpLimitedForceConstraintMotor[] = {
    {Name_minForce, 0, 0, TypeReal, TypeVoid, 0, None, 12, 0},
    {Name_maxForce, 0, 0, TypeReal, TypeVoid, 0, None, 16, 0},
};
extern const char Name_hkpLimitedForceConstraintMotor[32] = "hkpLimitedForceConstraintMotor";
#endif

#ifdef RANGE_HkReflection_translationsMembers
extern const Class Class_80714108;
extern const Class Class_80714508;
extern const Class Class_hkpPulleyConstraintDataAtoms;
extern const char Name_translations[] = "translations";
extern const char Name_pulley[] = "pulley";
extern const ClassMember Members_hkpPulleyConstraintDataAtoms[] = {
    {Name_translations, &Class_80714108, 0, TypeStruct, TypeVoid, 0, None, 0, 0},
    {Name_pulley, &Class_80714508, 0, TypeStruct, TypeVoid, 0, None, 48, 0},
};
extern const char Name_atoms[] = "atoms";
extern const ClassMember Members_atoms[] = {
    {Name_atoms, &Class_hkpPulleyConstraintDataAtoms, 0, TypeStruct, TypeVoid, 0, Align16, 16, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpConstraintData
extern const char Name_CONSTRAINT_TYPE_BALLANDSOCKET[] = "CONSTRAINT_TYPE_BALLANDSOCKET";
extern const char Name_CONSTRAINT_TYPE_HINGE[] = "CONSTRAINT_TYPE_HINGE";
extern const char Name_CONSTRAINT_TYPE_LIMITEDHINGE[] = "CONSTRAINT_TYPE_LIMITEDHINGE";
extern const char Name_CONSTRAINT_TYPE_POINTTOPATH[] = "CONSTRAINT_TYPE_POINTTOPATH";
extern const char Name_CONSTRAINT_TYPE_PRISMATIC[] = "CONSTRAINT_TYPE_PRISMATIC";
extern const char Name_CONSTRAINT_TYPE_RAGDOLL[] = "CONSTRAINT_TYPE_RAGDOLL";
extern const char Name_CONSTRAINT_TYPE_STIFFSPRING[] = "CONSTRAINT_TYPE_STIFFSPRING";
extern const char Name_CONSTRAINT_TYPE_WHEEL[28] = "CONSTRAINT_TYPE_WHEEL";
extern const char Name_CONSTRAINT_TYPE_GENERIC[] = "CONSTRAINT_TYPE_GENERIC";
extern const char Name_CONSTRAINT_TYPE_CONTACT[] = "CONSTRAINT_TYPE_CONTACT";
extern const char Name_CONSTRAINT_TYPE_BREAKABLE[] = "CONSTRAINT_TYPE_BREAKABLE";
extern const char Name_CONSTRAINT_TYPE_MALLEABLE[] = "CONSTRAINT_TYPE_MALLEABLE";
extern const char Name_CONSTRAINT_TYPE_POINTTOPLANE[] = "CONSTRAINT_TYPE_POINTTOPLANE";
extern const char Name_CONSTRAINT_TYPE_PULLEY[] = "CONSTRAINT_TYPE_PULLEY";
extern const char Name_CONSTRAINT_TYPE_ROTATIONAL[] = "CONSTRAINT_TYPE_ROTATIONAL";
extern const char Name_CONSTRAINT_TYPE_HINGE_LIMITS[] = "CONSTRAINT_TYPE_HINGE_LIMITS";
extern const char Name_CONSTRAINT_TYPE_RAGDOLL_LIMITS[] = "CONSTRAINT_TYPE_RAGDOLL_LIMITS";
extern const char Name_CONSTRAINT_TYPE_CUSTOM[] = "CONSTRAINT_TYPE_CUSTOM";
extern const char Name_BEGIN_CONSTRAINT_CHAIN_TYPES[] = "BEGIN_CONSTRAINT_CHAIN_TYPES";
extern const char Name_CONSTRAINT_TYPE_STIFF_SPRING_CHAIN[] = "CONSTRAINT_TYPE_STIFF_SPRING_CHAIN";
extern const char Name_CONSTRAINT_TYPE_BALL_SOCKET_CHAIN[] = "CONSTRAINT_TYPE_BALL_SOCKET_CHAIN";
extern const char Name_CONSTRAINT_TYPE_POWERED_CHAIN[36] = "CONSTRAINT_TYPE_POWERED_CHAIN";
extern const EnumItem Items_CONSTRAINT_TYPE_BALLANDSOCKET[] = {
    {0, Name_CONSTRAINT_TYPE_BALLANDSOCKET},
    {1, Name_CONSTRAINT_TYPE_HINGE},
    {2, Name_CONSTRAINT_TYPE_LIMITEDHINGE},
    {3, Name_CONSTRAINT_TYPE_POINTTOPATH},
    {6, Name_CONSTRAINT_TYPE_PRISMATIC},
    {7, Name_CONSTRAINT_TYPE_RAGDOLL},
    {8, Name_CONSTRAINT_TYPE_STIFFSPRING},
    {9, Name_CONSTRAINT_TYPE_WHEEL},
    {10, Name_CONSTRAINT_TYPE_GENERIC},
    {11, Name_CONSTRAINT_TYPE_CONTACT},
    {12, Name_CONSTRAINT_TYPE_BREAKABLE},
    {13, Name_CONSTRAINT_TYPE_MALLEABLE},
    {14, Name_CONSTRAINT_TYPE_POINTTOPLANE},
    {15, Name_CONSTRAINT_TYPE_PULLEY},
    {16, Name_CONSTRAINT_TYPE_ROTATIONAL},
    {18, Name_CONSTRAINT_TYPE_HINGE_LIMITS},
    {19, Name_CONSTRAINT_TYPE_RAGDOLL_LIMITS},
    {20, Name_CONSTRAINT_TYPE_CUSTOM},
    {100, Name_BEGIN_CONSTRAINT_CHAIN_TYPES},
    {100, Name_CONSTRAINT_TYPE_STIFF_SPRING_CHAIN},
    {101, Name_CONSTRAINT_TYPE_BALL_SOCKET_CHAIN},
    {102, Name_CONSTRAINT_TYPE_POWERED_CHAIN},
};
extern const char Name_ConstraintType[] = "ConstraintType";
extern const ClassEnum Enum_ConstraintType[] = {
    {Name_ConstraintType, Items_CONSTRAINT_TYPE_BALLANDSOCKET, 22, 0, 0},
};
extern const char Name_userData[] = "userData";
extern const ClassMember Members_hkpConstraintData[] = {
    {Name_userData, 0, 0, TypeUlong, TypeVoid, 0, None, 8, 0},
};
extern const char Name_hkpConstraintData[24] = "hkpConstraintData";
extern const char Name_PRIORITY_INVALID[] = "PRIORITY_INVALID";
extern const char Name_PRIORITY_PSI[] = "PRIORITY_PSI";
extern const char Name_PRIORITY_SIMPLIFIED_TOI_UNUSED[] = "PRIORITY_SIMPLIFIED_TOI_UNUSED";
extern const char Name_PRIORITY_TOI[] = "PRIORITY_TOI";
extern const char Name_PRIORITY_TOI_HIGHER[] = "PRIORITY_TOI_HIGHER";
extern const char Name_PRIORITY_TOI_FORCED[24] = "PRIORITY_TOI_FORCED";
extern const EnumItem Items_PRIORITY_INVALID[] = {
    {0, Name_PRIORITY_INVALID},
    {1, Name_PRIORITY_PSI},
    {2, Name_PRIORITY_SIMPLIFIED_TOI_UNUSED},
    {3, Name_PRIORITY_TOI},
    {4, Name_PRIORITY_TOI_HIGHER},
    {5, Name_PRIORITY_TOI_FORCED},
};
extern const char Name_TYPE_NORMAL[] = "TYPE_NORMAL";
extern const char Name_TYPE_CHAIN[] = "TYPE_CHAIN";
extern const EnumItem Items_TYPE_NORMAL[] = {
    {0, Name_TYPE_NORMAL},
    {1, Name_TYPE_CHAIN},
};
extern const char Name_DO_NOT_ADD_REFERENCES[] = "DO_NOT_ADD_REFERENCES";
extern const char Name_DO_ADD_REFERENCES[24] = "DO_ADD_REFERENCES";
extern const EnumItem Items_DO_NOT_ADD_REFERENCES[] = {
    {0, Name_DO_NOT_ADD_REFERENCES},
    {1, Name_DO_ADD_REFERENCES},
};
extern const char Name_CLONE_INSTANCES_ONLY[] = "CLONE_INSTANCES_ONLY";
extern const char Name_CLONE_DATAS_WITH_MOTORS[] = "CLONE_DATAS_WITH_MOTORS";
extern const char Name_CLONE_FORCE_SHALLOW[24] = "CLONE_FORCE_SHALLOW";
extern const EnumItem Items_CLONE_INSTANCES_ONLY[] = {
    {0, Name_CLONE_INSTANCES_ONLY},
    {1, Name_CLONE_DATAS_WITH_MOTORS},
    {2, Name_CLONE_FORCE_SHALLOW},
};
extern const char Name_ON_DESTRUCTION_REMAP[] = "ON_DESTRUCTION_REMAP";
extern const char Name_ON_DESTRUCTION_REMOVE[] = "ON_DESTRUCTION_REMOVE";
extern const char Name_ON_DESTRUCTION_RESET_REMOVE[32] = "ON_DESTRUCTION_RESET_REMOVE";
extern const EnumItem Items_ON_DESTRUCTION_REMAP[] = {
    {0, Name_ON_DESTRUCTION_REMAP},
    {1, Name_ON_DESTRUCTION_REMOVE},
    {2, Name_ON_DESTRUCTION_RESET_REMOVE},
};
extern const char Name_ConstraintPriority[] = "ConstraintPriority";
extern const char Name_InstanceType[] = "InstanceType";
extern const char Name_AddReferences[] = "AddReferences";
extern const char Name_CloningMode[] = "CloningMode";
extern const char Name_OnDestructionRemapInfo[] = "OnDestructionRemapInfo";
extern const ClassEnum Enum_ConstraintPriority[] = {
    {Name_ConstraintPriority, Items_PRIORITY_INVALID, 6, 0, 0},
};
extern const ClassEnum Enum_InstanceType[] = {
    {Name_InstanceType, Items_TYPE_NORMAL, 2, 0, 0},
};
extern const ClassEnum Enum_AddReferences[] = {
    {Name_AddReferences, Items_DO_NOT_ADD_REFERENCES, 2, 0, 0},
};
extern const ClassEnum Enum_CloningMode[] = {
    {Name_CloningMode, Items_CLONE_INSTANCES_ONLY, 3, 0, 0},
};
extern const ClassEnum Enum_OnDestructionRemapInfo[] = {
    {Name_OnDestructionRemapInfo, Items_ON_DESTRUCTION_REMAP, 3, 0, 0},
};
extern const char Name_data[] = "data";
extern const char Name_size[] = "size";
extern const char Name_capacityAndFlags[] = "capacityAndFlags";
extern const ClassMember Members_hkpConstraintInstanceSmallArraySerializeOverrideType[] = {
    {Name_data, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 0, 0},
    {Name_size, 0, 0, TypeUint16, TypeVoid, 0, None, 4, 0},
    {Name_capacityAndFlags, 0, 0, TypeUint16, TypeVoid, 0, None, 6, 0},
};
#endif

#ifdef RANGE_HkReflection_MOTION_INVALID
extern const char Name_MOTION_INVALID[] = "MOTION_INVALID";
extern const char Name_MOTION_DYNAMIC[] = "MOTION_DYNAMIC";
extern const char Name_MOTION_SPHERE_INERTIA[] = "MOTION_SPHERE_INERTIA";
extern const char Name_MOTION_BOX_INERTIA[] = "MOTION_BOX_INERTIA";
extern const char Name_MOTION_KEYFRAMED[] = "MOTION_KEYFRAMED";
extern const char Name_MOTION_FIXED[] = "MOTION_FIXED";
extern const char Name_MOTION_THIN_BOX_INERTIA[] = "MOTION_THIN_BOX_INERTIA";
extern const char Name_MOTION_CHARACTER[] = "MOTION_CHARACTER";
extern const char Name_MOTION_MAX_ID[20] = "MOTION_MAX_ID";
extern const EnumItem Items_MOTION_INVALID[] = {
    {0, Name_MOTION_INVALID},
    {1, Name_MOTION_DYNAMIC},
    {2, Name_MOTION_SPHERE_INERTIA},
    {3, Name_MOTION_BOX_INERTIA},
    {4, Name_MOTION_KEYFRAMED},
    {5, Name_MOTION_FIXED},
    {6, Name_MOTION_THIN_BOX_INERTIA},
    {7, Name_MOTION_CHARACTER},
    {8, Name_MOTION_MAX_ID},
};
extern const char Name_MotionType[] = "MotionType";
extern const ClassEnum Enum_MotionType[] = {
    {Name_MotionType, Items_MOTION_INVALID, 9, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpAabbPhantom
extern const Class Class_hkAabb;
extern const char Name_aabb[] = "aabb";
extern const char Name_overlappingCollidables[] = "overlappingCollidables";
extern const char Name_orderDirty[16] = "orderDirty";
extern const ClassMember Members_hkpAabbPhantom[] = {
    {Name_aabb, &Class_hkAabb, 0, TypeStruct, TypeVoid, 0, None, 176, 0},
    {Name_overlappingCollidables, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 208, 0},
    {Name_orderDirty, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 220, 0},
};
extern const char Name_hkpAabbPhantom[16] = "hkpAabbPhantom";
#endif

#ifdef RANGE_HkReflection_hkpPhantom
extern const char Name_overlapListeners[] = "overlapListeners";
extern const char Name_phantomListeners[] = "phantomListeners";
extern const ClassMember Members_hkpPhantom[] = {
    {Name_overlapListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 140, 0},
    {Name_phantomListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 152, 0},
};
extern const char Name_hkpPhantom[16] = "hkpPhantom";
#endif

#ifdef RANGE_HkReflection_hkpShapePhantom
extern const Class Class_hkMotionState;
extern const char Name_motionState[16] = "motionState";
extern const ClassMember Members_hkpShapePhantom[] = {
    {Name_motionState, &Class_hkMotionState, 0, TypeStruct, TypeVoid, 0, None, 176, 0},
};
extern const char Name_hkpShapePhantom[] = "hkpShapePhantom";
#endif

#ifdef RANGE_HkReflection_collidableMembers
extern const Class Class_807126E8;
extern const Class Class_hkpSimpleShapePhantomCollisionDetail;
extern const char Name_collidable[16] = "collidable";
extern const ClassMember Members_hkpSimpleShapePhantomCollisionDetail[] = {
    {Name_collidable, &Class_807126E8, 0, TypePointer, TypeStruct, 0, None, 0, 0},
};
extern const char Name_collisionDetails[] = "collisionDetails";
extern const char Name_orderDirty[] = "orderDirty";
extern const ClassMember Members_collisionDetails[] = {
    {Name_collisionDetails, &Class_hkpSimpleShapePhantomCollisionDetail, 0, TypeArray, TypeStruct, 0, SerializeIgnored, 352, 0},
    {Name_orderDirty, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 364, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpDefaultWorldMemoryWatchDog
extern const char Name_freeHeapMemoryRequested[] = "freeHeapMemoryRequested";
extern const ClassMember Members_hkpDefaultWorldMemoryWatchDog[] = {
    {Name_freeHeapMemoryRequested, 0, 0, TypeInt32, TypeVoid, 0, None, 8, 0},
};
extern const char Name_hkpDefaultWorldMemoryWatchDog[] = "hkpDefaultWorldMemoryWatchDog";
extern const char Name_hkWorldMemoryAvailableWatchDog[32] = "hkWorldMemoryAvailableWatchDog";
#endif

#ifdef RANGE_HkReflection_FIND_CONTACTS_DEFAULT
extern const char Name_FIND_CONTACTS_DEFAULT[] = "FIND_CONTACTS_DEFAULT";
extern const char Name_FIND_CONTACTS_EXTRA[24] = "FIND_CONTACTS_EXTRA";
extern const EnumItem Items_FIND_CONTACTS_DEFAULT[] = {
    {0, Name_FIND_CONTACTS_DEFAULT},
    {1, Name_FIND_CONTACTS_EXTRA},
};
extern const char Name_RESET_TOI[] = "RESET_TOI";
extern const char Name_RESET_TIM[] = "RESET_TIM";
extern const char Name_RESET_AABB[] = "RESET_AABB";
extern const char Name_RESET_ALL[] = "RESET_ALL";
extern const EnumItem Items_RESET_TOI[] = {
    {1, Name_RESET_TOI},
    {2, Name_RESET_TIM},
    {4, Name_RESET_AABB},
    {7, Name_RESET_ALL},
};
extern const char Name_INTEGRATE[16] = "INTEGRATE";
extern const char Name_COLLIDE[] = "COLLIDE";
extern const EnumItem Items_INTEGRATE[] = {
    {0, Name_INTEGRATE},
    {1, Name_COLLIDE},
};
extern const char Name_FindContacts[] = "FindContacts";
extern const char Name_ResetCollisionInformation[] = "ResetCollisionInformation";
extern const char Name_LastProcessingStep[] = "LastProcessingStep";
extern const ClassEnum Enum_FindContacts[] = {
    {Name_FindContacts, Items_FIND_CONTACTS_DEFAULT, 2, 0, 0},
    {Name_ResetCollisionInformation, Items_RESET_TOI, 4, 0, 0},
};
#endif
}
