#include "Components/WeaponComponent.h"
#include "Scripting/ScriptArgs.h"

typedef ComponentProperties Arsenal;
struct ChildList;
struct WeaponList {
    Weapon** data;
    unsigned short count, capacity;
};
struct WeaponScore {
    virtual float Evaluate(Weapon*) = 0;
};

extern "C" {
extern int expectedArgs;
extern PropertyDescriptor* activeWeapon;
extern const float zero;
Arsenal* GetArsenal(EntityView*);
ChildList* GetChildren(EntityView*);
JPSGeneralEntity* ChildAt(ChildList*, unsigned);
JPSGeneralEntity* FindChild(ChildList*, const Name&);
unsigned CountChildren(ChildList*);
void InsertWeapon(WeaponList*, unsigned short, Weapon* const&);
Handle GetActiveWeapon(Arsenal*);
Handle GetEmptyWeapon(Arsenal*);
void SetActiveWeapon(Arsenal*, const Handle&);
bool SetActiveWeaponByName(Arsenal*, const Name&);
Handle ChooseBestWeapon(Arsenal*, int, const Handle&);
Handle SelectWeapon(Arsenal*, WeaponScore*);

#ifdef RANGE_ArsenalCurrent
Handle GetActiveWeapon(Arsenal* self) {
    EntityView* entity = 0;
    self->ReadEntity(&activeWeapon->fields[0], &entity, 0);
    Handle result;
    if (entity) result = HandleFor(entity);
    return result;
}
#endif

#ifdef DRAFT_ArsenalChildren
Handle GetEmptyWeapon(Arsenal* self) {
    EntityView* owner = self->owner;
    ChildList* children = GetChildren(owner);
    if (children) {
        for (unsigned i = 0; i < CountChildren(children); ++i) {
            EntityView* entity = ChildAt(children, i);
            if (!entity) continue;
            Weapon* weapon = GetWeapon(entity);
            if (weapon && GetShotsLeft(weapon) == 0) return HandleFor(entity);
        }
    }
    return Handle();
}

void GetAllWeapons(Arsenal* self, WeaponList& list) {
    EntityView* owner = self->owner;
    ChildList* children = GetChildren(owner);
    if (!children) return;
    for (unsigned i = 0; i < CountChildren(children); ++i) {
        EntityView* entity = ChildAt(children, i);
        if (!entity) continue;
        Weapon* weapon = GetWeapon(entity);
        if (weapon) InsertWeapon(&list, list.count, weapon);
    }
}
#endif

#ifdef RANGE_ArsenalSelect
Handle SelectWeapon(Arsenal* self, WeaponScore* score) {
    float best = zero;
    EntityView* selected = 0;
    ChildList* children = GetChildren(self->owner);
    if (children) {
        for (unsigned i = 0; i < CountChildren(children); ++i) {
            EntityView* entity = ChildAt(children, i);
            if (!entity) continue;
            Weapon* weapon = GetWeapon(entity);
            if (!weapon) continue;
            float value = score->Evaluate(weapon);
            if (value > zero && value > best) {
                best = value;
                selected = weapon->owner;
            }
        }
    }
    Handle result;
    if (selected) result = HandleFor(selected);
    return result;
}
#endif

#ifdef RANGE_ArsenalChoose
struct TargetScore {
    const void* dispatch;
    Arsenal* arsenal;
    int type;
    const Handle* target;
};
extern const char targetScoreTable[];
Handle ChooseBestWeapon(Arsenal* self, int type, const Handle& target) {
    TargetScore score;
    score.type = type;
    score.arsenal = self;
    score.dispatch = targetScoreTable;
    score.target = &target;
    return SelectWeapon(self, reinterpret_cast<WeaponScore*>(&score));
}
#endif

#ifdef RANGE_ArsenalActivate
void SetActiveWeapon(Arsenal* self, const Handle& handle) {
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    self->WriteEntity(&activeWeapon->fields[0], entity, 0);
    Weapon* weapon = GetWeapon(entity);
    if (weapon) SetAttackAnimation(weapon);
}
#endif

#ifdef RANGE_ArsenalActivateNamed
bool SetActiveWeaponByName(Arsenal* self, const Name& name) {
    ChildList* children = GetChildren(self->owner);
    if (children) {
        EntityView* entity = FindChild(children, name);
        if (entity && GetWeapon(entity)) {
            SetActiveWeapon(self, HandleFor(entity));
            return true;
        }
    }
    return false;
}
#endif

inline EntityView* PopOwner(ScriptArgs& args, Handle& owner) {
    PopHandle(&args, owner);
    World* registry = world;
    return owner.id == 0 ? 0 : Resolve(registry, owner);
}

#ifdef RANGE_Script_GetActiveWeapon
int Script_GetActiveWeapon(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetActiveWeapon", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    Handle result;
    Arsenal* arsenal = GetArsenal(entity);
    if (arsenal) result = GetActiveWeapon(arsenal);
    PushHandle(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_GetEmptyWeapon
int Script_GetEmptyWeapon(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetEmptyWeapon", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    EntityView* entity = PopOwner(args, owner);
    Handle result;
    Arsenal* arsenal = GetArsenal(entity);
    if (arsenal) result = GetEmptyWeapon(arsenal);
    PushHandle(&args, result);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SetActiveWeapon
int Script_SetActiveWeapon(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_SetActiveWeapon", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Handle weapon;
    PopHandle(&args, weapon);
    EntityView* entity = PopOwner(args, owner);
    Arsenal* arsenal = GetArsenal(entity);
    if (arsenal) SetActiveWeapon(arsenal, weapon);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetActiveWeaponByName
int Script_SetActiveWeaponByName(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_SetActiveWeaponByName", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    EntityView* entity = PopOwner(args, owner);
    Arsenal* arsenal = GetArsenal(entity);
    if (arsenal) {
        PushBool(&args, SetActiveWeaponByName(arsenal, name));
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 1;
    }
    PushBool(&args, false);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_ChooseBestWeapon
int Script_ChooseBestWeapon(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "Script_ChooseBestWeapon", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Handle target;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, target);
    EntityView* entity = PopOwner(args, owner);
    Arsenal* arsenal = GetArsenal(entity);
    Handle result;
    if (arsenal) result = ChooseBestWeapon(arsenal, GetTypeFromString(name), target);
    PushHandle(&args, result);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif
}
