#pragma once
#include "Components/ComponentProperties.h"

struct Inventory : ComponentProperties {};
struct AmmoProperties {
    PropertyDescriptor* amount;
    PropertyDescriptor* maximum;
    PropertyDescriptor* segmentAmount;
};
enum PowerupSlot { BigBall, SuperSaturated, ThinnerShockwave, LongRange };
struct InventoryProperties {
    AmmoProperties paint, thinner;
    PropertyDescriptor* tickets;
    PropertyDescriptor* ticketMax;
    PropertyDescriptor* powerups[4];
    PropertyDescriptor* sketch;
    PropertyDescriptor* sketchCount;
    PropertyDescriptor* sketchMax;
    PropertyDescriptor* invisibleAmmo;
    PropertyDescriptor* indelibleAmmo;
};
extern "C" {
extern InventoryProperties inventoryProperties;
Inventory* GetInventory(EntityView*);
void AddItem(Inventory*, const Name&, float, int, const Name&);
void RemoveItem(Inventory*, const Name&, float);
void SetItemCount(Inventory*, const Name&, float);
bool HasItem(Inventory*, const Name&, float);
int GetMaxTickets(Inventory*);
int ReadTickets(Inventory*);
void ResetTickets(Inventory*);
int CountSketches(Inventory*, const Name&);
}
