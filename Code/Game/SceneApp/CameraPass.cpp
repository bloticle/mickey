#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"
#include "Entities/EntityLookup.h"

struct CameraPassHeader { const void* secondary; };
struct CameraPassView : CameraPassHeader {
    virtual void Unknown08() = 0;
    virtual void Unknown0C() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown1C() = 0;
    virtual void Unknown20() = 0;
    virtual bool Finished() = 0;
    virtual CameraPassView* Previous() = 0;
    virtual void OnBegin() = 0;
    virtual void OnEnd() = 0;
    virtual void SetContext(void*) = 0;
    bool active;
    void* context;
};
struct CameraPassStorage {
    const char* secondary;
    const char* primary;
    bool active;
    void* context;
    void Install(const char* table) {
        primary = table;
        secondary = table + 8;
    }
};
struct CameraVector {
    __vec2x32float__ xy, zw;
    void Copy(const CameraVector& source) {
        xy = source.xy;
        zw = source.zw;
    }
} __attribute__((aligned(16)));
struct Pose {
    CameraVector position;
    CameraVector direction;
};
struct ConversationPass : CameraPassStorage {
    Handle first;
    Handle second;
    char unknown18[8];
    CameraVector position;
    char orientation[0x30];
    Name name;
    char unknown64[12];
    Pose firstPose;
    Pose secondPose;
    Pose alternateFirst;
    Pose alternateSecond;
    char unknownF0[0x40];
    bool initialized;
    bool saved;
    bool alternate;
    bool restore;
    bool enabled;
};
struct CameraRig : Unresolved<0x08,0x24> {
    virtual void SetActor(const Handle&) = 0;
    Handle actor;
    CameraPassView* current;
    CameraPassView* root;
    char transform[0x60];
    void* context;
};
struct CameraOffset {
    char unknown00[0x40];
    float distance;
    char unknown44[12];
    CameraVector offset;
};
struct Camera { const void* dispatch; JPSGeneralEntity* actor; };
extern "C" {
extern Camera* camera;
#ifndef RANGE_LoadFraming
extern const float zero;
#endif
extern const char passTable[], conversationTable[];
void* GetModel(EntityView*);
void* const& GetSceneObject(void*);
void InitOffsetBase(CameraOffset*);
CameraVector& GetTranslation(void*);
void GetPosition(EntityView*,CameraVector*);
void GetDirection(EntityView*,CameraVector*,int);
void SetPose(EntityView*,const CameraVector&,const CameraVector&,bool,bool);
void EndPass(CameraPassView*);
void RestoreFirst(ConversationPass*);
void RestoreSecond(ConversationPass*);
CameraPassStorage* InitPass(CameraPassStorage*);
Handle CameraHandle(Camera*);
EntityView* GetCameraActor(CameraRig*);

#ifdef RANGE_SetPass
void SetPass(CameraRig* self, CameraPassView* pass) {
    if (pass)
        pass->SetContext(self->context);
    self->current = pass;
}
#endif

#ifdef RANGE_SetRootPass
void SetRootPass(CameraRig* self, CameraPassView* pass) {
    if (pass)
        pass->SetContext(self->context);
    self->root = pass;
}
#endif

#ifdef RANGE_ResetCameraActor
void ResetCameraActor(CameraRig* self) {
    self->SetActor(CameraHandle(camera));
}
#endif

#ifdef RANGE_CameraModel
void* CameraModel(CameraRig* self) {
    EntityView* actor = GetCameraActor(self);
    return actor ? GetSceneObject(GetModel(actor)) : 0;
}
#endif

#ifdef RANGE_GetCameraPosition
void GetCameraPosition(CameraRig* self, CameraVector* out) {
    out->Copy(GetTranslation(self->transform));
}
#endif

#ifdef RANGE_InitOffset
CameraOffset* InitOffset(CameraOffset* self) {
    InitOffsetBase(self);
    self->distance = zero;
    self->offset.xy = (__vec2x32float__)zero;
    self->offset.zw = (__vec2x32float__)zero;
    return self;
}
#endif

#ifdef RANGE_SetOffset
void SetOffset(CameraOffset* self, const CameraVector& v) {
    self->offset.xy = v.xy;
    self->offset.zw = v.zw;
}
#endif

#ifdef RANGE_PopPass
void PopPass(CameraPassView*& current) {
    if (current && current->Finished()) {
        CameraPassView* old = current;
        current = old->Previous();
        EndPass(old);
    }
}
#endif

#ifdef RANGE_InitPass
CameraPassStorage* InitPass(CameraPassStorage* self) {
    self->Install(passTable);
    self->active = false;
    self->context = 0;
    return self;
}
#endif

#ifdef RANGE_BeginPass
void BeginPass(CameraPassView* self) {
    self->active = true;
    self->OnBegin();
}
#endif

#ifdef RANGE_EndPass
void EndPass(CameraPassView* self) {
    self->OnEnd();
    self->active = false;
}
#endif

#ifdef RANGE_InitConversation
ConversationPass* InitConversation(ConversationPass* self) {
    InitPass(self);
    self->Install(conversationTable);
    self->first.id = 0;
    self->second.id = 0;
    self->name.text = emptyName;
    self->initialized = false;
    self->saved = false;
    self->alternate = false;
    self->restore = true;
    self->enabled = true;
    return self;
}
#endif

#ifdef RANGE_RestoreActors
void RestoreActors(ConversationPass* self) {
    if (self->saved && self->restore && self->enabled) {
        RestoreFirst(self);
        RestoreSecond(self);
    }
}
#endif

#ifdef RANGE_ConfigureConversation
void ConfigureConversation(ConversationPass* self, const Name& name, const Handle& first, const Handle& second, bool enabled) {
    CopyInternedName(&self->name,name);
    self->first = first;
    self->second = second;
    self->enabled = enabled;
}
#endif

#ifdef RANGE_SaveFirst
void SaveFirst(ConversationPass* self) {
    GetPosition(ResolveEntity(self->first), self->alternate ? &self->alternateFirst.position : &self->firstPose.position);
    GetDirection(ResolveEntity(self->first), self->alternate ? &self->alternateFirst.direction : &self->firstPose.direction,2);
}
#endif

#ifdef RANGE_SaveSecond
void SaveSecond(ConversationPass* self) {
    GetPosition(ResolveEntity(self->second), self->alternate ? &self->alternateSecond.position : &self->secondPose.position);
    GetDirection(ResolveEntity(self->second), self->alternate ? &self->alternateSecond.direction : &self->secondPose.direction,2);
}
#endif

#ifdef RANGE_RestoreFirst
void RestoreFirst(ConversationPass* self) {
    JPSGeneralEntity* actor = static_cast<JPSGeneralEntity*>(ResolveEntity(self->first));
    if (actor)
        SetPose(actor, self->alternate ? self->alternateFirst.position : self->firstPose.position,
                self->alternate ? self->alternateFirst.direction : self->firstPose.direction, true,true);
}
#endif

#ifdef RANGE_RestoreSecond
void RestoreSecond(ConversationPass* self) {
    JPSGeneralEntity* actor = static_cast<JPSGeneralEntity*>(ResolveEntity(self->second));
    if (actor)
        SetPose(actor, self->alternate ? self->alternateSecond.position : self->secondPose.position,
                self->alternate ? self->alternateSecond.direction : self->secondPose.direction, false,true);
}
#endif

struct CameraTransform {
    char orientation[0x30];
    CameraVector position;
};
struct CameraTuning {
    char unknown00[0x4C];
    float minimum, maximum;
    char unknown54[0x54];
    float radians;
};
struct ActorSettings { char unknown00[0x1C]; float value; };
struct ConversationProperties {
    PropertyDescriptor* unknown[7];
    PropertyDescriptor* height;
};
#ifdef RANGE_LoadFraming
extern const CameraTuning tuning;
extern ConversationProperties properties;
extern void* settings;
ActorSettings* FindSetting(void*, const char*, const char*, float, float);
PropertyInterface* GetConversationTarget(const Handle&);

void LoadFraming(ConversationPass* self, void*, float& distance, float& angle, float& cameraHeight,
                 float& focusHeight, float& separation, float& lateral) {
    const CameraTuning& c = tuning;
    int height = -1;
    PropertyInterface* target = GetConversationTarget(self->second);
    if (target)
        target->ReadInt(&properties.height->fields[0],&height,0);
    switch (height) {
    case 0:
        distance = FindSetting(settings,"ConvoCamera_DistFromFocus_Short","2.5",c.minimum,c.maximum)->value;
        angle = c.radians * FindSetting(settings,"ConvoCamera_AngleFromFocus_Short","30.0",c.minimum,c.maximum)->value;
        cameraHeight = FindSetting(settings,"ConvoCamera_VerticalCameraOffset_Short","0.0",c.minimum,c.maximum)->value;
        focusHeight = FindSetting(settings,"ConvoCamera_VerticalFocusOffset_Short","0.0",c.minimum,c.maximum)->value;
        separation = FindSetting(settings,"ConvoCamera_DistanceBetween_Short","2.0",c.minimum,c.maximum)->value;
        lateral = FindSetting(settings,"ConvoCamera_FocusLateralOffset_Short","0.0",c.minimum,c.maximum)->value;
        break;
    case 2:
        distance = FindSetting(settings,"ConvoCamera_DistFromFocus_Tall","2.5",c.minimum,c.maximum)->value;
        angle = c.radians * FindSetting(settings,"ConvoCamera_AngleFromFocus_Tall","30.0",c.minimum,c.maximum)->value;
        cameraHeight = FindSetting(settings,"ConvoCamera_VerticalCameraOffset_Tall","0.0",c.minimum,c.maximum)->value;
        focusHeight = FindSetting(settings,"ConvoCamera_VerticalFocusOffset_Tall","0.0",c.minimum,c.maximum)->value;
        separation = FindSetting(settings,"ConvoCamera_DistanceBetween_Tall","2.0",c.minimum,c.maximum)->value;
        lateral = FindSetting(settings,"ConvoCamera_FocusLateralOffset_Tall","0.0",c.minimum,c.maximum)->value;
        break;
    default:
        distance = FindSetting(settings,"ConvoCamera_DistFromFocus","2.5",c.minimum,c.maximum)->value;
        angle = c.radians * FindSetting(settings,"ConvoCamera_AngleFromFocus","30.0",c.minimum,c.maximum)->value;
        cameraHeight = FindSetting(settings,"ConvoCamera_VerticalCameraOffset","0.0",c.minimum,c.maximum)->value;
        focusHeight = FindSetting(settings,"ConvoCamera_VerticalFocusOffset","0.0",c.minimum,c.maximum)->value;
        separation = FindSetting(settings,"ConvoCamera_DistanceBetween","2.0",c.minimum,c.maximum)->value;
        lateral = FindSetting(settings,"ConvoCamera_FocusLateralOffset","0.0",c.minimum,c.maximum)->value;
        break;
    }
}
#endif

#ifdef RANGE_UpdateConversation
bool LoadManualCamera(ConversationPass*, CameraOffset*, float);
void FrameConversation(ConversationPass*, CameraOffset*, float);
CameraTransform* Transform(CameraOffset*);
void CopyOrientation(CameraTransform*, const void*);

inline EntityView* FindActor(const Handle& handle) {
    World* registry = world;
    return ((unsigned)__cntlzw(handle.id) >> 5) ? 0 : Resolve(registry,handle);
}

void UpdateConversation(ConversationPass* self, CameraOffset* out, float time) {
    if (!self->alternate && !self->initialized && FindActor(self->first) && FindActor(self->second)) {
        if (!LoadManualCamera(self,out,time))
            FrameConversation(self,out,time);
        self->initialized = true;
    }
    CameraTransform* destination = Transform(out);
    CopyOrientation(destination,self->orientation);
    destination->position.Copy(self->position);
}
#endif

#ifdef RANGE_LoadManualCamera
struct Marker;
struct MarkerSet : Unresolved<0x2EC,0x31C,PropertyWriter> {
    virtual Marker* Find(const Name&) = 0;
};
struct MarkerName : Name {
    MarkerName(const char* key) { text = Intern(key); }

};
PropertyInterface* GetConversationTarget(const Handle&);
JPSGeneralEntity* GetMarkerEntity(ConversationPass*,PropertyInterface*);
MarkerSet* GetMarkers(const Handle&);
void PositionConversation(ConversationPass*,Marker*,Marker*,Marker*);
void SaveFirst(ConversationPass*);
void SaveSecond(ConversationPass*);

bool LoadManualCamera(ConversationPass* self,CameraOffset*,float) {
    JPSGeneralEntity* target = static_cast<JPSGeneralEntity*>(ResolveEntity(self->second));
    if (target) {
        PropertyInterface* conversation = GetConversationTarget(self->second);
        if (conversation) {
            EntityView* scene = GetMarkerEntity(self,conversation);
            if (scene) {
                MarkerSet* markers = GetMarkers(HandleFor(scene));
                if (markers) {
                    MarkerName playerName("PlayerMarker");
                    Marker* player = markers->Find(playerName);
                    MarkerName ownerName("OwnerMarker");
                    Marker* owner = markers->Find(ownerName);
                    MarkerName cameraName("CameraMarker");
                    Marker* view = markers->Find(cameraName);
                    if (player && owner && view) {
                        self->saved = true;
                        SaveFirst(self);
                        SaveSecond(self);
                        PositionConversation(self,player,owner,view);
                        ReleaseName(&cameraName);
                        ReleaseName(&ownerName);
                        ReleaseName(&playerName);
                        return true;
                    }
                    ReleaseName(&cameraName);
                    ReleaseName(&ownerName);
                    ReleaseName(&playerName);
                }
            }
        }
    }
    return false;
}
#endif
}
