#include "Entities/GeneralEntityView.h"
#include "Components/ComponentProperties.h"

struct SceneType {
    const char* name;
    const SceneType* base;
};

struct SceneObject : Unresolved<8, 0x10> {
    virtual const SceneType* GetType() const = 0;
};

struct JigsawNode : SceneObject {
    char unknown04[0xDC];
    unsigned pieceCount;
};

struct PhysicsJigsaw {
    char unknown00[0x28];
    JPSGeneralEntity* owner;
    char unknown2C[0x58];
    unsigned pending;
    float previousPainted;
    bool changed;
    char unknown8D;
    bool hasPendingChanges;
};

struct SceneGraph;
extern "C" {
extern const SceneType jigsawType;
SceneGraph* GetSceneGraph(EntityView*);
SceneObject** GetSceneObject(SceneGraph*);
void BaseUpdate(PhysicsJigsaw*);
void ProcessChanges(PhysicsJigsaw*);

inline bool IsJigsaw(const SceneObject* object) {
    for (const SceneType* type = object->GetType(); type; type = type->base)
        if (type == &jigsawType) return true;
    return false;
}

inline JigsawNode* FindRoot(PhysicsJigsaw* self) {
    SceneObject* root = *GetSceneObject(GetSceneGraph(self->owner));
    if (!root) return 0;
    return IsJigsaw(root) ? static_cast<JigsawNode*>(root) : 0;
}

#ifdef RANGE_JigsawRoot
JigsawNode* GetJigsawRoot(PhysicsJigsaw* self) {
    return FindRoot(self);
}
#endif

#ifdef RANGE_JigsawReset
void ResetJigsaw(PhysicsJigsaw* self) {
    BaseUpdate(self);
    if (self->hasPendingChanges) ProcessChanges(self);
    self->pending = 0;
    self->changed = false;
}
#endif

#ifdef RANGE_JigsawRefresh
void UpdateParts(JigsawNode*);
void RefreshJigsaw(PhysicsJigsaw* self) {
    JigsawNode* root = FindRoot(self);
    if (root) UpdateParts(root);
}
#endif

struct JigsawProperties {
    PropertyDescriptor* slots[11];
};
extern JigsawProperties descriptors;
struct CollisionBody;
struct JigsawIdentity : Unresolved<8, 0x100> { char unknown04[8]; };
struct JigsawLifecycle : Unresolved<0x100, 0x1F0, JigsawIdentity> {};
struct JigsawEvents : Unresolved<0x1F0, 0x2E0, JigsawLifecycle> {};
struct JigsawBase : Unresolved<0x2E0, 0x368, JigsawEvents> {
    virtual CollisionBody* GetBody(int) = 0;
};
struct JigsawComponentView : JigsawBase, ComponentProperties {};
#ifdef RANGE_JigsawClear
void ClearJigsawProperties(JigsawComponentView* self) {
    PropertyByte changed = 0;
    self->SetElementCount(&descriptors.slots[1]->fields[0], 0, &changed);
    changed = 0;
    self->SetElementCount(&descriptors.slots[2]->fields[0], 0, &changed);
    changed = 0;
    self->SetElementCount(&descriptors.slots[3]->fields[0], 0, &changed);
    changed = 0;
    self->SetElementCount(&descriptors.slots[7]->fields[0], 0, &changed);
}
#endif

#ifdef RANGE_JigsawCreate
struct AllocationTag { unsigned id; };
void* NiNewObject(unsigned, AllocationTag*);
JigsawComponentView* ConstructJigsaw(void*, JigsawComponentView*);
ComponentProperties* CreateJigsaw(void*, ComponentProperties* source) {
    AllocationTag tag = {0};
    void* storage = NiNewObject(0x90, &tag);
    JigsawComponentView* result = static_cast<JigsawComponentView*>(storage);
    if (result) result = ConstructJigsaw(result, static_cast<JigsawComponentView*>(source));
    return result;
}
#endif

struct CollisionBody {
    char unknown00[8];
    void* world;
    char unknown0C[0x20];
    unsigned filter;
};
#ifdef RANGE_JigsawSystem
extern PropertyDescriptor* filterProperties[];
bool ApplyCollisionFilter(JigsawComponentView*, int, int, int, int, unsigned, unsigned);
bool SetCollisionFilterSystemInfo(JigsawComponentView* self, int system, int subsystem, int exclude) {
    unsigned filter = self->GetBody(0)->filter;
    int layer = 0;
    self->ReadInt(&filterProperties[1]->fields[0], &layer, 0);
    return ApplyCollisionFilter(self, layer, system, subsystem, exclude, (filter >> 15) & 1, (filter >> 16) & 1);
}
#endif
}
