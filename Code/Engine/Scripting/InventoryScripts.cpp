#include "Scripting/ScriptArgs.h"
#include "Components/InventoryComponent.h"

extern "C" {
extern int expectedArgs;

inline int Finish(ScriptArgs& args, Name& item, int results) {
    ReleaseName(&item);
    ReleaseArgs(&args, -1);
    return results;
}

#ifdef RANGE_Script_AddItem
int Script_AddItem(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "Script_AddItem", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    Name item = {emptyName};
    float amount;
    PopFloat(&args, amount);
    PopName(&args, item);
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) return Finish(args, item, 0);
    Inventory* inventory = GetInventory(entity);
    if (!inventory) return Finish(args, item, 0);
    Name source = {Intern(0)};
    AddItem(inventory, item, amount, 0, source);
    ReleaseName(&source);
    return Finish(args, item, 0);
}
#endif

#ifdef RANGE_Script_RemoveItem
int Script_RemoveItem(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "Script_RemoveItem", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    Name item = {emptyName};
    float amount;
    PopFloat(&args, amount);
    PopName(&args, item);
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) return Finish(args, item, 0);
    Inventory* inventory = GetInventory(entity);
    if (!inventory) return Finish(args, item, 0);
    RemoveItem(inventory, item, amount);
    return Finish(args, item, 0);
}
#endif

#ifdef RANGE_Script_SetItemCount
int Script_SetItemCount(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "Script_SetItemCount", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    Name item = {emptyName};
    float amount;
    PopFloat(&args, amount);
    PopName(&args, item);
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) return Finish(args, item, 0);
    Inventory* inventory = GetInventory(entity);
    if (!inventory) return Finish(args, item, 0);
    SetItemCount(inventory, item, amount);
    return Finish(args, item, 0);
}
#endif

#ifdef RANGE_Script_HasItem
int Script_HasItem(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "Script_HasItem", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    Name item = {emptyName};
    float amount;
    PopFloat(&args, amount);
    PopName(&args, item);
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) return Finish(args, item, 0);
    Inventory* inventory = GetInventory(entity);
    if (!inventory) return Finish(args, item, 0);
    PushBool(&args, HasItem(inventory, item, amount));
    return Finish(args, item, 1);
}
#endif

#ifdef RANGE_Script_GetMaxTickets
int Script_GetMaxTickets(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetMaxTickets", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    PopHandle(&args, handle);
    World* registry = world;
    EntityView* entity = handle.id == 0 ? 0 : Resolve(registry, handle);
    if (!entity) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    Inventory* inventory = GetInventory(entity);
    if (!inventory) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    PushInt(&args, GetMaxTickets(inventory));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

inline void SelectProperty(Name& name, PropertyDescriptor* property) {
    const char* text = property->fields[0].text;
    if (name.text != text) {
        Name copy = {text};
        RetainName(&copy);
        ReleaseName(&name);
        name = copy;
    }
}

inline void SetAmmoMax(Inventory* inventory, AmmoProperties& ammo, const float& maximum, const float& segment) {
    float amount;
    Name name = {emptyName};
    SelectProperty(name, ammo.segmentAmount);
    inventory->WriteFloat(&name, segment, 0);
    SelectProperty(name, ammo.maximum);
    inventory->WriteFloat(&name, maximum, 0);
    SelectProperty(name, ammo.amount);
    inventory->ReadFloat(&name, &amount, 0);
    if (amount > maximum) inventory->WriteFloat(&name, maximum, 0);
    ReleaseName(&name);
}

#ifdef RANGE_Script_SetPaintMax
int Script_SetPaintMax(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "Script_SetPaintMax", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    float maximum, segment;
    PopFloat(&args, segment);
    PopFloat(&args, maximum);
    PopHandle(&args, handle);
    World* registry = world;
    Handle player = registry->player;
    EntityView* entity = player.id == 0 ? 0 : Resolve(registry, player);
    Inventory* inventory = GetInventory(entity);
    if (!inventory) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetAmmoMax(inventory, inventoryProperties.paint, maximum, segment);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_SetThinnerMax
int Script_SetThinnerMax(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "Script_SetThinnerMax", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle handle;
    float maximum, segment;
    PopFloat(&args, segment);
    PopFloat(&args, maximum);
    PopHandle(&args, handle);
    World* registry = world;
    Handle player = registry->player;
    EntityView* entity = player.id == 0 ? 0 : Resolve(registry, player);
    Inventory* inventory = GetInventory(entity);
    if (!inventory) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetAmmoMax(inventory, inventoryProperties.thinner, maximum, segment);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
