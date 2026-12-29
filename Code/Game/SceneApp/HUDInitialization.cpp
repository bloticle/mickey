#include "Components/InventoryComponent.h"
#include "Components/HealthComponent.h"
#include "Entities/EntityLookup.h"
#include "Scripting/PlayerUpdate.h"

struct HUD {
    char unknown00[0x18];
    bool initialized;
};
extern "C" {
int strcmp(const char*, const char*);
Health* GetHealth(EntityView*);
extern PropertyDescriptor* healthFields[];
void SetNumber(PlayerUpdate*, int);

inline void StartUpdate(PlayerUpdate& update) {
    InitUpdate(&update);
    Name operation = {Intern("UPDATE")};
    SetOperation(&update, operation);
    ReleaseName(&operation);
}
inline void SetUpdateTarget(PlayerUpdate& update) {
    Name player = {Intern("Player01")};
    SetPlayer(&update, player);
    ReleaseName(&player);
}

inline void Field(PlayerUpdate& update, const char* text) {
    Name key = {Intern(text)};
    SetAttribute(&update, key);
    ReleaseName(&key);
}

inline EntityView* PlayerEntity() {
    Handle player = world->player;
    return ResolveEntity(player);
}

#ifdef RANGE_SceneUIInitializeHUD
void InitializeHUD(HUD* self, const char* command) {
    if (strcmp(command, "HUD_INITIALIZED") != 0) return;
    self->initialized = true;
    EntityView* entity = PlayerEntity();
    if (!entity) return;

    Health* health = GetHealth(entity);
    if (health) {
        int lives, maxHealth, current;
        PlayerUpdate update;
        health->ReadInt(&healthFields[3]->fields[0], &lives, 0);
        StartUpdate(update);
        SetUpdateTarget(update);
        Field(update, "Lives");
        SetNumber(&update, lives);
        SendUpdate(&update);
        health->ReadInt(&healthFields[1]->fields[0], &maxHealth, 0);
        Field(update, "MaxHealth");
        SetNumber(&update, maxHealth);
        SendUpdate(&update);
        health->ReadInt(&healthFields[0]->fields[0], &current, 0);
        Field(update, "Health");
        SetNumber(&update, current);
        SendUpdate(&update);
        DestroyUpdate(&update, -1);
    }

    Inventory* inventory = GetInventory(entity);
    if (inventory) {
        float maxPaint, paint, maxThinner, thinner, tickets;
        PlayerUpdate update;
        inventory->ReadFloat(&inventoryProperties.paint.maximum->fields[0], &maxPaint, 0);
        StartUpdate(update);
        SetUpdateTarget(update);
        Field(update, "PaintMax");
        SetValue(&update, maxPaint);
        SendUpdate(&update);
        inventory->ReadFloat(&inventoryProperties.paint.amount->fields[0], &paint, 0);
        Field(update, "Paint");
        SetValue(&update, paint);
        SendUpdate(&update);
        inventory->ReadFloat(&inventoryProperties.thinner.maximum->fields[0], &maxThinner, 0);
        Field(update, "ThinnerMax");
        SetValue(&update, maxThinner);
        SendUpdate(&update);
        inventory->ReadFloat(&inventoryProperties.thinner.amount->fields[0], &thinner, 0);
        Field(update, "Thinner");
        SetValue(&update, thinner);
        SendUpdate(&update);
        inventory->ReadFloat(&inventoryProperties.tickets->fields[0], &tickets, 0);
        Field(update, "ETicket");
        SetValue(&update, tickets);
        SendUpdate(&update);
        DestroyUpdate(&update, -1);
    }
}
#endif
}
