#include "Components/InventoryComponent.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptContext.h"

#include "Scripting/PlayerUpdate.h"

extern "C" {
const float& ReadValue(void*);
void WriteValue(void*, const float&);

#define DEFINE_UPDATE(function, field) \
void function(Inventory* self, void* property, const float& value) { \
    if (value != ReadValue(property)) { \
        World* registry = world; \
        Handle handle = registry->player; \
        EntityView* player = handle.id == 0 ? 0 : Resolve(registry, handle); \
        EntityView* owner = self->owner; \
        if (owner == player) { \
            PlayerUpdate message; \
            InitUpdate(&message); \
            Name operation = {Intern("UPDATE")}; \
            SetOperation(&message, operation); \
            ReleaseName(&operation); \
            Name recipient = {Intern("Player01")}; \
            SetPlayer(&message, recipient); \
            ReleaseName(&recipient); \
            Name attribute = {Intern(field)}; \
            SetAttribute(&message, attribute); \
            ReleaseName(&attribute); \
            SetValue(&message, value); \
            SendUpdate(&message); \
            DestroyUpdate(&message, -1); \
        } \
        WriteValue(property, value); \
    } \
}

// Player fields

#ifdef RANGE_InventorySetPaintMax
DEFINE_UPDATE(InventorySetPaintMax, "PaintMax")
#endif

#ifdef RANGE_InventorySetPaintSegment
DEFINE_UPDATE(InventorySetPaintSegment, "PaintSegment")
#endif

#ifdef RANGE_InventorySetThinner
DEFINE_UPDATE(InventorySetThinner, "Thinner")
#endif

#ifdef RANGE_InventorySetThinnerMax
DEFINE_UPDATE(InventorySetThinnerMax, "ThinnerMax")
#endif

#ifdef RANGE_InventorySetThinnerSegment
DEFINE_UPDATE(InventorySetThinnerSegment, "ThinnerSegment")
#endif

#ifdef RANGE_InventorySetETicket
DEFINE_UPDATE(InventorySetETicket, "ETicket")
#endif

struct InventoryListener { char unknown[12]; };
struct InventoryEvents : Inventory, InventoryListener {};
struct ErrorInterface;
struct AssetManager;
void InitComponent(Inventory*, EntityView*, ErrorInterface*, AssetManager*);
void Subscribe(EntityDirectory*, const ScriptEvent&, InventoryListener*);

#ifdef RANGE_InventoryInit
void InitializeInventory(InventoryEvents* self, EntityView* entity, ErrorInterface* errors,
                         AssetManager* assets) {
    InitComponent(self, entity, errors, assets);
    ScriptEvent event;
    event.dispatch = eventTable;
    event.instigator = 0;
    event.activator = 0;
    event.type = 0x28;
    Handle owner = HandleFor(self->owner);
    event.instigator = owner.id;
    Subscribe(directory, event, self);
    event.type = 0x34;
    Subscribe(directory, event, self);
}
#endif

struct PickupEvent : ScriptEvent { Handle pickup; };
struct Pickup : ComponentProperties {};
struct PickupProperties {
    PropertyDescriptor* commands;
    PropertyDescriptor* unknown04[4];
    PropertyDescriptor* itemName;
};
extern PickupProperties pickupProperties;
Pickup* GetPickup(EntityView*);
bool ApplyCommand(Inventory*, const char*, bool, const Name&);

#ifdef RANGE_InventoryCanCollect
bool InventoryCanCollect(Inventory* self, const PickupEvent* event) {
    switch (event->type) {
    case 0x34: {
        EntityView* entity = ResolveEntity(event->pickup);
        if (!entity)
            break;
        Pickup* pickup = GetPickup(entity);
        if (!pickup)
            break;

        unsigned count = 0;
        pickup->GetElementCount(&pickupProperties.commands->fields[0], &count);
        bool any = false;
        for (unsigned i = 0; i < count; ++i) {
            Name cmd = {emptyName};
            pickup->ReadName(&pickupProperties.commands->fields[0], &cmd, i);
            Name item = {Intern(0)};
            any |= ApplyCommand(self, cmd.text, true, item);
            ReleaseName(&item);
            ReleaseName(&cmd);
        }
        return any;
    }
    }
    return false;
}
#endif

#ifdef RANGE_InventoryApplyCommand
char* Duplicate(const char*);
char* Tokenize(char*, const char*);
double ParseFloat(const char*);
void Free(char*);
bool TryAddItem(Inventory*, const Name&, float, bool, const Name&);

bool ApplyCommand(Inventory* self, const char* command, bool checkOnly, const Name& arg) {
    if (!command)
        return false;

    char* operation;
    bool success = false;
    char* buffer = Duplicate(command);
    operation = Tokenize(buffer, " ");
    if (operation) {
        if (CompareNames(operation, "Add") == 0) {
            char* item = Tokenize(0, " ");
            char* count = Tokenize(0, " ");
            if (item && count) {
                float amount = ParseFloat(count);
                Name key = {Intern(item)};
                RetainName(const_cast<Name*>(&arg));
                Name copy = arg;
                success = TryAddItem(self, key, amount, checkOnly, copy);
                ReleaseName(&copy);
                ReleaseName(&key);
            }
        } else if (CompareNames(operation, "Remove") == 0) {
            char* item = Tokenize(0, " ");
            char* count = Tokenize(0, " ");
            if (item && count) {
                float amount = ParseFloat(count);
                Name key = {Intern(item)};
                RemoveItem(self, key, amount);
                ReleaseName(&key);
                success = true;
            }
        }
    }
    Free(buffer);
    return success;
}
#endif

#ifdef RANGE_InventorySetPaint
struct InventoryNames {
    char unknown00[0x9C];
    Name update;
    char unknownA0[12];
    Name player;
    char unknownB0[12];
    Name paint;
};
extern InventoryNames inventoryNames;

void InventorySetPaint(Inventory* self, void* property, const float& value) {
    InventoryNames* names = &inventoryNames;
    if (value != ReadValue(property)) {
        World* registry = world;
        Handle handle = registry->player;
        EntityView* player = handle.id == 0 ? 0 : Resolve(registry, handle);
        EntityView* owner = self->owner;
        if (owner == player) {
            PlayerUpdate message;
            InitUpdate(&message);
            SetOperation(&message, names->update);
            SetPlayer(&message, names->player);
            SetAttribute(&message, names->paint);
            SetValue(&message, value);
            SendUpdate(&message);
            DestroyUpdate(&message, -1);
        }
        WriteValue(property, value);
    }
}
#endif
}
