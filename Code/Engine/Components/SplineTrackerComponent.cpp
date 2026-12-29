#include "Entities/ActorView.h"
#include "Entities/EntityLookup.h"
#include "ReferenceCount.h"

struct TrackerSetting : ReferenceCounted { unsigned references; };
struct SplineTracker : PropertyWriter {
    virtual void Other() = 0;
    virtual void SetDisabled(PropertyByte) = 0;
    char unknown04[0x34];
    TrackerSetting* setting;
};
struct SplineProperties {
    PropertyDescriptor* unknown[6];
    PropertyDescriptor* startDisabled;
};
struct SplineKnot { char unknown[0xC4]; float length; };
struct Position;

extern "C" {
extern SplineProperties properties;
extern const float zero, one, accuracyMin, accuracyMax;
extern void* settings;
void InitComponent(SplineTracker*,EntityView*,void*,void*);
TrackerSetting* FindSetting(void*,const char*,const char*,float,float);
SplineKnot* GetKnot(EntityView*);
JPSGeneralEntity** NextKnot(SplineKnot*);
void EvaluateKnot(SplineKnot*,Position*,int,float);
void GetPosition(EntityView*,Position*);
float PartialLength(SplineKnot*,int,float);

#ifdef RANGE_InitTracker
void InitTracker(SplineTracker* self, EntityView* owner, void* errors, void* assets) {
    InitComponent(self,owner,errors,assets);
    TrackerSetting* next = FindSetting(settings,"SplineTrackerComponent_Accuracy","50",accuracyMin,accuracyMax);
    TrackerSetting* old = self->setting;
    if (old != next) {
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        self->setting = next;
        if (next)
            IncrementReference(next->references);
    }
}
#endif

#ifdef RANGE_ConfigureTracker
void ConfigureTracker(SplineTracker* self) {
    PropertyByte disabled = 0;
    self->ReadBool(&properties.startDisabled->fields[0],&disabled,0);
    self->SetDisabled(disabled);
}
#endif

#ifdef RANGE_EvaluatePath
void EvaluatePath(SplineTracker*, const Handle& first, Position* out, float distance) {
    float accumulated = zero;
    EntityView* entity = ResolveEntity(first);
    while (entity) {
        SplineKnot* knot = GetKnot(entity);
        EntityView* next = *NextKnot(knot);
        if (next) {
            float length = knot->length;
            if (length + accumulated >= distance) {
                float t = (distance - accumulated) / length;
                EvaluateKnot(knot,out,0,t < zero ? zero : t > one ? one : t);
                return;
            }
            accumulated += length;
        } else {
            GetPosition(entity,out);
            return;
        }
        entity = next;
    }
}
#endif

#ifdef RANGE_PathDistance
float PathDistance(SplineTracker*, EntityView* first, EntityView* target, float t) {
    EntityView* entity = first;
    float sum = zero;
    while (entity) {
        SplineKnot* knot = GetKnot(entity);
        if (entity == target) {
            sum += PartialLength(knot,0,t);
            break;
        }
        sum += knot->length;
        entity = *NextKnot(knot);
    }
    return sum;
}
#endif
}
