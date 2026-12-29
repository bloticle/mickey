#include "Entities/ActorView.h"
#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct Ammo;
enum AmmoType { Paint, Thinner };
Ammo* GetAmmo(EntityView*);
void AddAmmo(Ammo*, AmmoType, float);
int SetComponentDisabled(const Handle&, const Name&, bool);
Disableable* GetController(EntityView*);

#ifdef RANGE_Script_AddPaintAmmo
int Script_AddPaintAmmo(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_AddPaintAmmo", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    float amount;
    PopFloat(&args, amount);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    Ammo* ammo = GetAmmo(entity);
    if (!ammo) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    AddAmmo(ammo, Paint, amount);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_AddThinnerAmmo
int Script_AddThinnerAmmo(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_AddThinnerAmmo", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    float amount;
    PopFloat(&args, amount);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    Ammo* ammo = GetAmmo(entity);
    if (!ammo) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    AddAmmo(ammo, Thinner, amount);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_EnableComponent
int Script_EnableComponent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "EnableComponent", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    Handle target(Handle::ForWrite);
    RetainName(&name);
    Name copy = name;
    target.id = owner.id;
    int results = SetComponentDisabled(target, copy, false);
    ReleaseName(&copy);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return results;
}
#endif

#ifdef RANGE_Script_DisableComponent
int Script_DisableComponent(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "DisableComponent", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    Handle target(Handle::ForWrite);
    RetainName(&name);
    Name copy = name;
    target.id = owner.id;
    int results = SetComponentDisabled(target, copy, true);
    ReleaseName(&copy);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return results;
}
#endif

#ifdef RANGE_Script_AIController_SetDisabled
int Script_AIController_SetDisabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "AIController_SetDisabled", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool disabled;
    PopBool(&args, disabled);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Disableable* controller = GetController(entity);
    if (controller) controller->SetDisabled(disabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
