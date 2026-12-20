#include "../Scripting/ScriptArgs.h"

struct Handle { unsigned id; };
struct World {
    char unknown[0x68];
    Handle player;
};
struct Name {
    const char* text;
    const char* GetText() const { return text; }
};
// A nontrivial name returned by value uses a caller-owned result slot.
struct ReturnedName : Name { ReturnedName(const ReturnedName&); };
// Unknown virtual slots retain their Wii byte offsets.
struct Ability {
    virtual void Slot8() = 0;
    virtual void SlotC() = 0;
    virtual void Slot10() = 0;
    virtual void Slot14() = 0;
    virtual void Slot18() = 0;
    virtual void Slot1C() = 0;
    virtual ReturnedName GetName() = 0;
    virtual void Slot24() = 0;
    virtual void Slot28() = 0;
    virtual void Slot2C() = 0;
    virtual void Slot30() = 0;
    virtual void Slot34() = 0;
    virtual void Slot38() = 0;
    virtual void Slot3C() = 0;
    virtual void Slot40() = 0;
    virtual void Disable(const char*, int) = 0;
    virtual void Slot48() = 0;
    virtual void SetDisabled(bool) = 0;
    virtual void Slot50() = 0;
    virtual void Slot54() = 0;
    virtual int GetEnableValue(int) = 0;
};
struct AbilityList {
    Ability** items;
    unsigned short count;
    unsigned short capacity;
    Ability* operator[](unsigned short index) const { return items[index]; }
};
struct Prefix { char prefix[8]; };
struct EntityView { char unknown; };
struct PlayerOwner : Prefix, EntityView {};
struct Player {
    char unknown[0x1C];
    PlayerOwner* owner;
    char state[0xB0];
    bool stayInCombatIdle;
    char padding[0x17];
    EntityView* autoTarget;
    char gap[0xDC];
    AbilityList blastGroup;
    AbilityList brushGroup;
    AbilityList sketches;
};
struct Brush;
struct Inventory;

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
void DisableBrushGroup(Player*);
void DisableBlastGroup(Player*);
void EnableBrushGroup(Player*);
void EnableBlastGroup(Player*);
void DisablePaintThinner(Player*, bool);
void DisableSketches(Player*, bool);
Inventory* FindInventory(EntityView*);
int CountSketches(Inventory*, const Name&);
void SetDripsVisible(Player*, bool, int);

Ability* FindAbility(Player*, const AbilityList&, const Name&);
Ability* FindBlastAbility(Player*, const Name&);
Ability* FindBrushAbility(Player*, const Name&);
const char* Intern(const char*);
int CompareNames(const char*, const char*);

#ifdef RANGE_PlayerEnableGroups
void EnableBrushGroup(Player* player) {
    for (int i = 0; i < player->brushGroup.count; ++i) {
        ReturnedName name = player->brushGroup[i]->GetName();
        EnableAbility(player, name.GetText(), scriptNames + 0x209A, player->brushGroup[i]->GetEnableValue(0));
        ReleaseName(&name);
    }
}

void EnableBlastGroup(Player* player) {
    for (int i = 0; i < player->blastGroup.count; ++i) {
        ReturnedName name = player->blastGroup[i]->GetName();
        // The Wii controller takes the value from the parallel Brush list.
        EnableAbility(player, name.GetText(), scriptNames + 0x209A, player->brushGroup[i]->GetEnableValue(0));
        ReleaseName(&name);
    }
}
#endif

#ifdef RANGE_PlayerEnableSketches
extern const float defaultSketchAmount;
void GrantSketch(Inventory*, const Name&, float, int, const Name&);

inline void EnableSketch(Player* player, int i) {
    ReturnedName name = player->sketches[i]->GetName();
    EnableAbility(player, name.GetText(), scriptNames + 0x209A, player->sketches[i]->GetEnableValue(0));
    ReleaseName(&name);
}

inline void GrantDefaultAmount(Inventory* inventory, const Name& sketch) {
    Name source = {Intern(0)};
    GrantSketch(inventory, sketch, defaultSketchAmount, 0, source);
    ReleaseName(&source);
}

void EnableAllSketches(Player* player) {
    PlayerOwner* owner = player->owner;
    EntityView* entity = owner;
    Inventory* inventory = FindInventory(entity);
    for (int i = 0; i < player->sketches.count; ++i) {
        EnableSketch(player, i);

        ReturnedName sketch = player->sketches[i]->GetName();
        if (inventory) {
            GrantDefaultAmount(inventory, sketch);
        }
        ReleaseName(&sketch);
    }
}
#endif

#ifdef RANGE_PlayerAbilityGroups
void DisableBrushGroup(Player* player) {
    for (int i = 0; i < player->brushGroup.count; ++i) {
        Ability* ability = player->brushGroup[i];
        ability->Disable(scriptNames + 0x209A, 0);
    }
}

void DisableBlastGroup(Player* player) {
    for (int i = 0; i < player->blastGroup.count; ++i) {
        Ability* ability = player->blastGroup[i];
        ability->Disable(scriptNames + 0x209A, 0);
    }
}
#endif

#ifdef RANGE_PlayerAbilityLookup
Ability* FindBlastAbility(Player* player, const Name& name) {
    return FindAbility(player, player->blastGroup, name);
}

Ability* FindBrushAbility(Player* player, const Name& name) {
    return FindAbility(player, player->brushGroup, name);
}

Ability* FindSketch(Player* player, const Name& name) {
    return FindAbility(player, player->sketches, name);
}

inline bool SameName(const Name& lhs, const Name& rhs) {
    if (lhs.text == rhs.text)
        return true;
    if (!rhs.text || !lhs.text)
        return false;
    return CompareNames(lhs.text, rhs.text) == 0;
}

Ability* FindAbility(Player*, const AbilityList& list, const Name& name) {
    for (int i = 0; i < list.count; ++i) {
        ReturnedName candidate = list[i]->GetName();
        bool matches = SameName(candidate, name);
        ReleaseName(&candidate);

        if (matches)
            return list[i];
    }
    return 0;
}
#endif

#ifdef RANGE_PlayerAbilityFlags
void DisablePaintThinner(Player* player, bool disabled) {
    // Retail also toggles Jump here. It shares the Brush list.
    Name blast = {Intern(scriptNames + 0x4CAF)};
    Ability* ability = FindBlastAbility(player, blast);
    ReleaseName(&blast);
    if (ability)
        ability->SetDisabled(disabled);

    Name brush = {Intern(scriptNames + 0x78E0)};
    ability = FindBrushAbility(player, brush);
    ReleaseName(&brush);
    if (ability)
        ability->SetDisabled(disabled);

    Name jump = {Intern(scriptNames + 0x78E6)};
    ability = FindBrushAbility(player, jump);
    ReleaseName(&jump);
    if (ability)
        ability->SetDisabled(disabled);
}

void DisableSketches(Player* player, bool disabled) {
    for (int i = 0; i < player->sketches.count; ++i) {
        Ability* ability = player->sketches[i];
        ability->SetDisabled(disabled);
    }
}
#endif

#ifdef RANGE_PlayerCommands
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
    DisableAbility(player, name.GetText(), scriptNames + 0x209A);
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
    EnableAbility(player, name.GetText(), scriptNames + 0x209A, value);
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
            DisableBrushGroup(player);
            DisableBlastGroup(player);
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
            EnableBrushGroup(player);
            EnableBlastGroup(player);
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
#endif
}
