#include "Scripting/ScriptArgs.h"

namespace {
struct Parameter;
struct ScaleInfo { char unknown00[0xc]; float scale; };
struct Avoidance {
    char unknown00[0xc];
    float accidentRatio;
};
struct DistanceLimit {
    char unknown00[0xc];
    float maxDistance, maxDeltaHeight;
};
struct Gap {
    char unknown00[0x14];
    float maxDistance, maxEntityDistance, extraGap, maxDeltaHeightRatio;
};
struct Movement {
    char unknown00[0xa8];
    bool speedSet;
};
struct DynamicAvoidance {
    char unknown00[0x18];
    float distance;
    char unknown1c[0xa4];
    float detectionDistance, attractionRatio, delay, timeMin, timeMax;
    float slowSpeedFactor, verySlowSpeedFactor, detectionRatio;
};
struct PathSearch {
    char unknown00[0xc];
    float maxDistPathNode;
    int maxCandidatePerFrame;
    char unknown14[0xc];
    int nodesToSkip;
};
struct Position { __vec2x32float__ xy, zw; } __attribute__((aligned(16)));
}

extern "C" {
extern const float zero, one;
extern ScaleInfo* scaleInfo;
extern int targetArgs;
const char* Key(Parameter*);
const char* Value(Parameter*);
int Compare(const char*, const char*);
double ParseNumber(const char*);
int ParseInteger(const char*);
bool FailedCheck(bool);
void SetSpeed(Movement*, float);
bool ReadBase(DynamicAvoidance*, Parameter*);
void GetTargetPosition(EntityView*, Position&);
void PushVector(ScriptArgs*, const Position&);

inline bool IsPrivate(Parameter* parameter) {
    return Key(parameter) && Key(parameter)[0] == '_';
}

inline float ScaledValue(Parameter* parameter) {
    float scale = scaleInfo ? scaleInfo->scale : one;
    float value = ParseNumber(Value(parameter));
    return value * scale;
}

inline void SetPositive(float& destination, float value) {
    float minimum = zero;
    do {
        if (minimum < value)
            destination = value;
    } while (FailedCheck(true));
}

inline void SetNonNegative(float& destination, float value) {
    float minimum = zero;
    do {
        if (minimum <= value)
            destination = value;
    } while (FailedCheck(true));
}

#ifdef RANGE_FailedCheck
bool FailedCheck(bool valid) {
    return !valid;
}
#endif

#ifdef RANGE_ReadAccidentRatio
bool ReadAccidentRatio(Avoidance* self, Parameter* parameter) {
    if (Key(parameter) && !Compare(Key(parameter), "AccidentRatio")) {
        float ratio = ParseNumber(Value(parameter));
        SetPositive(self->accidentRatio, ratio);
        return true;
    }
    return IsPrivate(parameter);
}
#endif

#ifdef RANGE_ReadMaxDistance
bool ReadMaxDistance(DistanceLimit* self, Parameter* parameter) {
    if (Key(parameter) && !Compare(Key(parameter), "MaxDist")) {
        SetPositive(self->maxDistance, ScaledValue(parameter));
        return true;
    }
    return IsPrivate(parameter);
}
#endif

#ifdef RANGE_ReadHeightLimit
bool ReadHeightLimit(DistanceLimit* self, Parameter* parameter) {
    if (Key(parameter) && !Compare(Key(parameter), "MaxDeltaHeight")) {
        SetPositive(self->maxDeltaHeight, ScaledValue(parameter));
        return true;
    }
    return IsPrivate(parameter);
}
#endif

#ifdef RANGE_ReadDistanceLimit
bool ReadDistanceLimit(DistanceLimit* self, Parameter* parameter) {
    if (Key(parameter) && !Compare(Key(parameter), "MaxDist")) {
        SetPositive(self->maxDistance, ScaledValue(parameter));
        return true;
    }
    if (Key(parameter) && !Compare(Key(parameter), "MaxDeltaHeight")) {
        SetPositive(self->maxDeltaHeight, ScaledValue(parameter));
        return true;
    }
    return IsPrivate(parameter);
}
#endif

#ifdef RANGE_ReadGap
bool ReadGap(Gap* self, Parameter* parameter) {
    if (Key(parameter) && !Compare(Key(parameter), "MaxDist")) {
        SetNonNegative(self->maxDistance, ScaledValue(parameter));
        return true;
    }
    if (Key(parameter) && !Compare(Key(parameter), "ExtraGap")) {
        SetNonNegative(self->extraGap, ScaledValue(parameter));
        return true;
    }
    if (Key(parameter) && !Compare(Key(parameter), "MaxDeltaHeightRatio")) {
        float ratio = ParseNumber(Value(parameter));
        SetNonNegative(self->maxDeltaHeightRatio, ratio);
        return true;
    }
    if (Key(parameter) && !Compare(Key(parameter), "MaxEntityDist")) {
        SetNonNegative(self->maxEntityDistance, ScaledValue(parameter));
        return true;
    }
    return IsPrivate(parameter);
}
#endif

#ifdef RANGE_ReadSpeed
bool ReadSpeed(Movement* self, Parameter* parameter) {
    self->speedSet = false;
    if (!parameter) return false;
    if (!Compare(Key(parameter), "Speed")) {
        const char* value = Value(parameter);
        if (value) {
            float scale = scaleInfo ? scaleInfo->scale : one;
            float speed = ParseNumber(value);
            SetSpeed(self, speed * scale);
            return true;
        }
    }
    if (parameter && Key(parameter) && Key(parameter)[0] == '_') return true;
    return false;
}
#endif

#ifdef RANGE_ReadDynamicAvoidance
bool ReadDynamicAvoidance(DynamicAvoidance* self, Parameter* parameter) {
    if (!Compare(Key(parameter), "DynDelayTime")) {
        self->delay = ParseNumber(Value(parameter));
        return true;
    }
    if (!Compare(Key(parameter), "DynRatioAttrRep")) {
        self->attractionRatio = ParseNumber(Value(parameter));
        return true;
    }
    if (!Compare(Key(parameter), "TimeMinTrigger")) {
        self->timeMin = ParseNumber(Value(parameter));
        return true;
    }
    if (!Compare(Key(parameter), "TimeMaxTrigger")) {
        self->timeMax = ParseNumber(Value(parameter));
        return true;
    }
    if (!Compare(Key(parameter), "SlowSpeedFactor")) {
        self->slowSpeedFactor = ParseNumber(Value(parameter));
        return true;
    }
    if (!Compare(Key(parameter), "VerySlowSpeedFactor")) {
        self->verySlowSpeedFactor = ParseNumber(Value(parameter));
        return true;
    }
    if (!Compare(Key(parameter), "DetectionDistanceRatio")) {
        self->detectionRatio = ParseNumber(Value(parameter));
        self->detectionDistance = self->detectionRatio * self->distance;
        return true;
    }
    return ReadBase(self, parameter);
}
#endif

#ifdef RANGE_ReadPathSearch
bool ReadPathSearch(PathSearch* self, Parameter* parameter) {
    if (Key(parameter) && !Compare(Key(parameter), "MaxCandidatePerFrame")) {
        self->maxCandidatePerFrame = ParseInteger(Value(parameter));
        return true;
    }
    if (Key(parameter) && !Compare(Key(parameter), "MaxDistPathNode")) {
        SetNonNegative(self->maxDistPathNode, ScaledValue(parameter));
        return true;
    }
    if (Key(parameter) && !Compare(Key(parameter), "NbNodesToSkip")) {
        int count = ParseInteger(Value(parameter));
        do {
            if (count >= 0)
                self->nodesToSkip = count;
        } while (FailedCheck(true));
        return true;
    }
    return IsPrivate(parameter);
}
#endif

#ifdef RANGE_Call_GetTargetPosition
int Call_GetTargetPosition(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Call_GetTargetPosition", targetArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle target;
    PopHandle(&args, target);
    EntityView* entity = ResolveEntity(target);
    if (entity) {
        Position position;
        GetTargetPosition(entity, position);
        PushVector(&args, position);
        ReleaseArgs(&args, -1);
        return 1;
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
