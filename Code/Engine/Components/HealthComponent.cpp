// Health state and player lookup. The gameplay meaning of the state byte
// is still uncertain. It can override the usual health and property checks.
#include "HealthComponent.h"

struct StateRegistry { unsigned char reserved[0x68]; unsigned handle; };
extern "C" {
extern StateRegistry* registryInstance;
void* Resolve(StateRegistry*, unsigned*);
Health* FindHealth(void*);
extern QueryRegistry propertyRegistry;
extern const float threshold;
const bool& ReadOverride(Health*);
const int& ReadCount(Health*);

#ifdef RANGE_HealthState
__declspec(noinline) int ReadState(Health* self) {
    return self->state;
}

__declspec(noinline) void WriteState(Health* self, int value) {
    self->state = value;
}

int GetPlayerHealthState() {
    int result = 0;
    StateRegistry* registry = registryInstance;
    unsigned handle = registry->handle;
    void* entry = handle == 0 ? 0 : Resolve(registry, &handle);
    Health* state = FindHealth(entry);
    if (state)
        result = ReadState(state);
    return result;
}
#else
int ReadState(Health*);
void WriteState(Health*, int);
#endif

#ifdef RANGE_PlayerHealthState
// Changing the state returns its old value so a caller can restore it.

int ExchangePlayerHealthState(int value) {
    int previous = 0;
    StateRegistry* registry = registryInstance;
    unsigned handle = registry->handle;
    void* entry;
    if (handle == 0) entry = 0;
    else entry = Resolve(registry, &handle);
    Health* state = FindHealth(entry);
    if (state) {
        previous = ReadState(state);
        WriteState(state, value);
    }
    return previous;
}
#endif

#ifdef RANGE_HealthRules
int HasOverrideOrCount(Health* self) {
    int result = 0;
    if (ReadOverride(self) || ReadCount(self) > 0)
        result = 1;
    return result;
}

int IsFlagTwoClear(const Health* self) {
    unsigned bit = self->flags & 2;
    return static_cast<unsigned>(__cntlzw(bit)) >> 5;
}
#endif

#ifdef RANGE_HealthQuery
int CheckHealth(Health* self, int force) {
    if (!force && ReadState(self))
        return 1;
    unsigned char result = 0;
    self->query(propertyRegistry.descriptor + 4, &result, 0);
    return self->health > threshold || result;
}
#endif

#ifdef RANGE_HealthValue
void SetHealthValue(Health* self, float value) {
    self->health = value;
}
#endif
}

// The damage accumulator is still unmatched. The player notification uses the same owner.
#if defined(DRAFT_HealthDamage) || defined(RANGE_HealthNotification)
// REL .text 0x324C28..0x324F04. Damage type names remain provisional.
struct DamageSource {
    char unknown00[0x4C];
    int* types;
    unsigned short count;
    unsigned short capacity;
    float* amounts;
    unsigned unknown58;
    float* secondary;

    int Find(int type) const {
        for (unsigned short i = 0; i < count; ++i)
            if (types[i] == type)
                return i;
        return -1;
    }

    float Amount(int type) const {
        int index = Find(type);
        return index == -1 ? threshold : amounts[(unsigned short)index];
    }

    float SecondaryAmount(int type) const {
        int index = Find(type);
        return index == -1 ? threshold : secondary[(unsigned short)index];
    }
};

struct EntityInterface { char unknown; };
struct EntityBase { char unknown[8]; };
struct Owner : EntityBase, EntityInterface {};
struct HealthOwner { char unknown00[0x1C]; Owner* owner; };
struct Controller;
struct Name { const char* text; };
// The message constructor at 0x20D8A8 constructs four 16-byte fields.
struct UpdateField { unsigned unknown[4]; };
struct PlayerUpdate { UpdateField fields[4]; };

extern "C" {
extern unsigned char enabledDamageTypes[];
extern const char healthStrings[];
int CheckHealth(Health*, int);
Controller* GetController(EntityInterface*);
int GetMotionState(Controller*);
double RoundDamage(double);

#ifdef DRAFT_HealthDamage
int AccumulateDamage(HealthOwner* self, const DamageSource* source, int& total) {
    int extra = 0;
    total = 0;
    if (CheckHealth(reinterpret_cast<Health*>(self), 0))
        return 0;

    float minimum = threshold;
    for (int i = 0; i < source->count; ++i) {
        int type = source->types[(unsigned short)i];
        if (type == 4) {
            Controller* controller = GetController(self->owner);
            if (controller && GetMotionState(controller))
                continue;
        }
        if (!enabledDamageTypes[type])
            continue;

        // The original looks up the first occurrence for both values.
        // Repeated type IDs therefore reuse the first entry in each array.
        float amount = source->Amount(type);
        total += static_cast<int>(static_cast<float>(RoundDamage(amount)));
        float secondary = source->SecondaryAmount(type);
        if (secondary > minimum)
            extra += static_cast<int>(static_cast<float>(RoundDamage(secondary)));
    }
    return extra;
}

#endif

const char* Intern(const char*);
void Release(Name*);
void InitUpdate(PlayerUpdate*);
void SetOperation(PlayerUpdate*, const Name&);
void SetPlayer(PlayerUpdate*, const Name&);
void SetAttribute(PlayerUpdate*, const Name&);
void SetValue(PlayerUpdate*, int);
void SendUpdate(PlayerUpdate*);
void DestroyUpdate(PlayerUpdate*, int);

void NotifyPlayerHealth(HealthOwner* self, int value) {
    StateRegistry* registry = registryInstance;
    unsigned handle = registry->handle;
    void* player = handle == 0 ? 0 : Resolve(registry, &handle);
    EntityInterface* owner = self->owner;
    if (owner != player)
        return;

    PlayerUpdate message;
    InitUpdate(&message);
    Name operation = {Intern(healthStrings + 0x6673)}; // UPDATE
    SetOperation(&message, operation);
    Release(&operation);
    Name recipient = {Intern(healthStrings + 0x667A)}; // Player01
    SetPlayer(&message, recipient);
    Release(&recipient);
    Name attribute = {Intern(healthStrings + 0x66D1)}; // Health
    SetAttribute(&message, attribute);
    Release(&attribute);
    SetValue(&message, value);
    SendUpdate(&message);
    DestroyUpdate(&message, -1);
}

struct HealthRecord { char unknown[0x80]; unsigned value; };
void ReadHealthRecord(unsigned* out, const HealthRecord* record) {
    *out = record->value;
}
}
#endif
