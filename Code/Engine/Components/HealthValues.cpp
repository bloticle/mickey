#include "Components/HealthComponent.h"
#include "Entities/GeneralEntityView.h"
#include "Scripting/ScriptContext.h"

#include "Scripting/PlayerUpdate.h"

struct HealthValue { unsigned unknown; int value; };
struct HealthTotals : ComponentProperties {
    char unknown2C[8];
    HealthValue current;
};
extern "C" {
extern PropertyDescriptor* healthProperties[];
extern void* achievementManager;
const int& ReadValue(const void*);
void WriteValue(void*, const int&);
void HealthChanged(HealthTotals*, int);
void SetAction(PlayerUpdate*, const Name&);
void SetTarget(PlayerUpdate*, const Name&);
void SetField(PlayerUpdate*, const Name&);
void SetNumber(PlayerUpdate*, int);
void Submit(PlayerUpdate*);
void ReleaseUpdate(PlayerUpdate*, int);
void Award(void*, const Name&, int, int);

#ifdef RANGE_AudioSetHealth
void SetHealth(HealthTotals* self, const int& value) {
    if (value != ReadValue(&self->current)) {
        int maximum = 0;
        self->ReadInt(&healthProperties[1]->fields[0], &maximum, 0);
        if (value <= maximum) {
            WriteValue(&self->current, value);
            HealthChanged(self, value);
        }
    }
}
#endif

#ifdef RANGE_AudioSetMaxHealth
void SetMaxHealth(Health* self, HealthValue* field, const int& value) {
    if (value != ReadValue(field)) {
        bool allowed = true;
        Handle player = world->player;
        if (self->owner == ResolveEntity(player)) {
            if (value <= 10) {
                PlayerUpdate update;
                InitUpdate(&update);
                Name action = {Intern("UPDATE")};
                SetAction(&update, action);
                ReleaseName(&action);
                Name target = {Intern("Player01")};
                SetTarget(&update, target);
                ReleaseName(&target);
                Name key = {Intern("MaxHealth")};
                SetField(&update, key);
                ReleaseName(&key);
                SetNumber(&update, value);
                Submit(&update);
                if (value == 10) {
                    Name award = {Intern("Mickey_At_MaxValue_HealthMax")};
                    Award(achievementManager, award, 1, 0);
                    ReleaseName(&award);
                }
                ReleaseUpdate(&update, -1);
            } else allowed = false;
        }
        if (allowed) WriteValue(field, value);
    }
}
#endif

#ifdef RANGE_AudioSetLives
void SetLives(Health* self, HealthValue* field, const int& value) {
    if (value != ReadValue(field)) {
        Handle player = world->player;
        if (self->owner == ResolveEntity(player)) {
            PlayerUpdate update;
            InitUpdate(&update);
            Name action = {Intern("UPDATE")};
            SetAction(&update, action);
            ReleaseName(&action);
            Name target = {Intern("Player01")};
            SetTarget(&update, target);
            ReleaseName(&target);
            Name key = {Intern("Lives")};
            SetField(&update, key);
            ReleaseName(&key);
            SetNumber(&update, value);
            Submit(&update);
            ReleaseUpdate(&update, -1);
        }
        WriteValue(field, value);
    }
}
#endif
}
