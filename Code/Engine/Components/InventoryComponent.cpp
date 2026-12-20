#include "Components/InventoryComponent.h"
#include "Entities/GeneralEntityView.h"
#include "Entities/EntityLookup.h"
#include "Scripting/ScriptArgs.h"

extern "C" {
extern const float zero, one;
extern Name noPowerup;
extern void* powerupTemplates[4];
void SpawnPowerup(World*, EntityView*, void*, void*, int, int, int);
int FindSketchIndex(Inventory*, const Name&);
int FixedString_Length(const Name*);
int ComparePrefix(const char*, const char*, int);
void CopyText(Name*, const Name&);
void AppendText(Name*, const Name&, const char*);
const char* GetText(const Name*);
void DestroyText(Name*, int);

#ifdef RANGE_SketchIndex
int FindSketchIndex(Inventory* inventory, const Name& sketch) {
    unsigned count;
    Name property = {emptyName};
    Name current;
    const char* text = inventoryProperties.sketch->fields[0].text;
    if (property.text != text) {
        Name copy = {text};
        RetainName(&copy);
        ReleaseName(&property);
        property = copy;
    }
    inventory->GetElementCount(&property, &count);
    for (int i = 0; i < count; ++i) {
        current.text = emptyName;
        if ((unsigned char)inventory->ReadName(&property, &current, i) && current.text == sketch.text) {
            ReleaseName(&current);
            ReleaseName(&property);
            return i;
        }
        ReleaseName(&current);
    }
    ReleaseName(&property);
    return -1;
}
#endif

inline bool FindMaximum(Inventory* inventory, const Name& item, float& maximum) {
    maximum = zero;
    Name property, full, base;
    CopyText(&base, item);
    AppendText(&full, base, "Max");
    property.text = Intern(GetText(&full));
    bool found = (unsigned char)inventory->ReadFloat(&property, &maximum, 0) != 0;
    ReleaseName(&property);
    DestroyText(&full, -1);
    DestroyText(&base, -1);
    return found;
}

struct InventoryEvent {
    unsigned short type;
    unsigned instigator, activator;
    const void* dispatch;
};
struct ItemEvent : InventoryEvent {
    Name item;
    float previous, current;
};
struct TicketEvent : InventoryEvent {
    float current, previous;
    bool added;
};

extern const char itemTable[], ticketTable[];
extern void* directory;
extern void* ui;
void SendEvent(void*, InventoryEvent*, int);
void ReleaseEvent(InventoryEvent*, int);
void DestroyName(Name*, int);
void CallMovie(void*, const char*, const char*, const char*);
const Name& ActivePowerup(Inventory*);
__declspec(noinline) ItemEvent* InitItemEvent(ItemEvent*, const Handle&, const Handle&, Name&, float, float);

#ifdef RANGE_InitItemEvent
ItemEvent* InitItemEvent(ItemEvent* event, const Handle& owner, const Handle& other,
                         Name& item, float previous, float current) {
    event->type = 172;
    event->instigator = owner.id;
    event->activator = other.id;
    event->dispatch = itemTable;
    RetainName(&item);
    event->item = item;
    event->previous = previous;
    event->current = current;
    return event;
}
#endif

// REL 0x344324. The temporary name and handles occupy different stack slots.
#ifdef DRAFT_InventoryRemove
void RemoveItem(Inventory* inventory, const Name& item, float amount) {
    float previous;
    inventory->ReadFloat(&item, &previous, 0);
    float remaining = previous - amount;
    float current = zero > remaining ? zero : remaining;
    inventory->WriteFloat(&item, current, 0);
    if (current != previous) {
        if (!CompareNames(item.text, inventoryProperties.tickets->fields[0].text)) {
            TicketEvent ticket;
            ticket.type = 0x8011;
            ticket.instigator = 0;
            ticket.activator = 0;
            ticket.dispatch = ticketTable;
            ticket.current = current;
            ticket.previous = previous;
            ticket.added = false;
            SendEvent(directory, &ticket, 0);
        }
        ItemEvent event;
        RetainName(const_cast<Name*>(&item));
        Name copy = item;
        InitItemEvent(&event, HandleFor(inventory->owner), Handle(), copy, previous, current);
        ReleaseName(&copy);
        SendEvent(directory, &event, 0);
        ItemEvent* cleanup = &event;
        DestroyName(&cleanup->item, -1);
        ReleaseEvent(cleanup, 0);
    }
    CallMovie(ui, "UpdateVariable", "POWERUP", ActivePowerup(inventory).text);
}
#endif

// REL 0x344518. The event table and format string still use different registers.
#ifdef DRAFT_ConsumeSketch
struct SketchUsedEvent : InventoryEvent { Name* key; };
extern const char sketchTable[], nameFormat[];
void AppendItemName(FormatBuffer*, const Name&);
void AppendMessage(FormatBuffer*, FormatBuffer*);
bool MessageFailed(FormatBuffer*);

inline Message& AddItemName(Message& message, const Name& name) {
    if (message.full) return message;
    char text[512];
    FormatBuffer part;
    InitMessage(&part, text, sizeof(text), nameFormat);
    AppendItemName(&part, name);
    if (!message.full) AppendMessage(&message, &part);
    if (MessageFailed(&part)) message.failed = true;
    ReleaseMessage(&part, -1);
    return message;
}

void ConsumeSketch(Inventory* inventory, const Name& sketch, const Name& variant) {
    int index = FindSketchIndex(inventory, sketch);
    int count = 0;
    inventory->ReadInt(&inventoryProperties.sketchCount->fields[0], &count, index);
    --count;
    inventory->WriteInt(&inventoryProperties.sketchCount->fields[0], count, index);
    if (count == 0) {
        SketchUsedEvent event;
        event.dispatch = sketchTable;
        event.instigator = 0;
        event.activator = 0;
        event.key = 0;
        event.type = 0x8018;
        Message message;
        InitMessage(&message, message.text, sizeof(message.text), "%1%:%2%");
        Message& first = AddItemName(message, sketch);
        Message& complete = AddItemName(first, variant);
        Name key = {Intern(GetMessage(&complete))};
        ReleaseMessage(&message, 0);
        event.key = &key;
        SendEvent(directory, &event, 0);
        ReleaseName(&key);
    }
}
#endif

#ifdef RANGE_InventorySetCount
void SetItemCount(Inventory* inventory, const Name& item, float amount) {
    float sketchLimit, maximum, previous;
    Name* key;
    unsigned slot;
    int length = FixedString_Length(&inventoryProperties.sketch->fields[0]);
    if (!ComparePrefix(item.text, inventoryProperties.sketch->fields[0].text, length)) {
        int index = FindSketchIndex(inventory, item);
        if (index < 0) return;
        slot = index;
        sketchLimit = zero;
        key = &inventoryProperties.sketchMax->fields[0];
        RetainName(key);
        Name maxName = *key;
        inventory->ReadFloat(&maxName, &sketchLimit, slot);
        ReleaseName(&maxName);
        if (amount > sketchLimit) amount = sketchLimit;
        key = &inventoryProperties.sketchCount->fields[0];
        RetainName(key);
        Name countName = *key;
        inventory->WriteInt(&countName, (int)amount, slot);
        ReleaseName(&countName);
        return;
    }

    maximum = zero;
    Name base, full, property;
    CopyText(&base, item);
    AppendText(&full, base, "Max");
    property.text = Intern(GetText(&full));
    bool found = (unsigned char)inventory->ReadFloat(&property, &maximum, 0) != 0;
    ReleaseName(&property);
    DestroyText(&full, -1);
    DestroyText(&base, -1);
    if (found && amount > maximum)
        amount = maximum;
    else if (amount < zero)
        amount = zero;
    if (item.text == inventoryProperties.tickets->fields[0].text)
        inventory->ReadFloat(&item, &previous, 0);
    inventory->WriteFloat(&item, amount, 0);
}
#endif

#ifdef RANGE_InventoryQueries
bool HasItem(Inventory* inventory, const Name& item, float requested) {
    float amount;
    inventory->ReadFloat(&item, &amount, 0);
    return amount >= requested;
}

bool ReadMaximum(Inventory* inventory, const Name& item, float& maximum) {
    return FindMaximum(inventory, item, maximum);
}

float ItemCount(Inventory* inventory, const Name& item) {
    float amount;
    inventory->ReadFloat(&item, &amount, 0);
    return amount;
}

int CountSketches(Inventory* inventory, const Name& sketch) {
    int index = FindSketchIndex(inventory, sketch);
    int amount = 0;
    inventory->ReadInt(&inventoryProperties.sketchCount->fields[0], &amount, index);
    return amount;
}
#endif

#ifdef RANGE_InventoryPowerups
bool IsPowerup(Inventory*, const Name& item) {
    if (!CompareNames(item.text, inventoryProperties.powerups[BigBall]->fields[0].text)
        || !CompareNames(item.text, inventoryProperties.powerups[SuperSaturated]->fields[0].text)
        || !CompareNames(item.text, inventoryProperties.powerups[ThinnerShockwave]->fields[0].text)
        || !CompareNames(item.text, inventoryProperties.powerups[LongRange]->fields[0].text)) return true;
    return false;
}

const Name& ActivePowerup(Inventory* inventory) {
    float bigBall, superSaturated, thinnerShockwave, longRange;
    inventory->ReadFloat(&inventoryProperties.powerups[BigBall]->fields[0], &bigBall, 0);
    inventory->ReadFloat(&inventoryProperties.powerups[SuperSaturated]->fields[0], &superSaturated, 0);
    inventory->ReadFloat(&inventoryProperties.powerups[ThinnerShockwave]->fields[0], &thinnerShockwave, 0);
    inventory->ReadFloat(&inventoryProperties.powerups[LongRange]->fields[0], &longRange, 0);
    if (bigBall >= one) return inventoryProperties.powerups[BigBall]->fields[0];
    if (superSaturated >= one) return inventoryProperties.powerups[SuperSaturated]->fields[0];
    if (thinnerShockwave >= one) return inventoryProperties.powerups[ThinnerShockwave]->fields[0];
    if (longRange >= one) return inventoryProperties.powerups[LongRange]->fields[0];
    return noPowerup;
}
#endif

#ifdef RANGE_UsePowerup
void UsePowerup(Inventory* inventory, void* context) {
    float bigBall, superSaturated, thinnerShockwave, longRange;
    inventory->ReadFloat(&inventoryProperties.powerups[BigBall]->fields[0], &bigBall, 0);
    inventory->ReadFloat(&inventoryProperties.powerups[SuperSaturated]->fields[0], &superSaturated, 0);
    inventory->ReadFloat(&inventoryProperties.powerups[ThinnerShockwave]->fields[0], &thinnerShockwave, 0);
    inventory->ReadFloat(&inventoryProperties.powerups[LongRange]->fields[0], &longRange, 0);
    if (bigBall >= one) {
        inventory->WriteFloat(&inventoryProperties.powerups[BigBall]->fields[0], zero, 0);
        void* prefab = powerupTemplates[BigBall];
        SpawnPowerup(world, inventory->owner, prefab, context, 0, 1, 0);
        return;
    }
    if (superSaturated >= one) {
        inventory->WriteFloat(&inventoryProperties.powerups[SuperSaturated]->fields[0], zero, 0);
        void* prefab = powerupTemplates[SuperSaturated];
        SpawnPowerup(world, inventory->owner, prefab, context, 0, 1, 0);
        return;
    }
    if (thinnerShockwave >= one) {
        inventory->WriteFloat(&inventoryProperties.powerups[ThinnerShockwave]->fields[0], zero, 0);
        void* prefab = powerupTemplates[ThinnerShockwave];
        SpawnPowerup(world, inventory->owner, prefab, context, 0, 1, 0);
        return;
    }
    if (longRange >= one) {
        inventory->WriteFloat(&inventoryProperties.powerups[LongRange]->fields[0], zero, 0);
        void* prefab = powerupTemplates[LongRange];
        SpawnPowerup(world, inventory->owner, prefab, context, 0, 1, 0);
        return;
    }
}
#endif

#ifdef RANGE_InventoryRefill
void RefillPaint(Inventory* inventory) {
    float maximum = zero;
    inventory->ReadFloat(&inventoryProperties.paint.maximum->fields[0], &maximum, 0);
    inventory->WriteFloat(&inventoryProperties.paint.amount->fields[0], maximum, 0);
}

void RefillThinner(Inventory* inventory) {
    float maximum = zero;
    inventory->ReadFloat(&inventoryProperties.thinner.maximum->fields[0], &maximum, 0);
    inventory->WriteFloat(&inventoryProperties.thinner.amount->fields[0], maximum, 0);
}

int GetMaxTickets(Inventory* inventory) {
    float amount;
    inventory->ReadFloat(&inventoryProperties.ticketMax->fields[0], &amount, 0);
    return (int)amount;
}
#endif

#ifdef RANGE_TicketCount
int ReadTickets(Inventory* inventory) {
    float amount;
    inventory->ReadFloat(&inventoryProperties.tickets->fields[0], &amount, 0);
    return (int)amount;
}
void ResetTickets(Inventory* inventory) {
    SetItemCount(inventory, inventoryProperties.tickets->fields[0], zero);
}
#endif
}
