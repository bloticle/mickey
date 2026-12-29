#include "Entities/EntityLookup.h"
#include "Scripting/ScriptContext.h"
#include "Components/HealthComponent.h"
#include "Entities/GeneralEntityView.h"

struct HealthUpdate : Unresolved<0x2EC, 0x2F4, PropertyWriter> {
    virtual bool SkipUpdate() const = 0;
};
struct HealthActions : Unresolved<0x2F8, 0x334, HealthUpdate> {
    virtual void CheckHealth() = 0;
};
struct HealthProperties {
    PropertyDescriptor* current;
    PropertyDescriptor* maximum;
};
struct HealthSounds {
    wchar_t dry[18];
    wchar_t extraLife[23];
    wchar_t lostLife[24];
    wchar_t extraHealth[25];
    wchar_t nearDeath[20];
    wchar_t healthPip[27];
} __attribute__((aligned(4)));

extern "C" {
extern HealthProperties propertyRegistry;
extern HealthSounds healthSounds;
void* GetCamera(EntityView*);
void* GetSkeleton(EntityView*);
void SetInt(void*, int, int);
void PlaySound(const wchar_t*, EntityView*, int, int);
const int& ReadCount(Health*);
void SetHealth(Health*, const int&);
bool ValidateHealthUpdate(Health*, int, const char*);

#ifdef RANGE_HealthStep
void StepHealth(Health* self) {
    HealthActions* actions = reinterpret_cast<HealthActions*>(self);
    if (!actions->SkipUpdate()) {
        actions->CheckHealth();
        int value = 0;
        self->ReadInt(&propertyRegistry.current->fields[0], &value, 0);
        void* skeleton = GetSkeleton(self->owner);
        if (skeleton) SetInt(skeleton, 0x26, value);
    }
}
#endif

#ifdef RANGE_HealthValidation
bool ValidateHealthUpdate(Health* self, int amount, const char*) {
    if (reinterpret_cast<HealthActions*>(self)->SkipUpdate()) return false;
    if (amount < 0) return false;
    return amount != 0;
}
#endif

#ifdef RANGE_HealthGain
bool GainHealth(Health* self, int amount, bool checkOnly) {
    if (!ValidateHealthUpdate(self, amount, "GainHealth")) return false;
    int maximum = 0;
    int current = ReadCount(self);
    self->ReadInt(&propertyRegistry.maximum->fields[0], &maximum, 0);
    int value = current + amount < maximum ? current + amount : maximum;
    if (value > current) {
        if (!checkOnly) {
            SetHealth(self, value);
            bool player = GetCamera(self->owner) != 0;
            if (player) PlaySound(healthSounds.extraHealth, self->owner, 0, 0);
        }
        return true;
    }
    return false;
}
#endif

extern bool enabledDamageTypes[];

#ifdef RANGE_HealthInit
struct HealthListener { virtual void OnMessage() = 0; };
struct HealthController : ComponentProperties, HealthListener {
    char unknown30[0x18];
    char tracking[1];
};
struct Setting { char unknown00[0x18]; int value; };
extern void* settings;
extern bool infiniteLives;
extern const float lower, upper;
Setting* GetSetting(void*, const char*, const char*, float, float);
void InitComponent(HealthController*, EntityView*, void*, void*);
void InitTracking(char*, EntityView*);
void RegisterEvent(EntityDirectory*, ScriptEvent*, HealthListener*);
void InitializeHealth(HealthController* self, EntityView* entity, void* errors, void* assets) {
    InitComponent(self, entity, errors, assets);
    InitTracking(self->tracking, self->owner);
    enabledDamageTypes[0] = true;
    enabledDamageTypes[1] = true;
    enabledDamageTypes[2] = true;
    enabledDamageTypes[3] = false;
    enabledDamageTypes[4] = true;
    enabledDamageTypes[5] = true;
    enabledDamageTypes[6] = true;
    enabledDamageTypes[7] = false;
    enabledDamageTypes[8] = true;
    enabledDamageTypes[9] = false;
    enabledDamageTypes[10] = false;
    enabledDamageTypes[11] = false;
    enabledDamageTypes[12] = false;
    enabledDamageTypes[13] = false;
    enabledDamageTypes[14] = true;
    ScriptEvent event;
    event.dispatch = eventTable;
    event.instigator = 0;
    event.activator = 0;
    event.type = 0xF;
    Handle instigator = HandleFor(self->owner);
    event.instigator = instigator.id;
    RegisterEvent(directory, &event, self);
    event.type = 0x2F;
    RegisterEvent(directory, &event, self);
    event.type = 0x30;
    RegisterEvent(directory, &event, self);
    event.type = 0x33;
    RegisterEvent(directory, &event, self);
    event.type = 9;
    RegisterEvent(directory, &event, self);
    infiniteLives = GetSetting(settings, "InfiniteLives", "false", lower, upper)->value != 0;
}
#endif

}
