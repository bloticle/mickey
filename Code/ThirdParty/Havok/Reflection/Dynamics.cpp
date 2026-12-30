#include "Reflection.h"

using namespace Reflection;

extern "C" {
#ifdef RANGE_HkReflection_rigidBodiesMembers
extern const Class Class_hkpRigidBody;
extern const Class Class_807150F0;
extern const Class Class_hkpAction;
extern const Class Class_hkpPhantom;
extern const char Name_rigidBodies[] = "rigidBodies";
extern const char Name_constraints[] = "constraints";
extern const char Name_actions[] = "actions";
extern const char Name_phantoms[] = "phantoms";
extern const char Name_name[] = "name";
extern const char Name_userData[] = "userData";
extern const char Name_active[] = "active";
extern const ClassMember Members_hkpPhysicsSystem[] = {
    {Name_rigidBodies, &Class_hkpRigidBody, 0, TypeArray, TypePointer, 0, None, 8, 0},
    {Name_constraints, &Class_807150F0, 0, TypeArray, TypePointer, 0, None, 20, 0},
    {Name_actions, &Class_hkpAction, 0, TypeArray, TypePointer, 0, None, 32, 0},
    {Name_phantoms, &Class_hkpPhantom, 0, TypeArray, TypePointer, 0, None, 44, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 56, 0},
    {Name_userData, 0, 0, TypeUlong, TypeVoid, 0, None, 60, 0},
    {Name_active, 0, 0, TypeBool, TypeVoid, 0, None, 64, 0},
};
#endif

#ifdef RANGE_HkReflection_SOLVER_TYPE_INVALID
extern const char Name_SOLVER_TYPE_INVALID[24] = "SOLVER_TYPE_INVALID";
extern const char Name_SOLVER_TYPE_2ITERS_SOFT[] = "SOLVER_TYPE_2ITERS_SOFT";
extern const char Name_SOLVER_TYPE_2ITERS_MEDIUM[32] = "SOLVER_TYPE_2ITERS_MEDIUM";
extern const char Name_SOLVER_TYPE_2ITERS_HARD[] = "SOLVER_TYPE_2ITERS_HARD";
extern const char Name_SOLVER_TYPE_4ITERS_SOFT[] = "SOLVER_TYPE_4ITERS_SOFT";
extern const char Name_SOLVER_TYPE_4ITERS_MEDIUM[32] = "SOLVER_TYPE_4ITERS_MEDIUM";
extern const char Name_SOLVER_TYPE_4ITERS_HARD[] = "SOLVER_TYPE_4ITERS_HARD";
extern const char Name_SOLVER_TYPE_8ITERS_SOFT[] = "SOLVER_TYPE_8ITERS_SOFT";
extern const char Name_SOLVER_TYPE_8ITERS_MEDIUM[32] = "SOLVER_TYPE_8ITERS_MEDIUM";
extern const char Name_SOLVER_TYPE_8ITERS_HARD[] = "SOLVER_TYPE_8ITERS_HARD";
extern const char Name_SOLVER_TYPE_MAX_ID[24] = "SOLVER_TYPE_MAX_ID";
extern const EnumItem Items_SOLVER_TYPE_INVALID[] = {
    {0, Name_SOLVER_TYPE_INVALID},
    {1, Name_SOLVER_TYPE_2ITERS_SOFT},
    {2, Name_SOLVER_TYPE_2ITERS_MEDIUM},
    {3, Name_SOLVER_TYPE_2ITERS_HARD},
    {4, Name_SOLVER_TYPE_4ITERS_SOFT},
    {5, Name_SOLVER_TYPE_4ITERS_MEDIUM},
    {6, Name_SOLVER_TYPE_4ITERS_HARD},
    {7, Name_SOLVER_TYPE_8ITERS_SOFT},
    {8, Name_SOLVER_TYPE_8ITERS_MEDIUM},
    {9, Name_SOLVER_TYPE_8ITERS_HARD},
    {10, Name_SOLVER_TYPE_MAX_ID},
};
extern const char Name_SIMULATION_TYPE_INVALID[] = "SIMULATION_TYPE_INVALID";
extern const char Name_SIMULATION_TYPE_DISCRETE[] = "SIMULATION_TYPE_DISCRETE";
extern const char Name_SIMULATION_TYPE_CONTINUOUS[] = "SIMULATION_TYPE_CONTINUOUS";
extern const char Name_SIMULATION_TYPE_MULTITHREADED[] = "SIMULATION_TYPE_MULTITHREADED";
extern const EnumItem Items_SIMULATION_TYPE_INVALID[] = {
    {0, Name_SIMULATION_TYPE_INVALID},
    {1, Name_SIMULATION_TYPE_DISCRETE},
    {2, Name_SIMULATION_TYPE_CONTINUOUS},
    {3, Name_SIMULATION_TYPE_MULTITHREADED},
};
extern const char Name_CONTACT_POINT_ACCEPT_ALWAYS[] = "CONTACT_POINT_ACCEPT_ALWAYS";
extern const char Name_CONTACT_POINT_REJECT_DUBIOUS[] = "CONTACT_POINT_REJECT_DUBIOUS";
extern const char Name_CONTACT_POINT_REJECT_MANY[] = "CONTACT_POINT_REJECT_MANY";
extern const EnumItem Items_CONTACT_POINT_ACCEPT_ALWAYS[] = {
    {0, Name_CONTACT_POINT_ACCEPT_ALWAYS},
    {1, Name_CONTACT_POINT_REJECT_DUBIOUS},
    {2, Name_CONTACT_POINT_REJECT_MANY},
};
extern const char Name_BROADPHASE_BORDER_ASSERT[] = "BROADPHASE_BORDER_ASSERT";
extern const char Name_BROADPHASE_BORDER_FIX_ENTITY[36] = "BROADPHASE_BORDER_FIX_ENTITY";
extern const char Name_BROADPHASE_BORDER_REMOVE_ENTITY[] = "BROADPHASE_BORDER_REMOVE_ENTITY";
extern const char Name_BROADPHASE_BORDER_DO_NOTHING[] = "BROADPHASE_BORDER_DO_NOTHING";
extern const EnumItem Items_BROADPHASE_BORDER_ASSERT[] = {
    {0, Name_BROADPHASE_BORDER_ASSERT},
    {1, Name_BROADPHASE_BORDER_FIX_ENTITY},
    {2, Name_BROADPHASE_BORDER_REMOVE_ENTITY},
    {3, Name_BROADPHASE_BORDER_DO_NOTHING},
};
#endif

#ifdef RANGE_HkReflection_SolverType
extern const char Name_SolverType[];
extern const EnumItem Items_SOLVER_TYPE_INVALID[];
extern const char Name_SimulationType[];
extern const EnumItem Items_SIMULATION_TYPE_INVALID[];
extern const char Name_ContactPointGeneration[];
extern const EnumItem Items_CONTACT_POINT_ACCEPT_ALWAYS[];
extern const char Name_BroadPhaseBorderBehaviour[];
extern const EnumItem Items_BROADPHASE_BORDER_ASSERT[];
extern const ClassEnum Enum_SolverType[] = {
    {Name_SolverType, Items_SOLVER_TYPE_INVALID, 11, 0, 0},
};
extern const ClassEnum Enum_SimulationType[] = {
    {Name_SimulationType, Items_SIMULATION_TYPE_INVALID, 4, 0, 0},
};
extern const ClassEnum Enum_ContactPointGeneration[] = {
    {Name_ContactPointGeneration, Items_CONTACT_POINT_ACCEPT_ALWAYS, 3, 0, 0},
};
extern const ClassEnum Enum_BroadPhaseBorderBehaviour[] = {
    {Name_BroadPhaseBorderBehaviour, Items_BROADPHASE_BORDER_ASSERT, 4, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpWorldCinfo
extern const Class Class_hkpSimulation;
extern const Class Class_hkpRigidBody;
extern const Class Class_hkMultiThreadCheck;
extern const Class Class_hkpPhantom;
extern const char Name_hkpWorldCinfo[] = "hkpWorldCinfo";
extern const char Name_RR_MODE_REINTEGRATE[] = "RR_MODE_REINTEGRATE";
extern const char Name_RR_MODE_RECOLLIDE_BROADPHASE[] = "RR_MODE_RECOLLIDE_BROADPHASE";
extern const char Name_RR_MODE_RECOLLIDE_NARROWPHASE[] = "RR_MODE_RECOLLIDE_NARROWPHASE";
extern const char Name_RR_MODE_ALL[] = "RR_MODE_ALL";
extern const EnumItem Items_RR_MODE_REINTEGRATE[] = {
    {1, Name_RR_MODE_REINTEGRATE},
    {2, Name_RR_MODE_RECOLLIDE_BROADPHASE},
    {4, Name_RR_MODE_RECOLLIDE_NARROWPHASE},
    {7, Name_RR_MODE_ALL},
};
extern const char Name_MT_ACCESS_CHECKING_ENABLED[] = "MT_ACCESS_CHECKING_ENABLED";
extern const char Name_MT_ACCESS_CHECKING_DISABLED[] = "MT_ACCESS_CHECKING_DISABLED";
extern const EnumItem Items_MT_ACCESS_CHECKING_ENABLED[] = {
    {0, Name_MT_ACCESS_CHECKING_ENABLED},
    {1, Name_MT_ACCESS_CHECKING_DISABLED},
};
extern const char Name_SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS[] = "SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS";
extern const char Name_SHIFT_BROADPHASE_IGNORE_ENTITY_AABBS[] = "SHIFT_BROADPHASE_IGNORE_ENTITY_AABBS";
extern const EnumItem Items_SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS[] = {
    {0, Name_SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS},
    {1, Name_SHIFT_BROADPHASE_IGNORE_ENTITY_AABBS},
};
extern const char Name_ReintegrationRecollideMode[] = "ReintegrationRecollideMode";
extern const char Name_MtAccessChecking[] = "MtAccessChecking";
extern const char Name_CachedAabbUpdate[] = "CachedAabbUpdate";
extern const ClassEnum Enum_ReintegrationRecollideMode[] = {
    {Name_ReintegrationRecollideMode, Items_RR_MODE_REINTEGRATE, 4, 0, 0},
    {Name_MtAccessChecking, Items_MT_ACCESS_CHECKING_ENABLED, 2, 0, 0},
    {Name_CachedAabbUpdate, Items_SHIFT_BROADPHASE_UPDATE_ENTITY_AABBS, 2, 0, 0},
};
extern const char Name_simulation[16] = "simulation";
extern const char Name_gravity[] = "gravity";
extern const char Name_fixedIsland[] = "fixedIsland";
extern const char Name_fixedRigidBody[20] = "fixedRigidBody";
extern const char Name_activeSimulationIslands[] = "activeSimulationIslands";
extern const char Name_inactiveSimulationIslands[] = "inactiveSimulationIslands";
extern const char Name_dirtySimulationIslands[] = "dirtySimulationIslands";
extern const char Name_maintenanceMgr[] = "maintenanceMgr";
extern const char Name_memoryWatchDog[] = "memoryWatchDog";
extern const char Name_assertOnRunningOutOfSolverMemory[] = "assertOnRunningOutOfSolverMemory";
extern const char Name_broadPhase[] = "broadPhase";
extern const char Name_kdTreeManager[] = "kdTreeManager";
extern const char Name_autoUpdateTree[] = "autoUpdateTree";
extern const char Name_broadPhaseDispatcher[] = "broadPhaseDispatcher";
extern const char Name_phantomBroadPhaseListener[] = "phantomBroadPhaseListener";
extern const char Name_entityEntityBroadPhaseListener[] = "entityEntityBroadPhaseListener";
extern const char Name_broadPhaseBorderListener[] = "broadPhaseBorderListener";
extern const char Name_multithreadedSimulationJobData[] = "multithreadedSimulationJobData";
extern const char Name_collisionInput[20] = "collisionInput";
extern const char Name_collisionFilter[] = "collisionFilter";
extern const char Name_collisionDispatcher[] = "collisionDispatcher";
extern const char Name_convexListFilter[] = "convexListFilter";
extern const char Name_pendingOperations[] = "pendingOperations";
extern const char Name_pendingOperationsCount[] = "pendingOperationsCount";
extern const char Name_pendingBodyOperationsCount[] = "pendingBodyOperationsCount";
extern const char Name_criticalOperationsLockCount[] = "criticalOperationsLockCount";
extern const char Name_criticalOperationsLockCountForPhantoms[44] = "criticalOperationsLockCountForPhantoms";
extern const char Name_blockExecutingPendingOperations[] = "blockExecutingPendingOperations";
extern const char Name_criticalOperationsAllowed[] = "criticalOperationsAllowed";
extern const char Name_pendingOperationQueues[] = "pendingOperationQueues";
extern const char Name_pendingOperationQueueCount[] = "pendingOperationQueueCount";
extern const char Name_multiThreadCheck[] = "multiThreadCheck";
extern const char Name_processActionsInSingleThread[] = "processActionsInSingleThread";
extern const char Name_minDesiredIslandSize[28] = "minDesiredIslandSize";
extern const char Name_modifyConstraintCriticalSection[] = "modifyConstraintCriticalSection";
extern const char Name_isLocked[] = "isLocked";
extern const char Name_islandDirtyListCriticalSection[] = "islandDirtyListCriticalSection";
extern const char Name_propertyMasterLock[] = "propertyMasterLock";
extern const char Name_wantSimulationIslands[] = "wantSimulationIslands";
extern const char Name_snapCollisionToConvexEdgeThreshold[] = "snapCollisionToConvexEdgeThreshold";
extern const char Name_snapCollisionToConcaveEdgeThreshold[] = "snapCollisionToConcaveEdgeThreshold";
extern const char Name_enableToiWeldRejection[] = "enableToiWeldRejection";
extern const char Name_wantDeactivation[] = "wantDeactivation";
extern const char Name_shouldActivateOnRigidBodyTransformChange[] = "shouldActivateOnRigidBodyTransformChange";
extern const char Name_deactivationReferenceDistance[] = "deactivationReferenceDistance";
extern const char Name_toiCollisionResponseRotateNormal[] = "toiCollisionResponseRotateNormal";
extern const char Name_maxSectorsPerCollideTask[] = "maxSectorsPerCollideTask";
extern const char Name_processToisMultithreaded[] = "processToisMultithreaded";
extern const char Name_maxEntriesPerToiCollideTask[] = "maxEntriesPerToiCollideTask";
extern const char Name_maxNumToiCollisionPairsSinglethreaded[] = "maxNumToiCollisionPairsSinglethreaded";
extern const char Name_simulationType[] = "simulationType";
extern const char Name_numToisTillAllowedPenetrationSimplifiedToi[] = "numToisTillAllowedPenetrationSimplifiedToi";
extern const char Name_numToisTillAllowedPenetrationToi[] = "numToisTillAllowedPenetrationToi";
extern const char Name_numToisTillAllowedPenetrationToiHigher[] = "numToisTillAllowedPenetrationToiHigher";
extern const char Name_numToisTillAllowedPenetrationToiForced[] = "numToisTillAllowedPenetrationToiForced";
extern const char Name_compressedMeshShapeOnSpu[] = "compressedMeshShapeOnSpu";
extern const char Name_lastEntityUid[] = "lastEntityUid";
extern const char Name_lastIslandUid[] = "lastIslandUid";
extern const char Name_lastConstraintUid[] = "lastConstraintUid";
extern const char Name_phantoms[16] = "phantoms";
extern const char Name_actionListeners[] = "actionListeners";
extern const char Name_entityListeners[] = "entityListeners";
extern const char Name_phantomListeners[] = "phantomListeners";
extern const char Name_constraintListeners[] = "constraintListeners";
extern const char Name_worldDeletionListeners[] = "worldDeletionListeners";
extern const char Name_islandActivationListeners[] = "islandActivationListeners";
extern const char Name_worldPostSimulationListeners[] = "worldPostSimulationListeners";
extern const char Name_worldPostIntegrateListeners[] = "worldPostIntegrateListeners";
extern const char Name_worldPostCollideListeners[] = "worldPostCollideListeners";
extern const char Name_islandPostIntegrateListeners[] = "islandPostIntegrateListeners";
extern const char Name_islandPostCollideListeners[] = "islandPostCollideListeners";
extern const char Name_contactListeners[] = "contactListeners";
extern const char Name_contactImpulseLimitBreachedListeners[] = "contactImpulseLimitBreachedListeners";
extern const char Name_broadPhaseBorder[] = "broadPhaseBorder";
extern const char Name_collisionCallbackUtil[] = "collisionCallbackUtil";
extern const char Name_destructionWorld[] = "destructionWorld";
extern const char Name_broadPhaseExtents[] = "broadPhaseExtents";
extern const char Name_broadPhaseNumMarkers[] = "broadPhaseNumMarkers";
extern const char Name_sizeOfToiEventQueue[] = "sizeOfToiEventQueue";
extern const char Name_broadPhaseQuerySize[] = "broadPhaseQuerySize";
extern const char Name_broadPhaseUpdateSize[] = "broadPhaseUpdateSize";
extern const char Name_contactPointGeneration[] = "contactPointGeneration";
extern const ClassMember Members_hkpWorld[] = {
    {Name_simulation, &Class_hkpSimulation, 0, TypePointer, TypeStruct, 0, None, 8, 0},
    {Name_gravity, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
    {Name_fixedIsland, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 32, 0},
    {Name_fixedRigidBody, &Class_hkpRigidBody, 0, TypePointer, TypeStruct, 0, None, 36, 0},
    {Name_activeSimulationIslands, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 40, 0},
    {Name_inactiveSimulationIslands, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 52, 0},
    {Name_dirtySimulationIslands, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 64, 0},
    {Name_maintenanceMgr, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 76, 0},
    {Name_memoryWatchDog, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 80, 0},
    {Name_assertOnRunningOutOfSolverMemory, 0, 0, TypeBool, TypeVoid, 0, SerializeIgnored, 84, 0},
    {Name_broadPhase, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 88, 0},
    {Name_kdTreeManager, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 92, 0},
    {Name_autoUpdateTree, 0, 0, TypeBool, TypeVoid, 0, None, 96, 0},
    {Name_broadPhaseDispatcher, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 100, 0},
    {Name_phantomBroadPhaseListener, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 104, 0},
    {Name_entityEntityBroadPhaseListener, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 108, 0},
    {Name_broadPhaseBorderListener, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 112, 0},
    {Name_multithreadedSimulationJobData, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 116, 0},
    {Name_collisionInput, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 120, 0},
    {Name_collisionFilter, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 124, 0},
    {Name_collisionDispatcher, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 128, 0},
    {Name_convexListFilter, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 132, 0},
    {Name_pendingOperations, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 136, 0},
    {Name_pendingOperationsCount, 0, 0, TypeInt32, TypeVoid, 0, None, 140, 0},
    {Name_pendingBodyOperationsCount, 0, 0, TypeInt32, TypeVoid, 0, SerializeIgnored, 144, 0},
    {Name_criticalOperationsLockCount, 0, 0, TypeInt32, TypeVoid, 0, None, 148, 0},
    {Name_criticalOperationsLockCountForPhantoms, 0, 0, TypeInt32, TypeVoid, 0, None, 152, 0},
    {Name_blockExecutingPendingOperations, 0, 0, TypeBool, TypeVoid, 0, None, 156, 0},
    {Name_criticalOperationsAllowed, 0, 0, TypeBool, TypeVoid, 0, None, 157, 0},
    {Name_pendingOperationQueues, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 160, 0},
    {Name_pendingOperationQueueCount, 0, 0, TypeInt32, TypeVoid, 0, None, 164, 0},
    {Name_multiThreadCheck, &Class_hkMultiThreadCheck, 0, TypeStruct, TypeVoid, 0, SerializeIgnored, 168, 0},
    {Name_processActionsInSingleThread, 0, 0, TypeBool, TypeVoid, 0, None, 176, 0},
    {Name_minDesiredIslandSize, 0, 0, TypeUint32, TypeVoid, 0, None, 180, 0},
    {Name_modifyConstraintCriticalSection, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 184, 0},
    {Name_isLocked, 0, 0, TypeInt32, TypeVoid, 0, None, 188, 0},
    {Name_islandDirtyListCriticalSection, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 192, 0},
    {Name_propertyMasterLock, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 196, 0},
    {Name_wantSimulationIslands, 0, 0, TypeBool, TypeVoid, 0, None, 200, 0},
    {Name_snapCollisionToConvexEdgeThreshold, 0, 0, TypeReal, TypeVoid, 0, None, 204, 0},
    {Name_snapCollisionToConcaveEdgeThreshold, 0, 0, TypeReal, TypeVoid, 0, None, 208, 0},
    {Name_enableToiWeldRejection, 0, 0, TypeBool, TypeVoid, 0, None, 212, 0},
    {Name_wantDeactivation, 0, 0, TypeBool, TypeVoid, 0, None, 213, 0},
    {Name_shouldActivateOnRigidBodyTransformChange, 0, 0, TypeBool, TypeVoid, 0, None, 214, 0},
    {Name_deactivationReferenceDistance, 0, 0, TypeReal, TypeVoid, 0, None, 216, 0},
    {Name_toiCollisionResponseRotateNormal, 0, 0, TypeReal, TypeVoid, 0, None, 220, 0},
    {Name_maxSectorsPerCollideTask, 0, 0, TypeInt32, TypeVoid, 0, None, 224, 0},
    {Name_processToisMultithreaded, 0, 0, TypeBool, TypeVoid, 0, None, 228, 0},
    {Name_maxEntriesPerToiCollideTask, 0, 0, TypeInt32, TypeVoid, 0, None, 232, 0},
    {Name_maxNumToiCollisionPairsSinglethreaded, 0, 0, TypeInt32, TypeVoid, 0, None, 236, 0},
    {Name_simulationType, 0, 0, TypeEnum, TypeInt32, 0, SerializeIgnored, 240, 0},
    {Name_numToisTillAllowedPenetrationSimplifiedToi, 0, 0, TypeReal, TypeVoid, 0, None, 244, 0},
    {Name_numToisTillAllowedPenetrationToi, 0, 0, TypeReal, TypeVoid, 0, None, 248, 0},
    {Name_numToisTillAllowedPenetrationToiHigher, 0, 0, TypeReal, TypeVoid, 0, None, 252, 0},
    {Name_numToisTillAllowedPenetrationToiForced, 0, 0, TypeReal, TypeVoid, 0, None, 256, 0},
    {Name_compressedMeshShapeOnSpu, 0, 0, TypeBool, TypeVoid, 0, None, 260, 0},
    {Name_lastEntityUid, 0, 0, TypeUint32, TypeVoid, 0, None, 264, 0},
    {Name_lastIslandUid, 0, 0, TypeUint32, TypeVoid, 0, None, 268, 0},
    {Name_lastConstraintUid, 0, 0, TypeUint32, TypeVoid, 0, None, 272, 0},
    {Name_phantoms, &Class_hkpPhantom, 0, TypeArray, TypePointer, 0, None, 276, 0},
    {Name_actionListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 288, 0},
    {Name_entityListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 300, 0},
    {Name_phantomListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 312, 0},
    {Name_constraintListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 324, 0},
    {Name_worldDeletionListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 336, 0},
    {Name_islandActivationListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 348, 0},
    {Name_worldPostSimulationListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 360, 0},
    {Name_worldPostIntegrateListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 372, 0},
    {Name_worldPostCollideListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 384, 0},
    {Name_islandPostIntegrateListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 396, 0},
    {Name_islandPostCollideListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 408, 0},
    {Name_contactListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 420, 0},
    {Name_contactImpulseLimitBreachedListeners, 0, 0, TypeArray, TypePointer, 0, SerializeIgnored, 432, 0},
    {Name_broadPhaseBorder, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 444, 0},
    {Name_collisionCallbackUtil, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 448, 0},
    {Name_destructionWorld, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 452, 0},
    {Name_broadPhaseExtents, 0, 0, TypeVector4, TypeVoid, 2, None, 784, 0},
    {Name_broadPhaseNumMarkers, 0, 0, TypeInt32, TypeVoid, 0, None, 816, 0},
    {Name_sizeOfToiEventQueue, 0, 0, TypeInt32, TypeVoid, 0, None, 820, 0},
    {Name_broadPhaseQuerySize, 0, 0, TypeInt32, TypeVoid, 0, None, 824, 0},
    {Name_broadPhaseUpdateSize, 0, 0, TypeInt32, TypeVoid, 0, None, 828, 0},
    {Name_contactPointGeneration, 0, 0, TypeEnum, TypeInt8, 0, SerializeIgnored, 832, 0},
};
extern const char Name_hkpWorld[16] = "hkpWorld";
#endif

#ifdef RANGE_HkReflection_hkpWorldObject
extern const Class Class_hkpLinkedCollidable;
extern const Class Class_hkMultiThreadCheck;
extern const Class Class_80713EB8;
extern const char Name_convexPieceStream[];
extern const char Name_convexPieceOffsets[];
extern const char Name_convexPieceSingleTriangles[];
extern const char Name_MULTI_THREADING_CHECKS_ENABLE[] = "MULTI_THREADING_CHECKS_ENABLE";
extern const char Name_MULTI_THREADING_CHECKS_IGNORE[] = "MULTI_THREADING_CHECKS_IGNORE";
extern const EnumItem Items_MULTI_THREADING_CHECKS_ENABLE[] = {
    {0, Name_MULTI_THREADING_CHECKS_ENABLE},
    {1, Name_MULTI_THREADING_CHECKS_IGNORE},
};
extern const char Name_BROAD_PHASE_INVALID[] = "BROAD_PHASE_INVALID";
extern const char Name_BROAD_PHASE_ENTITY[] = "BROAD_PHASE_ENTITY";
extern const char Name_BROAD_PHASE_PHANTOM[] = "BROAD_PHASE_PHANTOM";
extern const char Name_BROAD_PHASE_BORDER[] = "BROAD_PHASE_BORDER";
extern const char Name_BROAD_PHASE_MAX_ID[24] = "BROAD_PHASE_MAX_ID";
extern const EnumItem Items_BROAD_PHASE_INVALID[] = {
    {0, Name_BROAD_PHASE_INVALID},
    {1, Name_BROAD_PHASE_ENTITY},
    {2, Name_BROAD_PHASE_PHANTOM},
    {3, Name_BROAD_PHASE_BORDER},
    {4, Name_BROAD_PHASE_MAX_ID},
};
extern const char Name_MtChecks[] = "MtChecks";
extern const char Name_BroadPhaseType[20] = "BroadPhaseType";
extern const ClassEnum Enum_MtChecks[] = {
    {Name_MtChecks, Items_MULTI_THREADING_CHECKS_ENABLE, 2, 0, 0},
    {Name_BroadPhaseType, Items_BROAD_PHASE_INVALID, 5, 0, 0},
};
extern const char Name_world[] = "world";
extern const char Name_userData[] = "userData";
extern const char Name_collidable[] = "collidable";
extern const char Name_multiThreadCheck[] = "multiThreadCheck";
extern const char Name_name[] = "name";
extern const char Name_properties[] = "properties";
extern const char Name_aiData[] = "aiData";
extern const char Name_treeData[16] = "treeData";
extern const ClassMember Members_hkpWorldObject[] = {
    {Name_world, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 8, 0},
    {Name_userData, 0, 0, TypeUlong, TypeVoid, 0, None, 12, 0},
    {Name_collidable, &Class_hkpLinkedCollidable, 0, TypeStruct, TypeVoid, 0, None, 16, 0},
    {Name_multiThreadCheck, &Class_hkMultiThreadCheck, 0, TypeStruct, TypeVoid, 0, None, 108, 0},
    {Name_name, 0, 0, TypeStringPtr, TypeVoid, 0, None, 116, 0},
    {Name_properties, &Class_80713EB8, 0, TypeArray, TypeStruct, 0, None, 120, 0},
    {Name_aiData, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 132, 0},
    {Name_treeData, 0, 0, TypePointer, TypeVoid, 0, SerializeIgnored, 136, 0},
};
extern const char Name_hkpWorldObject[] = "hkpWorldObject";
extern const ClassMember Members_convexPieceStream[] = {
    {Name_convexPieceStream, 0, 0, TypeArray, TypeUint32, 0, None, 8, 0},
    {Name_convexPieceOffsets, 0, 0, TypeArray, TypeUint32, 0, None, 20, 0},
    {Name_convexPieceSingleTriangles, 0, 0, TypeArray, TypeUint32, 0, None, 32, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpMoppCode
extern const char Name_origShapeKey[];
extern const char Name_reindexedShapeKey[];
extern const char Name_hkpMoppCode[16] = "hkpMoppCode";
extern const ClassMember Members_origShapeKey[] = {
    {Name_origShapeKey, 0, 0, TypeUint32, TypeVoid, 0, None, 0, 0},
    {Name_reindexedShapeKey, 0, 0, TypeUint32, TypeVoid, 0, None, 4, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpConstrainedSystemFilter
extern const Class Class_hkpCollisionFilter;
extern const char Name_otherFilter[16] = "otherFilter";
extern const ClassMember Members_hkpConstrainedSystemFilter[] = {
    {Name_otherFilter, &Class_hkpCollisionFilter, 0, TypePointer, TypeStruct, 0, None, 52, 0},
};
extern const char Name_hkpConstrainedSystemFilter[32] = "hkpConstrainedSystemFilter";
#endif

#ifdef RANGE_HkReflection_hkpDisableEntityCollisionFilter
extern const Class Class_80715230;
extern const char Name_disabledEntities[24] = "disabledEntities";
extern const ClassMember Members_hkpDisableEntityCollisionFilter[] = {
    {Name_disabledEntities, &Class_80715230, 0, TypeArray, TypePointer, 0, None, 52, 0},
};
extern const char Name_hkpDisableEntityCollisionFilter[] = "hkpDisableEntityCollisionFilter";
extern const char Name_noGroupCollisionEnabled[] = "noGroupCollisionEnabled";
extern const char Name_collisionGroups[] = "collisionGroups";
extern const ClassMember Members_hkpGroupCollisionFilter[] = {
    {Name_noGroupCollisionEnabled, 0, 0, TypeBool, TypeVoid, 0, None, 48, 0},
    {Name_collisionGroups, 0, 0, TypeUint32, TypeVoid, 32, None, 52, 0},
};
extern const char Name_hkpGroupCollisionFilter[] = "hkpGroupCollisionFilter";
#endif

#ifdef RANGE_HkReflection_hkpMassProperties
extern const Class Class_80715BB0;
extern const char Name_volume[] = "volume";
extern const char Name_mass[] = "mass";
extern const char Name_centerOfMass[] = "centerOfMass";
extern const char Name_inertiaTensor[] = "inertiaTensor";
extern const ClassMember Members_hkpMassProperties[] = {
    {Name_volume, 0, 0, TypeReal, TypeVoid, 0, None, 0, 0},
    {Name_mass, 0, 0, TypeReal, TypeVoid, 0, None, 4, 0},
    {Name_centerOfMass, 0, 0, TypeVector4, TypeVoid, 0, None, 16, 0},
    {Name_inertiaTensor, 0, 0, TypeMatrix3, TypeVoid, 0, None, 32, 0},
};
extern const char Name_hkpMassProperties[24] = "hkpMassProperties";
extern const char Name_contacts[16] = "contacts";
extern const ClassMember Members_hkpPhysicsSystemWithContacts[] = {
    {Name_contacts, &Class_80715BB0, 0, TypeArray, TypePointer, 0, None, 68, 0},
};
extern const char Name_hkpPhysicsSystemWithContacts[32] = "hkpPhysicsSystemWithContacts";
#endif

#ifdef RANGE_HkReflection_INVALID_AGENT_TYPE
extern const char Name_INVALID_AGENT_TYPE[] = "INVALID_AGENT_TYPE";
extern const char Name_BOX_BOX_AGENT3[20] = "BOX_BOX_AGENT3";
extern const char Name_CAPSULE_TRIANGLE_AGENT3[] = "CAPSULE_TRIANGLE_AGENT3";
extern const char Name_PRED_GSK_AGENT3[] = "PRED_GSK_AGENT3";
extern const char Name_PRED_GSK_CYLINDER_AGENT3[] = "PRED_GSK_CYLINDER_AGENT3";
extern const char Name_CONVEX_LIST_AGENT3[] = "CONVEX_LIST_AGENT3";
extern const char Name_LIST_AGENT3[] = "LIST_AGENT3";
extern const char Name_BV_TREE_AGENT3[] = "BV_TREE_AGENT3";
extern const char Name_COLLECTION_COLLECTION_AGENT3[] = "COLLECTION_COLLECTION_AGENT3";
extern const char Name_COLLECTION_AGENT3[] = "COLLECTION_AGENT3";
extern const EnumItem Items_INVALID_AGENT_TYPE[] = {
    {0, Name_INVALID_AGENT_TYPE},
    {1, Name_BOX_BOX_AGENT3},
    {2, Name_CAPSULE_TRIANGLE_AGENT3},
    {3, Name_PRED_GSK_AGENT3},
    {4, Name_PRED_GSK_CYLINDER_AGENT3},
    {5, Name_CONVEX_LIST_AGENT3},
    {6, Name_LIST_AGENT3},
    {7, Name_BV_TREE_AGENT3},
    {8, Name_COLLECTION_COLLECTION_AGENT3},
    {9, Name_COLLECTION_AGENT3},
};
extern const char Name_SerializedAgentType[] = "SerializedAgentType";
extern const ClassEnum Enum_SerializedAgentType[] = {
    {Name_SerializedAgentType, Items_INVALID_AGENT_TYPE, 10, 0, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpSerializedDisplayMarker
extern const Class Class_hkpSerializedDisplayMarker;
extern const Class Class_hkpRigidBody;
extern const Class Class_hkpSerializedDisplayRbTransformsDisplayTransformPair;
extern const char Name_transform[16] = "transform";
extern const ClassMember Members_hkpSerializedDisplayMarker[] = {
    {Name_transform, 0, 0, TypeTransform, TypeVoid, 0, None, 16, 0},
};
extern const char Name_hkpSerializedDisplayMarker[32] = "hkpSerializedDisplayMarker";
extern const char Name_markers[] = "markers";
extern const ClassMember Members_hkpSerializedDisplayMarkerList[] = {
    {Name_markers, &Class_hkpSerializedDisplayMarker, 0, TypeArray, TypePointer, 0, None, 8, 0},
};
extern const char Name_hkpSerializedDisplayMarkerList[] = "hkpSerializedDisplayMarkerList";
extern const char Name_rb[] = "rb";
extern const char Name_localToDisplay[20] = "localToDisplay";
extern const ClassMember Members_hkpSerializedDisplayRbTransformsDisplayTransformPair[] = {
    {Name_rb, &Class_hkpRigidBody, 0, TypePointer, TypeStruct, 0, None, 0, 0},
    {Name_localToDisplay, 0, 0, TypeTransform, TypeVoid, 0, None, 16, 0},
};
extern const char Name_transforms[16] = "transforms";
extern const ClassMember Members_transforms[] = {
    {Name_transforms, &Class_hkpSerializedDisplayRbTransformsDisplayTransformPair, 0, TypeArray, TypeStruct, 0, None, 8, 0},
};
#endif

#ifdef RANGE_HkReflection_hkpPhysicsData
extern const Class Class_hkpWorldCinfo;
extern const Class Class_hkpPhysicsSystem;
extern const char Name_worldCinfo[16] = "worldCinfo";
extern const char Name_systems[] = "systems";
extern const ClassMember Members_hkpPhysicsData[] = {
    {Name_worldCinfo, &Class_hkpWorldCinfo, 0, TypePointer, TypeStruct, 0, None, 8, 0},
    {Name_systems, &Class_hkpPhysicsSystem, 0, TypeArray, TypePointer, 0, None, 12, 0},
};
extern const char Name_hkpPhysicsData[16] = "hkpPhysicsData";
#endif
}
