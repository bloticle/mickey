#include "Components/CachedObject.h"

struct ViewCone {
    CachedObject* angle;
    CachedObject* distance;
};
struct SettingVector {
    CachedObject *x, *y, *z;
};
struct AttractionSight {
    Name name;
    CachedObject* requiresKynapse;
    CachedObject* checkVisibility;
    CachedObject* factDuration;
    ViewCone cone;
    SettingVector direction;
};
struct VisionSettings {
    Name name;
    CachedObject* factDuration;
    ViewCone cone;
    SettingVector direction;
    ViewCone cone1;
    ViewCone cone2;
    CachedObject* customEyeOffset;
    SettingVector eyeOffset;
};

extern "C" {
void* Allocate(unsigned);

void ReadSetting(CachedObject**,void*,const char*,const char*,void*);
}

inline void Initialize(CachedObject*& slot) {
    CachedObject* value = 0;
    slot = value;
    if (value)
        IncrementReference(value->references);
}
inline void Initialize(ViewCone& cone) {
    Initialize(cone.angle);
    Initialize(cone.distance);
}
inline void Initialize(SettingVector& value) {
    Initialize(value.x);
    Initialize(value.y);
    Initialize(value.z);
}

inline void Assign(CachedObject*& slot, CachedObject* const& setting) {
    CachedObject* old = slot;
    if (old != setting) {
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        slot = setting;
        CachedObject* next = slot;
        if (next)
            IncrementReference(next->references);
    }
}

inline void Load(CachedObject*& slot, void* source, const char* key, const char* fallback, void* context) {
    CachedObject* setting;
    ReadSetting(&setting,source,key,fallback,context);
    Assign(slot,setting);
    if (setting) {
        bool enabled = OSDisableInterrupts() != 0;
        unsigned remaining = --setting->references;
        OSRestoreInterrupts(enabled);
        if (!remaining)
            setting->DeleteThis();
    }
}

#ifdef RANGE_LoadAttractionSight
extern "C" AttractionSight* LoadAttractionSight(void* source, void* context) {
    AttractionSight* result = static_cast<AttractionSight*>(Allocate(sizeof(AttractionSight)));
    if (result) {
        result->name.text = emptyName;
        Initialize(result->requiresKynapse);
        Initialize(result->checkVisibility);
        Initialize(result->factDuration);
        Initialize(result->cone);
        Initialize(result->direction);
    }
    Load(result->requiresKynapse,source,"RequiresKynapse","true",context);
    Load(result->checkVisibility,source,"CheckAttractionVisibility","false",context);
    Load(result->factDuration,source,"FactExistsDuration","0.f",context);
    Load(result->cone.angle,source,"ViewConeAngle","0.f",context);
    Load(result->cone.distance,source,"ViewConeDistance","0.f",context);
    Load(result->direction.x,source,"ViewConeDirectionX","0.f",context);
    Load(result->direction.y,source,"ViewConeDirectionY","0.f",context);
    Load(result->direction.z,source,"ViewConeDirectionZ","0.f",context);
    return result;
}
#endif

#ifdef RANGE_LoadVisionSettings
extern "C" VisionSettings* LoadVisionSettings(void* source, void* context) {
    VisionSettings* result = static_cast<VisionSettings*>(Allocate(sizeof(VisionSettings)));
    if (result) {
        result->name.text = emptyName;
        Initialize(result->factDuration);
        Initialize(result->cone);
        Initialize(result->direction);
        Initialize(result->cone1);
        Initialize(result->cone2);
        Initialize(result->customEyeOffset);
        Initialize(result->eyeOffset);
    }
    Load(result->cone.angle,source,"ViewConeAngle","0.f",context);
    Load(result->cone.distance,source,"ViewConeDistance","0.f",context);
    Load(result->cone1.angle,source,"ViewConeAngle1","0.f",context);
    Load(result->cone1.distance,source,"ViewConeDistance1","0.f",context);
    Load(result->cone2.angle,source,"ViewConeAngle2","0.f",context);
    Load(result->cone2.distance,source,"ViewConeDistance2","0.f",context);
    Load(result->direction.x,source,"ViewConeDirectionX","0.f",context);
    Load(result->direction.y,source,"ViewConeDirectionY","0.f",context);
    Load(result->direction.z,source,"ViewConeDirectionZ","0.f",context);
    Load(result->customEyeOffset,source,"CustomEyeOffset","false",context);
    Load(result->eyeOffset.x,source,"EyeOffsetFromCenterX","0.f",context);
    Load(result->eyeOffset.y,source,"EyeOffsetFromCenterY","0.f",context);
    Load(result->eyeOffset.z,source,"EyeOffsetFromCenterZ","0.f",context);
    Load(result->factDuration,source,"FactExistsDuration","0.f",context);
    return result;
}
#endif

struct HearingSettings {
    Name name;
    CachedObject* factDuration;
    CachedObject* distance;
};
struct FactSettings {
    Name name;
    CachedObject* duration;
};

#ifdef RANGE_LoadHearingSettings
extern "C" HearingSettings* LoadHearingSettings(void* source, void* context) {
    HearingSettings* result = static_cast<HearingSettings*>(Allocate(sizeof(HearingSettings)));
    if (result) {
        result->name.text = emptyName;
        Initialize(result->factDuration);
        Initialize(result->distance);
    }
    Load(result->factDuration,source,"FactExistsDuration","0.f",context);
#if defined(HEAR_ALARM)
    Load(result->distance,source,"HearAlarmDistance","0.f",context);
#elif defined(HEAR_FOOTSTEP)
    Load(result->distance,source,"HearFootstepDistance","0.f",context);
#else
    Load(result->distance,source,"HearBarkDistance","0.f",context);
#endif
    return result;
}
#endif

#ifdef RANGE_LoadFactSettings
extern "C" FactSettings* LoadFactSettings(void* source, void* context) {
    FactSettings* result = static_cast<FactSettings*>(Allocate(sizeof(FactSettings)));
    if (result) {
        result->name.text = emptyName;
        Initialize(result->duration);
    }
#ifdef LONG_FACT_DURATION
    Load(result->duration,source,"FactExistsDuration","0.3f",context);
#else
    Load(result->duration,source,"FactExistsDuration","0.1f",context);
#endif
    return result;
}
#endif
