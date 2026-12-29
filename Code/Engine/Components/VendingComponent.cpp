#include "Components/InventoryComponent.h"
#include "Entities/GeneralEntityView.h"
#include "Entities/EntityLookup.h"

struct Vending : ComponentProperties {};
struct VendingProperties {
    PropertyDescriptor* items;
    PropertyDescriptor* cost;
    PropertyDescriptor* quantity;
};
struct ItemProperties {
    PropertyDescriptor* unknown00[2];
    PropertyDescriptor* paths;
};
struct VendingSpawner : ComponentProperties {};
template<class T> struct VendingList {
    T* data;
    unsigned short count, capacity;
};

extern "C" {
extern VendingProperties properties;
extern ItemProperties itemProperties;
extern const unsigned emptyCost, emptyQuantity;
void AppendItem(VendingList<Name>*, unsigned short, const Name&);
void AppendNumber(VendingList<unsigned>*, unsigned short, const unsigned&);
unsigned VendingCount(Vending*);
void VendingItem(Name*, Vending*, unsigned);
unsigned VendingCost(Vending*, unsigned);
unsigned VendingQuantity(Vending*, unsigned);
VendingSpawner* GetVendingSpawner(EntityView*);
void CopyText(Name*, const Name&);
unsigned FindLast(Name*, char);
unsigned TextLength(Name*);
void Right(Name*, const Name&, unsigned);
void Left(Name*, const Name&, unsigned);
const char* GetText(Name*);
void DestroyText(Name*, int);

#ifdef RANGE_VendingListItems
void VendingListItems(Vending* self, VendingList<Name>* items, VendingList<unsigned>* costs,
                      VendingList<unsigned>* quantities) {
    unsigned count = VendingCount(self);
    for (unsigned i = 0; i < 12; ++i) {
        if (i < count) {
            Name item;
            VendingItem(&item, self, i);
            AppendItem(items, items->count, item);
            ReleaseName(&item);
            unsigned cost = VendingCost(self, i);
            AppendNumber(costs, costs->count, cost);
            unsigned quantity = VendingQuantity(self, i);
            AppendNumber(quantities, quantities->count, quantity);
        } else {
            Name empty = {Intern("")};
            AppendItem(items, items->count, empty);
            ReleaseName(&empty);
            AppendNumber(costs, costs->count, emptyCost);
            AppendNumber(quantities, quantities->count, emptyQuantity);
        }
    }
}
#endif

#ifdef RANGE_VendingCount
unsigned VendingCount(Vending* self) {
    unsigned count = 0;
    self->GetElementCount(&properties.items->fields[0], &count);
    return count;
}
#endif

#ifdef RANGE_VendingItem
void VendingItem(Name* out, Vending* self, unsigned index) {
    unsigned count;
    self->GetElementCount(&properties.items->fields[0], &count);
    if (index < count) {
        Name item = {Intern("")};
        unsigned id = 0;
        self->ReadUnsigned(&properties.items->fields[0], &id, index);
        VendingSpawner* source = GetVendingSpawner(self->owner);
        if (source) {
            source->ReadName(&itemProperties.paths->fields[0], &item, id);
            Name path, file, stem;
            CopyText(&path, item);
            unsigned separator = FindLast(&path, '/');
            if (separator == (unsigned)-1)
                separator = FindLast(&path, ']');
            Right(&file, path, TextLength(&path) - separator - 1);
            Left(&stem, file, FindLast(&file, '.'));
            const char* text = GetText(&stem);
            if (item.text != text) {
                Name previous = item;
                item.text = Intern(text);
                ReleaseName(&previous);
            }
            DestroyText(&stem, -1);
            DestroyText(&file, -1);
            DestroyText(&path, -1);
        }
        RetainName(&item);
        *out = item;
        ReleaseName(&item);
    } else {
        out->text = Intern("");
    }
}
#endif

#ifdef RANGE_VendingCost
unsigned VendingCost(Vending* self, unsigned index) {
    unsigned count;
    self->GetElementCount(&properties.items->fields[0], &count);
    unsigned cost = 0;
    if (index < count)
        self->ReadUnsigned(&properties.cost->fields[0], &cost, index);
    return cost;
}
#endif

#ifdef RANGE_VendingQuantity
unsigned VendingQuantity(Vending* self, unsigned index) {
    unsigned count;
    self->GetElementCount(&properties.items->fields[0], &count);
    unsigned quantity = 0;
    if (index < count)
        self->ReadUnsigned(&properties.quantity->fields[0], &quantity, index);
    return quantity;
}
#endif

inline void ClearRegistrationName(Name& name) {
    if (name.text) {
        Name previous = name;
        name.text = Intern(0);
        ReleaseName(&previous);
    }
}

#ifdef RANGE_VendingRelease
struct RegisteredProperty {
    virtual void Destroy(int) = 0;
    Name fields[4];
};
struct VendingRegistration {
    char unknown00[0xD38];
    RegisteredProperty* properties[3];
    char unknownD44[16];
    Name first;
    char unknownD58[12];
    Name second;
    char unknownD68[12];
    Name third;
};
extern VendingRegistration registration;
void ResetPropertyName(Name*, int);
void VendingRelease() {
    VendingRegistration& table = registration;
    RegisteredProperty* property;
    RegisteredProperty** cursor = table.properties;
    for (int i = 0; i < 3; ++i, ++cursor) {
        property = *cursor;
        ResetPropertyName(&property->fields[0], 0);
        ResetPropertyName(&property->fields[1], 0);
        ResetPropertyName(&property->fields[2], 0);
        ResetPropertyName(&property->fields[3], 0);
        if (property)
            property->Destroy(1);
    }
    ClearRegistrationName(table.first);
    ClearRegistrationName(table.second);
    ClearRegistrationName(table.third);
}
#endif

#ifdef RANGE_BuyVendingItem
float ItemCount(Inventory*, const Name&);
void SpawnVendingItem(VendingSpawner*, unsigned, EntityView*);
extern const char failureSounds[];
void PlaySound(const char*, EntityView*, int, int);
bool BuyVendingItem(Vending* self, unsigned index) {
    unsigned count;
    self->GetElementCount(&properties.items->fields[0], &count);
    World* manager = world;
    Handle player = manager->player;
    EntityView* buyer = player.id == 0 ? 0 : Resolve(manager, player);
    if (index < count) {
        unsigned item;
        self->ReadUnsigned(&properties.items->fields[0], &item, index);
        Inventory* inventory = GetInventory(buyer);
        if (inventory) {
            float tickets = ItemCount(inventory, inventoryProperties.tickets->fields[0]);
            unsigned cost = VendingCost(self, index);
            unsigned quantity = VendingQuantity(self, index);
            if (static_cast<float>(cost) <= tickets && quantity) {
                self->WriteUnsigned(&properties.quantity->fields[0], quantity - 1, index);
                SetItemCount(inventory, inventoryProperties.tickets->fields[0], tickets - static_cast<float>(cost));
                VendingSpawner* spawner = GetVendingSpawner(self->owner);
                if (spawner)
                    SpawnVendingItem(spawner, item, buyer);
            } else {
                PlaySound(failureSounds, buyer, 0, 0);
                return false;
            }
        }
    } else {
        PlaySound(failureSounds + 0x2E, buyer, 0, 0);
        return false;
    }
    return true;
}
#endif
}
