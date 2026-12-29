#pragma once

#include "Name.h"
#include "ReferenceCount.h"

namespace {
struct Property {
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    unsigned references;
    char unknown08[4];
    const char* text;
    char unknown10[8];
    int integer;
    float value;
};

struct PropertyResult {
    Property* volatile value;
};

struct Behavior {
    virtual void GetFactory() = 0;
    virtual void Unknown0C() = 0;
    virtual void LoadSettings(void*) = 0;
    virtual void Unknown14() = 0;
    virtual void Shutdown() = 0;
    virtual void CanRun() = 0;
    virtual void Unknown20() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual ReturnedName GetName() = 0;
    virtual ReturnedName GetConfigName() = 0;
    char unknown04[0x10];
    bool background;
    char unknown15[0x23];
};

struct PropertySource {
    char unknown00[0x28];
    struct Context { char unknown00[8]; char data[1]; }* context;
};

struct Source { PropertySource* properties; };
}

extern "C" {
void ReadProperty(PropertyResult*, void*, const Name&, const Name&, const char*);
void ReadFloat(void*, const Name&, const Name&, float&, const char*);
void ReadInteger(void*, const Name&, const Name&, int&, const char*);
void ReadBoolean(void*, const Name&, const Name&, bool&, const char*);
struct Vulnerability { int type; float amount, duration; };
struct Vulnerabilities { Vulnerability* entries; unsigned short size, capacity; };
extern const float zero;
void InsertVulnerability(Vulnerabilities*, unsigned, const Vulnerability&);
void SetupDistanceWait(Behavior*);


inline void Assign(Property*& destination, PropertyResult& result) {
    Property* old = destination;
    if (old != result.value) {
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        destination = result.value;
        if (destination)
            IncrementReference(destination->references);
    }
}

inline void Release(PropertyResult& result) {
    if (result.value) {
        bool enabled = OSDisableInterrupts() != 0;
        unsigned remaining = --result.value->references;
        OSRestoreInterrupts(enabled);
        if (!remaining) result.value->DeleteThis();
    }
}

inline void Bind(Behavior* self, Source* source, Property*& destination, const char* key, const char* fallback) {
    PropertyResult result;
    Name name;
    ReturnedName group = self->GetName();
    name.text = Intern(key);
    ReadProperty(&result, source->properties, group, name, fallback);
    Assign(destination, result);
    Release(result);
    ReleaseName(&name);
    ReleaseName(&group);
}

inline void BindConfig(Behavior* self, Source* source, Property*& destination, const char* key, const char* fallback) {
    PropertyResult result;
    Name name;
    ReturnedName group = self->GetConfigName();
    name.text = Intern(key);
    ReadProperty(&result, source->properties, group, name, fallback);
    Assign(destination, result);
    Release(result);
    ReleaseName(&name);
    ReleaseName(&group);
}

inline void Float(Behavior* self, Source* source, float& destination, const char* key, const char* fallback) {
    Name name;
    ReturnedName group = self->GetName();
    name.text = Intern(key);
    ReadFloat(source->properties, group, name, destination, fallback);
    ReleaseName(&name);
    ReleaseName(&group);
}

inline void FloatConfig(Behavior* self, Source* source, float& destination, const char* key, const char* fallback) {
    Name name;
    ReturnedName group = self->GetConfigName();
    name.text = Intern(key);
    ReadFloat(source->properties, group, name, destination, fallback);
    ReleaseName(&name);
    ReleaseName(&group);
}

inline void IntegerConfig(Behavior* self, Source* source, int& destination, const char* key, const char* fallback) {
    Name name;
    ReturnedName group = self->GetConfigName();
    name.text = Intern(key);
    ReadInteger(source->properties, group, name, destination, fallback);
    ReleaseName(&name);
    ReleaseName(&group);
}

inline void Boolean(Behavior* self, Source* source, bool& destination, const char* key, const char* fallback) {
    Name name;
    ReturnedName group = self->GetName();
    name.text = Intern(key);
    ReadBoolean(source->properties, group, name, destination, fallback);
    ReleaseName(&name);
    ReleaseName(&group);
}

inline void BooleanConfig(Behavior* self, Source* source, bool& destination, const char* key, const char* fallback) {
    Name name;
    ReturnedName group = self->GetConfigName();
    name.text = Intern(key);
    ReadBoolean(source->properties, group, name, destination, fallback);
    ReleaseName(&name);
    ReleaseName(&group);
}

struct Attack : Behavior {
    char unknown38[0x14];
    float windupIdleTime;
    int postAttackIdleCycleMin;
    int postAttackIdleCycleMax;
    bool requiresPermission;
    char unknown59[3];
};

struct RangedAttack : Attack {
    char unknown5C[0x14];
    bool faceTargetDuringWindup;
    bool supportsMultipleAttacks;
    char unknown72[0x2];
    int numberOfAttacksMin;
    int numberOfAttacksMax;
    float idleTime;
    float idleSpeed;
};

struct Melee : Attack {
    char unknown5C[0x14];
    Property* interruptSamePriorityAttacks;
    Property* rotateToFaceTarget;
    Property* relinquishAttackSlot;
};

void LoadAttack(Attack*, Source*);
void LoadRangedAttack(RangedAttack*, Source*);
void LoadMelee(Melee*, Source*);
}
