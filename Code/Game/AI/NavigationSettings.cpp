#include "BehaviorSettings.h"

extern "C" {
struct Pools;
struct MeshLayer;
void ReadSetting(PropertyResult*, Pools*, const Name&, const char*);
void SetPoolSize(MeshLayer*, const char*, int);

inline void DropResult(PropertyResult& result, Property* property) {
    if (property) {
        bool enabled = OSDisableInterrupts() != 0;
        unsigned remaining = --result.value->references;
        OSRestoreInterrupts(enabled);
        if (!remaining)
            result.value->DeleteThis();
    }
}

inline int ReadCount(Pools* self, const char* label, const char* fallback) {
    PropertyResult result;
    Name key = {Intern(label)};
    ReadSetting(&result, self, key, fallback);
    Property* property = result.value;
    int value = property->integer;
    DropResult(result, property);
    ReleaseName(&key);
    return value;
}

#ifdef RANGE_ConfigureObstaclePools
void ConfigureObstaclePools(Pools* self, MeshLayer* layer) {
    int size = ReadCount(self, "ObstaclePtrsPoolSize", "0");
    if (size > 0)
        SetPoolSize(layer, "ObstaclePtrsPoolSize", size);
    size = ReadCount(self, "LocalMapPoolSize", "0");
    if (size > 0)
        SetPoolSize(layer, "LocalMapPoolSize", size);
    size = ReadCount(self, "VectorPoolSize", "0");
    if (size > 0)
        SetPoolSize(layer, "VectorPoolSize", size);
    size = ReadCount(self, "PolylinePoolSize", "0");
    if (size > 0)
        SetPoolSize(layer, "PolylinePoolSize", size);
    size = ReadCount(self, "PolylinePtrsPoolSize", "0");
    if (size > 0)
        SetPoolSize(layer, "PolylinePtrsPoolSize", size);
    size = ReadCount(self, "PreAggregatePoolSize", "0");
    if (size > 0)
        SetPoolSize(layer, "PreAggregatePoolSize", size);
    size = ReadCount(self, "PreAggregatePtrsPoolSize", "0");
    if (size > 0)
        SetPoolSize(layer, "PreAggregatePtrsPoolSize", size);
    size = ReadCount(self, "AreaPoolSize", "0");
    if (size > 0)
        SetPoolSize(layer, "AreaPoolSize", size);
}
#endif

#ifdef RANGE_CombatRequiresKynapse
bool CombatRequiresKynapse(Behavior* self, void* properties) {
    ReturnedName group = self->GetConfigName();
    Name key = {Intern("RequiresKynapse")};
    PropertyResult result;
    ReadProperty(&result, properties, group, key, "true");
    Property* property = result.value;
    bool requiresKynapse = property->integer != 0;
    DropResult(result, property);
    ReleaseName(&key);
    ReleaseName(&group);
    return requiresKynapse;
}
#endif

#ifdef RANGE_LoadCombatTransitions
struct Combat : Behavior {
    char unknown38;
    bool transitionIn;
    bool transitionOut;
    bool requiresKynapse;
    bool faceTarget;
    bool dropCombat;
    bool lowerPriority;
    char unknown3F[5];
    Property* overrideTurnRate;
};

inline void LoadFlag(Behavior* self, Source* source, bool& dest, const char* label, const char* fallback) {
    PropertyResult result;
    Name key;
    ReturnedName group = self->GetConfigName();
    key.text = Intern(label);
    ReadProperty(&result, source->properties, group, key, fallback);
    dest = result.value->integer != 0;
    Release(result);
    ReleaseName(&key);
    ReleaseName(&group);
}

void LoadCombatTransitions(Combat* self, Source* source) {
    LoadFlag(self, source, self->transitionIn, "TransitionIn", "true");
    LoadFlag(self, source, self->transitionOut, "TransitionOut", "true");
    LoadFlag(self, source, self->requiresKynapse, "RequiresKynapse", "true");
    LoadFlag(self, source, self->faceTarget, "FaceTargetOnCombatStateChange", "true");
    LoadFlag(self, source, self->dropCombat, "DropCombatOnUnreachableTarget", "false");
    LoadFlag(self, source, self->lowerPriority, "CombatTransitionOutLowerPriority", "true");
    BindConfig(self, source, self->overrideTurnRate, "OverrideTurnRate", "-1");
    self->background = true;
}
#endif

#ifdef RANGE_ConfigureObstacleLayers
struct MeshNode {
    void* mesh;
    MeshNode* next;
};
struct MeshList {
    MeshNode* first;
    MeshNode* last;
};

MeshLayer* CreateManager(void*, const char*, const char*);
MeshLayer* AddChild(MeshLayer*, const char*, const char*);
void SetString(MeshLayer*, const char*, const char*);
void CollectMeshes(void*, MeshList*);
void AddMesh(Pools*, int*, MeshLayer*, void*);
void FreeNode(void*, MeshNode*);

inline void SetLimit(Pools* self, MeshLayer* layer, const char* label, const char* fallback, const char* setting) {
    PropertyResult result;
    Name key = {Intern(label)};
    ReadSetting(&result, self, key, fallback);
    SetPoolSize(layer, setting, result.value->integer);
    Release(result);
    ReleaseName(&key);
}

inline void PopulateMeshes(Pools* self, MeshLayer* layer, MeshList& meshes, int& count) {
    for (MeshNode* i = meshes.first; i; i = i ? i->next : i)
        AddMesh(self, &count, layer, i->mesh);
}

void ConfigureObstacleLayers(Pools* self, void* parent, void* scene) {
    MeshList meshes;
    int floorCount, outlineCount;
    char allocator;
    MeshLayer* manager = CreateManager(parent, "CAiMeshLayerManager", "AiMeshLayerManager");
    MeshLayer* floors = AddChild(manager, "Layer", "ThinnedFloors");
    SetString(floors, "Class", "CObstaclesLayer");
    SetLimit(self, floors, "ThinnedFloors_MaxMeshCount", "16", "MaxMeshCount");
    SetLimit(self, floors, "ThinnedFloors_MaxLocalMap", "8", "MaxLocalMap");
    SetLimit(self, floors, "ThinnedFloors_MaxObstacles", "200", "MaxObstacles");
    SetLimit(self, floors, "ThinnedFloors_MaxProjections", "200", "MaxProjections");
    floorCount = 0;
    meshes.first = 0;
    meshes.last = 0;
    CollectMeshes(scene, &meshes);
    PopulateMeshes(self, floors, meshes, floorCount);
    SetString(AddChild(floors, "ObstaclesAccessor", 0), "Class", "JPSObstaclesAccessor_ThinnedFloor");

    MeshLayer* outlines = AddChild(manager, "Layer", "EntityOutlines");
    SetString(outlines, "Class", "CObstaclesLayer");
    SetLimit(self, outlines, "EntityOutlines_MaxMeshCount", "16", "MaxMeshCount");
    SetLimit(self, outlines, "EntityOutlines_MaxLocalMap", "8", "MaxLocalMap");
    SetLimit(self, outlines, "EntityOutlines_MaxObstacles", "100", "MaxObstacles");
    SetLimit(self, outlines, "EntityOutlines_MaxProjections", "100", "MaxProjections");
    outlineCount = 0;
    PopulateMeshes(self, outlines, meshes, outlineCount);
    SetString(AddChild(outlines, "ObstaclesAccessor", 0), "Class", "CObstaclesAccessor_EntityOutline");

    for (MeshNode* node = meshes.first; node;) {
        MeshNode* next = node->next;
        FreeNode(&allocator, node);
        node = next;
    }
    meshes.first = 0;
    meshes.last = 0;
}
#endif
}
