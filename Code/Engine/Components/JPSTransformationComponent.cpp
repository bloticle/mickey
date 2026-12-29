#include "ReferenceCount.h"
#include "Entities/ActorView.h"
#include "Entities/EntityLookup.h"
#include "Entities/ChildList.h"

struct AttachedHandles {
    Handle* data;
    unsigned short count, capacity;
};
struct Listener;
struct BoneTarget : ReferenceCounted {
    unsigned references;
};
struct BoneAttachment {
    char transform[0x34];
    BoneTarget* target;
    int index;
};
struct ParentLink {
    char unknown00[0x1C];
    JPSGeneralEntity* owner;
    unsigned char reserved : 4;
    unsigned char loading : 1;
    char unknown21[0x8F];
    char parent[8];
    char bone[0x28];
    AttachedHandles attached;
    char transform[0x34];
    BoneAttachment* attachment;
    int taskGroup;
    bool dirty, initialized;
    bool changed[3];
    Listener* first;
    Listener* second;
};
struct Follower : Disableable {
    virtual bool Disabled() = 0;
};

extern "C" {
int FindHandle(AttachedHandles*, const Handle&);
void RemoveHandle(AttachedHandles*, unsigned);
void InsertHandle(AttachedHandles*, unsigned short, const Handle&);
void AddAttached(ParentLink*, const Handle&);
void RemoveAttached(ParentLink*, const Handle&);
JPSGeneralEntity* const& ReadParent(const void*);
JPSGeneralEntity* const& GetTarget(ParentLink*);
void WriteParent(void*, JPSGeneralEntity* const&);
void SetParent(ParentLink*, JPSGeneralEntity* const&);
ParentLink* GetParentLink(EntityView*);
void AddChild(ChildList*, EntityView*);
void RemoveChild(ChildList*, EntityView*);
bool SetupParent(ParentLink*, bool);
void OnEntityAttached(EntityView*, EntityView*);
void ClearParent(ParentLink*);
bool AllowedToTakeRuntimeParentEntity(ParentLink*, JPSGeneralEntity*);
const Name& GetBoneAttachName(ParentLink*);
void WriteBoneName(void*, const Name&);
void SetBoneAttachName(ParentLink*, const Name&);
int GetTaskGroup(JPSGeneralEntity*);
void UpdateAttachedEntityTaskGroups(JPSGeneralEntity*, int, int, bool);
void* GetIncompatibleComponent(EntityView*);
Follower* GetFollower(EntityView*);
unsigned OwnerGroup(JPSGeneralEntity*);
void ClearAttachmentListeners(ParentLink*);
void Detach(BoneAttachment*);
void RefreshAttachment(ParentLink*, bool);
void ResetTransform(void*);
void UpdateWorldTransform(ParentLink*, bool);

inline int IndexOf(AttachedHandles* handles, const Handle& target, unsigned count) {
    for (unsigned short i = 0; i < count; ++i) {
        unsigned id = handles->data[i].id;
        if (id == target.id) return i;
    }
    return -1;
}

#ifdef RANGE_AttachHandle
void AddAttached(ParentLink* self, const Handle& target) {
    unsigned count = self->attached.count;
    if (IndexOf(&self->attached, target, count) == -1) {
        if ((int)self->attached.count > 100) ResolveEntity(target);
        InsertHandle(&self->attached, self->attached.count, target);
    }
}
#endif

#ifdef RANGE_DetachHandle
void RemoveAttached(ParentLink* self, const Handle& target) {
    int index = FindHandle(&self->attached, target);
    if (index >= 0) RemoveHandle(&self->attached, index);
}

void RemoveHandle(AttachedHandles* handles, unsigned slot) {
    unsigned index = (unsigned short)slot;
    unsigned short last = handles->count - 1;
    handles->count = last;
    if (index != last) handles->data[(unsigned short)index] = handles->data[last];
}

int FindHandle(AttachedHandles* handles, const Handle& target) {
    return IndexOf(handles, target, handles->count);
}
#endif

#ifdef RANGE_AssignParent
void SetParent(ParentLink* self, JPSGeneralEntity* const& parent) {
    if (!self->loading) {
        JPSGeneralEntity* previous = ReadParent(self->parent);
        if (parent == previous) return;
        if (!AllowedToTakeRuntimeParentEntity(self, parent)) return;
        if (previous) ClearParent(self);
        WriteParent(self->parent, parent);
        if (parent) {
            ParentLink* link = GetParentLink(parent);
            AddAttached(link, HandleFor(self->owner));
        }
        ChildList* children = GetChildren(parent);
        if (children) AddChild(children, self->owner);
        if (SetupParent(self, false)) {
            OnEntityAttached(parent, self->owner);
        } else {
            return;
        }
    } else {
        WriteParent(self->parent, parent);
        ParentLink* link = GetParentLink(parent);
        AddAttached(link, HandleFor(self->owner));
    }
}
#endif

#ifdef RANGE_ParentBone
void SetBoneAttachName(ParentLink* self, const Name& name) {
    if (!self->loading) {
        if (GetBoneAttachName(self).text != name.text) {
            WriteBoneName(self->bone, name);
            SetupParent(self, false);
        }
    } else {
        WriteBoneName(self->bone, name);
    }
}
#endif

#ifdef RANGE_ParentTask
void SetParentWithoutBone(ParentLink* self, JPSGeneralEntity* parent) {
    Name none = {emptyName};
    SetBoneAttachName(self, none);
    ReleaseName(&none);
    SetParent(self, parent);
}

void UpdateTaskGroup(ParentLink* self) {
    JPSGeneralEntity* parent = GetTarget(self);
    int old = self->taskGroup;
    if (parent) self->taskGroup = GetTaskGroup(parent) + 1;
    else self->taskGroup = 0;
    if (old != self->taskGroup)
        UpdateAttachedEntityTaskGroups(self->owner, old, self->taskGroup, true);
}
#endif

#ifdef RANGE_ParentClear
void ClearParent(ParentLink* self) {
    if (GetTarget(self)) {
        ChildList* children = GetChildren(GetTarget(self));
        if (children) RemoveChild(children, self->owner);
        ClearAttachmentListeners(self);
        if (self->attachment) Detach(self->attachment);
        self->changed[0] = false;
        self->changed[1] = false;
        self->changed[2] = false;
        RefreshAttachment(self, false);
        ResetTransform(self->transform);
        UpdateWorldTransform(self, true);
        ParentLink* parent = GetParentLink(GetTarget(self));
        RemoveAttached(parent, HandleFor(self->owner));
    }
}
#endif

#ifdef RANGE_ParentPermission
bool AllowedToTakeRuntimeParentEntity(ParentLink* self, JPSGeneralEntity* parent) {
    if (parent) {
        JPSGeneralEntity* owner = self->owner;
        if (!owner) return true;
        if (GetIncompatibleComponent(owner)) return false;
        Follower* follower = GetFollower(owner);
        if (follower && !follower->Disabled()) return false;
        unsigned group = OwnerGroup(owner);
        if (group != OwnerGroup(parent)) {
            Handle player = world->player;
            EntityView* entity = ResolveEntity(player);
            if (self->owner != entity && parent != entity) return false;
        }
    }
    return true;
}
#endif

void IncRef(Listener*);
void DecRef(Listener*);

#ifdef RANGE_ParentListeners
void SetAttachmentListeners(ParentLink* self, Listener* first, Listener* second) {
    self->first = first;
    IncRef(first);
    self->second = second;
    IncRef(second);
}

void ClearAttachmentListeners(ParentLink* self) {
    if (self->first) {
        DecRef(self->first);
        self->first = 0;
    }
    if (self->second) {
        DecRef(self->second);
        self->second = 0;
    }
}
#endif

inline void SetBoneTarget(BoneAttachment* bone, BoneTarget* next) {
    BoneTarget* old = bone->target;
    if (old != next) {
        if (old && !DecrementReference(old->references))
            old->DeleteThis();
        BoneTarget* target = next;
        bone->target = target;
        if (target) IncrementReference(target->references);
    }
}

#ifdef RANGE_ParentDetachBone
void Detach(BoneAttachment* bone) {
    SetBoneTarget(bone, 0);
    bone->index = -1;
    ResetTransform(bone->transform);
}

BoneAttachment* InitBoneAttachment(BoneAttachment* bone) {
    BoneTarget* target = 0;
    bone->target = target;
    if (target) IncrementReference(target->references);
    Detach(bone);
    return bone;
}
#endif
}
