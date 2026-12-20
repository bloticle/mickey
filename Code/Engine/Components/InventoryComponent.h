#pragma once
#include "Components/ComponentProperties.h"

struct Inventory : ComponentProperties {};
struct AmmoProperties {
    PropertyDescriptor* amount;
    PropertyDescriptor* maximum;
    PropertyDescriptor* segmentAmount;
};
struct InventoryProperties {
    AmmoProperties paint, thinner;
    PropertyDescriptor* tickets;
};
extern "C" {
extern InventoryProperties inventoryProperties;
Inventory* GetInventory(EntityView*);
void AddItem(Inventory*, const Name&, float, int, const Name&);
void RemoveItem(Inventory*, const Name&, float);
void SetItemCount(Inventory*, const Name&, float);
bool HasItem(Inventory*, const Name&, float);
int GetMaxTickets(Inventory*);
}
