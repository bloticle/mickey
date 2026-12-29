#include "Components/AmmoRechargeComponent.h"
#include "Components/InventoryComponent.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/EventArgs.h"

struct AmmoSettings {
    char unknown[0x18];
    int paintOnly;
};
struct Ammo : ComponentProperties {
    char unknown2C[5];
    bool unlimited;
    float delay[2];
    AmmoSettings* settings;
};
struct RechargeProperties {
    char unknown[0x20];
    PropertyDescriptor* wait[2];
    PropertyDescriptor* penaltyAmount[2];
    PropertyDescriptor* penaltyWait[2];
};

extern "C" {
extern RechargeProperties recharge;
extern const float zero, negativeOne;
float ItemCount(Inventory*, const Name&);
bool ReadMaximum(Inventory*, const Name&, float&);

extern const float fullAmmo;
extern const wchar_t drySound[];
void PlaySound(const wchar_t*, EntityView*, int, int);
void* GetCamera(EntityView*);

#ifdef RANGE_AmmoSpend
bool SpendAmmo(Ammo* ammo, int type, float cost, bool checkOnly) {
    if (ammo->settings->paintOnly) type = Paint;
    if (ReadAmmo(ammo, type) >= cost) {
        if (!checkOnly) AddAmmo(ammo, type, negativeOne * cost);
        return true;
    }
    bool hasCamera = GetCamera(ammo->owner) != 0;
    if (hasCamera)
        PlaySound(drySound, ammo->owner, 0, 0);
    return false;
}
#endif

// The Wii loads the unlimited flag before saving r31. The current compiler
// schedules the load two instructions later. Keep this out of the link.
#ifdef DRAFT_AmmoRead
float ReadAmmo(Ammo* ammo, int type) {
    bool unlimited = ammo->unlimited;
    if (unlimited) return fullAmmo;
    if (ammo->settings->paintOnly) type = Paint;
    Inventory* inventory = GetInventory(ammo->owner);
    if (inventory) {
        if (type == Paint)
            return ItemCount(inventory, inventoryProperties.paint.amount->fields[0]);
        return ItemCount(inventory, inventoryProperties.thinner.amount->fields[0]);
    }
    return zero;
}
#endif

#ifdef RANGE_AmmoAdjustment
float AddAmmo(Ammo* ammo, int type, float amount) {
    if (ammo->settings->paintOnly) type = Paint;
    Inventory* inventory = GetInventory(ammo->owner);
    if (!inventory) return zero;

    float penaltyAmount, penaltyWait, wait;
    Name item = {emptyName};
    if (type == Paint) {
        ammo->ReadFloat(&recharge.wait[Paint]->fields[0], &wait, 0);
        ammo->ReadFloat(&recharge.penaltyAmount[Paint]->fields[0], &penaltyAmount, 0);
        ammo->ReadFloat(&recharge.penaltyWait[Paint]->fields[0], &penaltyWait, 0);
        CopyInternedName(&item, inventoryProperties.paint.amount->fields[0]);
    } else {
        ammo->ReadFloat(&recharge.wait[Thinner]->fields[0], &wait, 0);
        ammo->ReadFloat(&recharge.penaltyAmount[Thinner]->fields[0], &penaltyAmount, 0);
        ammo->ReadFloat(&recharge.penaltyWait[Thinner]->fields[0], &penaltyWait, 0);
        CopyInternedName(&item, inventoryProperties.thinner.amount->fields[0]);
    }

    float maximum = zero;
    bool limited = ReadMaximum(inventory, item, maximum);
    float current = ItemCount(inventory, item);
    float result = zero;
    if (amount > result) {
        result = maximum;
        float room = maximum - current;
        if (!limited || amount < room) result = current + amount;
        else amount = room;
    } else {
        if (negativeOne * amount < current) {
            result = current + amount;
        } else {
            // Exhaustion returns negative zero even if some ammo remained.
            result = zero;
            amount = negativeOne * result;
        }
        if (result < penaltyAmount) ammo->delay[type] = penaltyWait;
        else ammo->delay[type] = wait;
    }
    SetItemCount(inventory, item, result);
    ReleaseName(&item);
    return amount;
}

inline int FindCost(const Stimulus* stimulus, int type) {
    int id = type;
    return stimulus->FindType(id);
}

inline float EffectiveAmount(const Stimulus* stimulus, int type) {
    int index = FindCost(stimulus, type);
    return index == -1 ? zero : stimulus->effectiveAmounts[(unsigned short)index];
}

void ApplyAmmoCosts(Ammo* ammo, const Stimulus* stimulus) {
    if (FindCost(stimulus, 13) != -1)
        SpendAmmo(ammo, Paint, EffectiveAmount(stimulus, 13), false);
    if (FindCost(stimulus, 12) != -1)
        SpendAmmo(ammo, Thinner, EffectiveAmount(stimulus, 12), false);
}
#endif
}
