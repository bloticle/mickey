#include "Name.h"
#include "ReferenceCount.h"
#include "Components/ComponentProperties.h"

struct CameraState {
    char transform[0x40];
    float distance;
    char unknown44[12];
    char offset[16];
};
struct FlyProfile {
    float values[4];
    bool inverted;
    char unknown11[7];
    float horizontal;
    float forward;
    float vertical;
    char unknown24[12];
    CameraState state;
};
struct ProfileList {
    FlyProfile** data;
    unsigned short count, capacity;
    FlyProfile*& operator[](unsigned short i) { return data[i]; }
};
struct FlyCamera {
    const char* secondary;
    const char* primary;
    bool active;
    void* context;
    int selected;
    ProfileList profiles;
    Name profile;
    float horizontal, forward;
    float heading, pitch;
    float vertical;
    bool rotating;
    Name movement;
    Name verticalMovement;
    Name rotation;
    Name startRotation;
    Name stopRotation;
    Name conditionalRotation;
    Name input;
    FlyProfile* Current() { return profiles[selected]; }
};
struct InputEvent {
    unsigned short type;
    unsigned sender, receiver;
    const void* table;
    unsigned value;
};
struct ProfileAllocator { unsigned state; };
extern "C" {
extern const char flyTable[],eventTable[];
extern void* directory;
extern const float zero;
void DestroyProfile(FlyProfile*,int);
void FreeProfiles(ProfileAllocator*,FlyProfile**);
void DestroyPass(FlyCamera*,int);
void NiDeleteObject(void*,unsigned);
void* InputManager();
void RegisterInput(void*,const Name&,FlyCamera*);
void SendEvent(void*,const InputEvent*,int);
float ProfileValue(FlyCamera*,int);

inline void ClearName(Name* name) {
    if (name)
        ReleaseName(name);
}

#ifdef RANGE_DestroyFlyCamera
FlyCamera* DestroyFlyCamera(FlyCamera* self,int mode) {
    if (self) {
        self->primary = flyTable;
        self->secondary = flyTable + 8;
        for (int i = 0; i < self->profiles.count; ++i) {
            FlyProfile* profile = self->profiles[i];
            if (profile) {
                DestroyProfile(profile,1);
                self->profiles[i] = 0;
            }
        }
        ClearName(&self->input);
        ClearName(&self->conditionalRotation);
        ClearName(&self->stopRotation);
        ClearName(&self->startRotation);
        ClearName(&self->rotation);
        ClearName(&self->verticalMovement);
        ClearName(&self->movement);
        ClearName(&self->profile);
        ProfileList* list = &self->profiles;
        if (list) {
            if (self->profiles.data) {
                ProfileAllocator allocator;
                self->profiles.count = 0;
                FreeProfiles(&allocator,self->profiles.data);
                self->profiles.data = 0;
            }
            self->profiles.capacity = 0;
        }
        DestroyPass(self,0);
        if (mode > 0)
            NiDeleteObject(self,sizeof(FlyCamera));
    }
    return self;
}
#endif

#ifdef RANGE_EnableFlyCamera
void EnableFlyCamera(FlyCamera* self) {
    RegisterInput(InputManager(),self->input,self);
    InputEvent event;
    event.type = 0x7E;
    event.sender = 0;
    event.receiver = 0;
    event.table = eventTable;
    event.value = 0;
    SendEvent(directory,&event,0);
}
#endif

#ifdef RANGE_StopFlyMovement
void StopFlyMovement(FlyCamera* self) {
    self->horizontal = self->forward = zero;
}
#endif

#ifdef RANGE_FlyCameraInput
bool FlyCameraInput(FlyCamera* self,const Name& device,const Name& action,float x,float y) {
    if (action.text == self->movement.text && device.text == self->input.text) {
        if (!self->rotating) {
            self->horizontal = x;
            self->forward = y;
        }
        return true;
    } else if (action.text == self->verticalMovement.text) {
        self->vertical = x;
    } else if (action.text == self->rotation.text) {
        float smoothing = ProfileValue(self,3);
        self->heading = __fmadds(smoothing,x - self->heading,self->heading);
        self->pitch = __fmadds(smoothing,y - self->pitch,self->pitch);
        return true;
    } else if (action.text == self->startRotation.text) {
        self->horizontal = self->forward = zero;
        self->rotating = true;
        return true;
    } else if (action.text == self->stopRotation.text) {
        self->rotating = false;
        return true;
    } else if (action.text == self->conditionalRotation.text) {
        if (self->rotating) {
            self->heading = x;
            self->pitch = y;
        }
        return true;
    }
    return false;
}
#endif

#ifdef RANGE_ProfileValue
float ProfileValue(FlyCamera* self,int i) {
    return self->Current()->values[i];
}
#endif

}
