#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptArgs.h"

struct TemplateSpawner;
struct ParentLink;
struct SpawnedEntities {
    Handle* data;
    unsigned short count, capacity;
};
extern "C" {
extern int expectedArgs;
TemplateSpawner* GetSpawner(EntityView*);
void Spawn(TemplateSpawner*, EntityView*, int, SpawnedEntities*);
void PushSpawned(ScriptArgs*, const SpawnedEntities&);
void ReleaseSpawned(SpawnedEntities*);
EntityView* SpawnOne(TemplateSpawner*, EntityView*);
ParentLink* GetParentLink(EntityView*);
void SetParent(ParentLink*, JPSGeneralEntity* const&);
void NewTable(ScriptArgs*);
void SetTable(ScriptArgs*, int);

#ifdef RANGE_Script_ForceSpawn
int Script_ForceSpawn(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "TemplateSpawner_ForceSpawn", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    int count;
    PopInt(&args, count);
    PopHandle(&args, owner);
    SpawnedEntities result;
    result.data = 0;
    result.count = 0;
    result.capacity = 0;
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        PushSpawned(&args, result);
        ReleaseSpawned(&result);
        ReleaseArgs(&args, -1);
        return 1;
    }
    TemplateSpawner* spawner = GetSpawner(entity);
    if (!spawner) {
        PushSpawned(&args, result);
        ReleaseSpawned(&result);
        ReleaseArgs(&args, -1);
        return 1;
    }
    if (count > 0) Spawn(spawner, entity, count, &result);
    PushSpawned(&args, result);
    ReleaseSpawned(&result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_SpawnedTable
inline void PushEntry(ScriptArgs* args, int key, const Handle& entity) {
    PushInt(args, key);
    PushHandle(args, entity);
    SetTable(args, -3);
}

void PushSpawnedTable(ScriptArgs* args, const SpawnedEntities& list) {
    NewTable(args);
    for (int i = 0; i < list.count; ++i) {
        PushEntry(args, i + 1, list.data[(unsigned short)i]);
    }
}
#endif

#ifdef RANGE_Script_ForceSpawnThenParent
int Script_ForceSpawnThenParent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "TemplateSpawner_ForceSpawnThenParent", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    TemplateSpawner* spawner = GetSpawner(entity);
    if (!spawner) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    EntityView* child = SpawnOne(spawner, entity);
    if (!child) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    ParentLink* link = GetParentLink(child);
    if (!link) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetParent(link, static_cast<JPSGeneralEntity*>(entity));
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
