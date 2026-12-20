#include "../Scripting/ScriptArgs.h"

struct Handle { unsigned id; };
struct World {
    char unknown[0x68];
    Handle player;
};
struct Player {
    char unknown[0xD0];
    bool stayInCombatIdle;
    char padding[0x17];
    EntityView* autoTarget;
};
struct Brush;
struct Inventory;
struct Name { const char* text; };

extern "C" {
extern const char* emptyName;
// The ability commands use the shared "All" reason string at scriptNames + 0x209A.
void PopEntityPointer(ScriptArgs*, EntityView*&);
void PopName(ScriptArgs*, Name&);
void PopInt(ScriptArgs*, int&);
void ReleaseName(Name*);
void PushInt(ScriptArgs*, int);
void PushHandle(ScriptArgs*, const Handle&);
void GetHandle(Handle*, World*, EntityView*);
Player* FindPlayer(EntityView*);
Player* PlayerFromHandle(const Handle&);
Brush* GetBrush(Player*);
void SetBrushActive(Brush*, bool);
void DisableAbility(Player*, const char*, const char*);
void EnableAbility(Player*, const char*, const char*, int);
void DisableGroupA(Player*);
void DisableGroupB(Player*);
void EnableGroupA(Player*);
void EnableGroupB(Player*);
void DisablePaintThinner(Player*, bool);
void DisableSketches(Player*, bool);
Inventory* FindInventory(EntityView*);
int CountSketches(Inventory*, const Name&);
void SetDripsVisible(Player*, bool, int);

#pragma dont_inline on
void SetCombatIdle(Player* player, bool enabled) {
    player->stayInCombatIdle = enabled;
}

#pragma dont_inline off

extern int ActivatePaintBrushArgs;
int ActivatePaintBrush(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x765F, ActivatePaintBrushArgs);
    Handle handle = {0};
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Player* player = FindPlayer(entity);
    if (!player) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetBrushActive(GetBrush(player), true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int GetAutoTarget_PlayerArgs;
int GetAutoTarget_Player(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x7689, GetAutoTarget_PlayerArgs);
    World* registry = world;
    Handle current = registry->player;
    EntityView* entity = current.id == 0 ? 0 : Resolve(registry, current);
    if (!entity) {
        PushInt(&args, 0);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Player* player = FindPlayer(entity);
    if (!player) {
        PushInt(&args, 0);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Handle target;
    EntityView* selected = player->autoTarget;
    World* lookup = world;
    if (!selected)
        target.id = 0;
    else
        GetHandle(&target, lookup, selected);
    PushHandle(&args, target);
    ReleaseArgs(&args, -1);
    return 1;
}

extern int DisableAbility_PlayerArgs;
int DisableAbility_Player(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x76AE, DisableAbility_PlayerArgs);
    Handle handle = {0};
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    Player* player = FindPlayer(entity);
    if (!player) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    DisableAbility(player, name.text, scriptNames + 0x209A);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int EnableAbility_PlayerArgs;
int EnableAbility_Player(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, scriptNames + 0x76D4, EnableAbility_PlayerArgs);
    Handle handle = {0};
    Name name = {emptyName};
    int value;
    PopInt(&args, value);
    PopName(&args, name);
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    Player* player = FindPlayer(entity);
    if (!player) {
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 0;
    }
    EnableAbility(player, name.text, scriptNames + 0x209A, value);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int DisableAbilities_PlayerArgs;
int DisableAbilities_Player(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x76F9, DisableAbilities_PlayerArgs);
    EntityView* entity;
    PopEntityPointer(&args, entity);
    if (entity) {
        if (Player* player = FindPlayer(entity)) {
            DisableGroupA(player);
            DisableGroupB(player);
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}

extern int EnableAbilities_PlayerArgs;
int EnableAbilities_Player(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x770D, EnableAbilities_PlayerArgs);
    EntityView* entity;
    PopEntityPointer(&args, entity);
    if (entity) {
        if (Player* player = FindPlayer(entity)) {
            EnableGroupA(player);
            EnableGroupB(player);
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}

extern int PlayerHasPaintThinnerAbilitiesArgs;
int PlayerHasPaintThinnerAbilities(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x7720, PlayerHasPaintThinnerAbilitiesArgs);
    Handle current;
    bool enabled;
    PopBool(&args, enabled);
    current = world->player;
    if (Player* player = PlayerFromHandle(current))
        DisablePaintThinner(player, !enabled);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int PlayerHasPaintThinnerAbilitiesSDArgs;
int PlayerHasPaintThinnerAbilitiesSD(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x7738, PlayerHasPaintThinnerAbilitiesSDArgs);
    // The SD command consumes an entity but always updates the current player.
    EntityView* unused;
    Handle current;
    bool enabled;
    PopBool(&args, enabled);
    PopEntityPointer(&args, unused);
    current = world->player;
    if (Player* player = PlayerFromHandle(current))
        DisablePaintThinner(player, !enabled);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int PlayerHasSketchAbilitiesArgs;
int PlayerHasSketchAbilities(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x7752, PlayerHasSketchAbilitiesArgs);
    Handle current;
    bool enabled;
    PopBool(&args, enabled);
    current = world->player;
    if (Player* player = PlayerFromHandle(current))
        DisableSketches(player, !enabled);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int PlayerHasSketchAbilitiesSDArgs;
int PlayerHasSketchAbilitiesSD(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x776B, PlayerHasSketchAbilitiesSDArgs);
    // The SD command consumes an entity but always updates the current player.
    EntityView* unused;
    Handle current;
    bool enabled;
    PopBool(&args, enabled);
    PopEntityPointer(&args, unused);
    current = world->player;
    if (Player* player = PlayerFromHandle(current))
        DisableSketches(player, !enabled);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int GetSketchCountArgs;
int GetSketchCount(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x7786, GetSketchCountArgs);
    Handle handle = {0};
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) {
        PushInt(&args, 0);
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Player* player = FindPlayer(entity);
    if (!player) {
        PushInt(&args, 0);
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 1;
    }
    Inventory* inventory = FindInventory(entity);
    if (!inventory) {
        PushInt(&args, 0);
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 1;
    }
    PushInt(&args, CountSketches(inventory, name));
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}

extern int SetStayInCombatIdleArgs;
int SetStayInCombatIdle(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x7795, SetStayInCombatIdleArgs);
    Handle handle = {0};
    bool enabled;
    PopBool(&args, enabled);
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Player* player = FindPlayer(entity);
    if (!player) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetCombatIdle(player, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int PlayerSetDripsVisibleArgs;
int PlayerSetDripsVisible(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x77C0, PlayerSetDripsVisibleArgs);
    EntityView* entity;
    bool visible;
    PopBool(&args, visible);
    PopEntityPointer(&args, entity);
    if (entity) {
        if (Player* player = FindPlayer(entity)) {
            SetDripsVisible(player, visible, 0);
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
}
