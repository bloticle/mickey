#include "Animation/AnimationTable.h"
#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

struct Vector4 { float x, y, z, w; };
struct BoneTransform { Vector4 translation, rotation, scale; };
struct Rig {
    char unknown[12];
    short* parents;
    char unknown10[12];
    int boneCount;
};
struct PoseState {
    Rig* rig;
    char unknown04[24];
    unsigned* flags;
    char unknown20[9];
    bool localInSync;
};

struct Track {
    char unknown[2];
    short count;
    short dataOffset;
    char unknown06[2];
    float weight;
    char flags;
    char unknown0D[3];
};
struct TrackBuffer {
    unsigned reserved;
    int trackCount;
    char unknown08[8];
    Track tracks[1];
};
struct GeneratorOutput {
    unsigned reserved;
    TrackBuffer* buffer;
};
struct BehaviorGraph;
struct BehaviorContext;
struct InterfaceStorage;
struct VisibilityTest;
struct Bounds : Unresolved<8, 0x80> {
    virtual void Update(VisibilityTest*) = 0;
};
struct VisibilityTest : Unresolved<8, 0x24> {
    virtual bool Visible(Bounds*, int) = 0;
};
struct VisibilityContext {
    char unknown[12];
    void* scene;
    VisibilityTest* test;
};
struct SceneObject {
    char unknown[24];
    unsigned short flags;
};
struct Activity {
    char unknown[0x58];
    bool updateWhenInactive;
};
struct AnimationComponent : Unresolved<0x310, 0x340, ComponentProperties> {
    virtual void UpdateBounds(int, float) = 0;
    char unknown2C[0x54];
    GeneratorOutput* output;
    unsigned unknown84;
    BehaviorGraph* graph;
    char unknown8C[12];
    BehaviorContext* context;
    bool poseReady;
    char unknown9D[3];
    Bounds* bounds;
    char unknownA4[0x80];
    bool visible;
    char unknown125[3];
    int pendingPoses;
    bool advancing;
    bool generated;
    char unknown12E[2];
    Vector4 root;
    char unknown140[16];
    bool alwaysGenerate;
};
struct ClockState {
    char unknown[0x64];
    bool flag64;
    char unknown65;
    bool flag66;
};

extern "C" {
extern const float zero;
extern ClockState* clockState;
Activity* FindActivity(EntityView*);
bool IsActive(Activity*);
bool Flag64(ClockState*);
bool Flag66(ClockState*);
#ifdef RANGE_AnimationClock
bool Flag66(ClockState* self) { return self->flag66; }
bool Flag64(ClockState* self) { return self->flag64; }
#endif

#ifdef RANGE_AnimationTick
extern const float randomMax;
void BaseTick(AnimationComponent*, InterfaceStorage*, float);
int RandomInt();
void SetFloat(AnimationComponent*, int, float);
float DeltaTime(JPSGeneralEntity*);
void Advance(AnimationComponent*, EntityView*, float);

void Tick(AnimationComponent* self, InterfaceStorage* storage, float time) {
    BaseTick(self, storage, time);
    if (!self->graph) return;
    Activity* activity = FindActivity(self->owner);
    if (activity && !(IsActive(activity) ? 1 : activity->updateWhenInactive)) return;
    enum { randomNumber = 16 };
    SetFloat(self, randomNumber, (float)RandomInt() / randomMax);
    float delta = DeltaTime(self->owner);
    if (delta > zero || Flag66(clockState) || Flag64(clockState))
        Advance(self, self->owner, delta);
}
#endif

#ifdef RANGE_AnimationVisibility
SceneObject** GetSceneObject(AnimationComponent*);
float GetTime(JPSGeneralEntity*);
void Submit(AnimationComponent*, void*);

void CheckVisibility(AnimationComponent* self, VisibilityContext* context) {
    if (!context->scene) return;
    if (!self->bounds) return;
    if ((*GetSceneObject(self))->flags & 1) return;
    bool inactive = false;
    Activity* activity = FindActivity(self->owner);
    if (activity && !IsActive(activity)) {
        self->visible = false;
        inactive = true;
    }
    if (inactive) return;
    self->UpdateBounds(0, GetTime(self->owner));
    self->visible = context->test->Visible(self->bounds, 0);
    if (!self->visible && !self->alwaysGenerate) return;
    if (!self->alwaysGenerate && !self->generated) {
        self->pendingPoses = 1;
        self->visible = false;
        return;
    }
    self->bounds->Update(context->test);
    Submit(self, context->scene);
}
#endif

#ifdef RANGE_GenerateAnimationPose
void Generate(BehaviorGraph*, BehaviorContext*, GeneratorOutput*, int, int, float);
void CopyVector(const Vector4*, Vector4*);

inline void ResetTracks(GeneratorOutput* output) {
    int i = 0;
    for (; i < output->buffer->trackCount; ++i) {
        output->buffer->tracks[i].weight = zero;
        output->buffer->tracks[i].flags &= ~1u;
        if (output->buffer->tracks[i].flags & 6)
            output->buffer->tracks[i].count = 0;
    }
}

void Pose(AnimationComponent* self) {
    if (!self->visible && self->pendingPoses <= 0 && !self->alwaysGenerate) return;
    if (!self->output) return;
    self->generated = true;
    if (self->pendingPoses > 0) --self->pendingPoses;

    ResetTracks(self->output);
    Generate(self->graph, self->context, self->output, 1, 0, zero);
    self->poseReady = true;
    TrackBuffer* buffer = self->output->buffer;
    const char* data = reinterpret_cast<const char*>(buffer) + buffer->tracks[0].dataOffset;
    CopyVector(reinterpret_cast<const Vector4*>(data), &self->root);
}
#endif

#ifdef RANGE_PropagatePose
struct Transforms { BoneTransform* data; };
BoneTransform* TransformAt(Transforms* transforms, int index) {
    return &transforms->data[index];
}
#endif

#ifdef DRAFT_InvalidateChildren
void SyncLocal(PoseState*, int);
void InvalidateChildren(PoseState* pose, int parent) {
    int end = pose->rig->boneCount;
    for (int i = parent + 1; i < end; ++i) {
        int candidate = pose->rig->parents[i];
        if (candidate != parent) continue;
        if (pose->flags[i] & 2) SyncLocal(pose, i);
        pose->flags[i] = 1;
        pose->localInSync = false;
    }
}
#endif
}

template<class T> struct PoseArray {
    T* data;
    int size;
    unsigned capacityFlags;

    int Capacity() const { return capacityFlags & 0x3fffffff; }
    void Reset() {
        data = 0;
        size = 0;
        capacityFlags = 0x80000000;
    }
    void Grow(int count) {
        Heap* heap = GetMemoryRouter()->heap;
        if (Capacity() < count) {
            int doubled = Capacity() * 2;
            ReserveArray(heap, this, count < doubled ? doubled : count, sizeof(T));
        }
    }
    void Clear() {
        Heap* heap = GetMemoryRouter()->heap;
        size = 0;
        if (!(capacityFlags & 0x80000000))
            heap->FreeBuffer(data, Capacity(), sizeof(T));
        data = 0;
        capacityFlags = 0x80000000;
    }
};

typedef PoseArray<BoneTransform> TransformArray;
typedef PoseArray<float> Weights;
typedef PoseArray<unsigned> PoseValues;

template<class T> inline T* DestroyArray(T* array, int release) {
    if (array) {
        array->Clear();
        if (release > 0 && array) GetMemoryRouter()->heap->FreeBlock(array, sizeof(T));
    }
    return array;
}

extern "C" {
#ifdef RANGE_ReleasePoseArrays
void FreeContext(void* block) {
    if (block) GetMemoryRouter()->heap->FreeBlock(block, 0x38);
}
TransformArray* DestroyTransforms(TransformArray* array, int release) {
    return DestroyArray(array, release);
}
PoseValues* DestroyValues(PoseValues* array, int release) {
    return DestroyArray(array, release);
}
#endif

#ifdef RANGE_PoseArrays
inline void Fill(float* start, int added, const float& initial) {
    for (int i = 0; i < added; ++i) start[i] = initial;
}
void ResizeWeights(Weights* array, int count, const float& initial) {
    array->Grow(count);
    Fill(array->data + array->size, count - array->size, initial);
    array->size = count;
}
void ReserveValues(PoseValues* array, int count) {
    Heap* heap = GetMemoryRouter()->heap;
    if (array->Capacity() < count) ReserveArray(heap, array, count, sizeof(unsigned));
}
void ResizeValues(PoseValues* array, int count) {
    array->Grow(count);
    array->size = count;
}
void ResizeTransforms(TransformArray* array, int count) {
    array->Grow(count);
    array->size = count;
}
int ValueCount(PoseValues* array) { return array->size; }
PoseValues* InitValues(PoseValues* array) { array->Reset(); return array; }
void SetFlag(bool* flag, bool value) { *flag = value; }
TransformArray* InitTransforms(TransformArray* array) { array->Reset(); return array; }
Weights* InitWeights(Weights* array) { array->Reset(); return array; }
#endif
}
