#include "ReferenceCount.h"
#include "Scripting/ScriptContext.h"
#include "Entities/ChildList.h"
#include "Components/ComponentProperties.h"
#include "Entities/EntityLookup.h"

struct EntityTemplate;
struct ErrorInterface;
struct AssetManager;
struct ChildWorld : World {
    char unknown6C[0x20];
    int deferred;
    AssetManager* assets;
    ErrorInterface* errors;
};
struct ChildProperties {
    PropertyDescriptor* templates;
    PropertyDescriptor* children;
    PropertyDescriptor* useManager;
};
struct ChildList : ComponentProperties {
    char unknown2C[4];
    PropertyArray<JPSGeneralEntity*> pending;
    void* manager;
};
// Primary entity dispatch slots. EntityView is a separate interface at +8.
struct ChildIdentity : Unresolved<0x0C, 0x100, EntityBase> {};
struct ChildLifecycle : Unresolved<0x100, 0x1F0, ChildIdentity> {};
struct ChildPropertiesView : Unresolved<0x1F0, 0x2E0, ChildLifecycle> {};
struct ChildInterface : Unresolved<0x2E0, 0x324, ChildPropertiesView> {
    virtual const Name& ChildName() const = 0;
    virtual void Initialize(ErrorInterface*, AssetManager*) = 0;
    virtual void PreAddToWorld(EntityView*, ErrorInterface*, AssetManager*) = 0;
    virtual void AddedToWorld() = 0;
};

inline bool SameChildName(const char* candidate, const char* text) {
    if (candidate == text) return true;
    if (!text || !candidate) return false;
    return CompareNames(candidate, text) == 0;
}

extern "C" {
extern ChildProperties properties;
unsigned FixedString_Length(const Name&);
const char* strchr(const char*, int);
const char* strrchr(const char*, int);
JPSGeneralEntity* CreateChildEntity(ChildList*, ErrorInterface*, AssetManager*, EntityTemplate*, bool);
void RegisterChild(World*, EntityView*);
void InsertChild(PropertyArray<JPSGeneralEntity*>*, unsigned, JPSGeneralEntity* const&);

#ifdef RANGE_ChildLookup
JPSGeneralEntity* FindChild(ChildList* list, const Name& name) {
    if (!FixedString_Length(name)) return 0;
    const char* text = name.text;
    // Qualified names use the last path segment after the bracketed prefix.
    if (*text == '[') {
        text = strchr(text, ']') + 1;
        if (strchr(text, '.')) text = strrchr(text, '.') + 1;
    }

    EntityView* entity = 0;
    unsigned count = CountChildren(list);
    for (unsigned i = 0; i < count; ++i) {
        if ((unsigned char)list->ReadEntity(&properties.children->fields[0], &entity, i) && entity) {
            JPSGeneralEntity* child = static_cast<JPSGeneralEntity*>(entity);
            const char* candidate = reinterpret_cast<ChildInterface*>(child)->ChildName().text;
            if (SameChildName(candidate, text))
                return child;
        }
    }
    return 0;
}

JPSGeneralEntity* ChildAt(ChildList* list, unsigned index) {
    EntityView* entity = 0;
    if (index < CountChildren(list))
        list->ReadEntity(&properties.children->fields[0], &entity, index);
    return static_cast<JPSGeneralEntity*>(entity);
}

unsigned CountChildren(ChildList* list) {
    unsigned count;
    list->GetElementCount(&properties.children->fields[0], &count);
    return count;
}
#endif

#ifdef RANGE_ChildSpawn
JPSGeneralEntity* SpawnChild(ChildList* list, EntityTemplate* source, bool detach) {
    if (!source) return 0;
    ChildWorld* scene = static_cast<ChildWorld*>(world);
    JPSGeneralEntity* child = CreateChildEntity(list, scene->errors, scene->assets, source, detach);
    RegisterChild(world, child);
    return child;
}
#endif

void InitializeChild(ChildList*, ErrorInterface*, AssetManager*, JPSGeneralEntity* const&);

extern void* managerRegistry;
void* FindManager(void*, EntityView*);
EntityTemplate* FindStreamTemplate(World*, const char*);

inline void ReleaseChild(JPSGeneralEntity* child) {
    if (child && !DecrementReference(child->references))
        reinterpret_cast<ReferenceCounted*>(child)->DeleteThis();
}

struct ChildReference {
    JPSGeneralEntity* value;
    ChildReference(JPSGeneralEntity* entity) : value(entity) {
        if (value) IncrementReference(value->references);
    }
    void Release() { ReleaseChild(value); }
    operator JPSGeneralEntity*() const { return value; }
};

#ifdef RANGE_ChildTemplates
void InitializeChildren(ChildList* list, EntityView* owner, ErrorInterface* errors, AssetManager* assets) {
    PropertyByte useManager = 0;
    list->ReadBool(&properties.useManager->fields[0], &useManager, 0);
    if (useManager) list->manager = FindManager(managerRegistry, owner);

    unsigned count = 0;
    list->GetElementCount(&properties.templates->fields[0], &count);
    for (unsigned i = 0; i < count; ++i) {
        Name name = {emptyName};
        list->ReadName(&properties.templates->fields[0], &name, i);
        EntityTemplate* source = FindStreamTemplate(world, name.text);
        if (source) {
            ChildReference child = CreateChildEntity(list, errors, assets, source, false);
            JPSGeneralEntity* argument = child;
            if (argument) {
                bool enabled = OSDisableInterrupts() != 0;
                ++argument->references;
                OSRestoreInterrupts(enabled);
            }
            InitializeChild(list, errors, assets, argument);
            if (argument) {
                bool enabled = OSDisableInterrupts() != 0;
                unsigned remaining = --argument->references;
                OSRestoreInterrupts(enabled);
                if (!remaining) reinterpret_cast<ReferenceCounted*>(argument)->DeleteThis();
            }
            child.Release();
        }
        ReleaseName(&name);
    }
}
#endif

#ifdef RANGE_ChildInitialize
void InitializeChild(ChildList* list, ErrorInterface* errors, AssetManager* assets, JPSGeneralEntity* const& child) {
    if (!static_cast<ChildWorld*>(world)->deferred) {
        InsertChild(&list->pending, list->pending.count, child);
        reinterpret_cast<ChildInterface*>(child)->Initialize(errors, assets);
    }
}
#endif

void PrepareChildren(ChildList*, ErrorInterface*, AssetManager*);
void InitComponent(ChildList*, EntityView*, ErrorInterface*, AssetManager*);
void* FinishManager(void*, void*);
extern const char eventBase[];
void Dispatch(EntityDirectory*, ScriptEvent*, int);
void ClearPending(unsigned char*, JPSGeneralEntity**, unsigned short);

#ifdef RANGE_ChildPrepare
void PrepareChildComponent(ChildList* list, EntityView* owner, ErrorInterface* errors, AssetManager* assets) {
    InitComponent(list, owner, errors, assets);
    PrepareChildren(list, errors, assets);
    list->manager = FinishManager(managerRegistry, list->manager);
}
#endif

// REL 0x312704. The compiler exchanges r30 and r31 in the event loop.
#ifdef DRAFT_ChildPreAdd
void PrepareChildren(ChildList* list, ErrorInterface* errors, AssetManager* assets) {
    if (static_cast<ChildWorld*>(world)->deferred) return;
    int count = list->pending.count;
    for (int i = 0; i < count; ++i) {
        ChildReference child = list->pending.data[(unsigned short)i];
        reinterpret_cast<ChildInterface*>(child.value)->PreAddToWorld(0, errors, assets);
        Handle owner = HandleFor(child.value);
        ScriptEvent event;
        event.dispatch = eventBase;
        event.type = 0x3E;
        event.instigator = owner.id;
        event.activator = 0;
        Dispatch(directory, &event, 0);
        child.Release();
    }
}
#endif

#ifdef RANGE_ChildAdded
void NotifyChildrenAdded(ChildList* list) {
    if (static_cast<ChildWorld*>(world)->deferred) return;
    int count = list->pending.count;
    for (int i = 0; i < count; ++i) {
        ChildReference child = list->pending.data[(unsigned short)i];
        reinterpret_cast<ChildInterface*>(child.value)->AddedToWorld();
        child.Release();
    }
    unsigned char allocator = 0;
    ClearPending(&allocator, list->pending.data, list->pending.count);
    list->pending.count = 0;
}
#endif

struct ParentLink;
void GetPosition(EntityView*, ScriptVector*);
struct Basis { ScriptVector axes[3]; };
void GetRotation(EntityView*, Basis*);
unsigned OwnerGroup(JPSGeneralEntity*);
JPSGeneralEntity* CloneEntity(World*, EntityView*, EntityTemplate*, const ScriptVector*, const Basis*, int, unsigned, int);
ParentLink* GetParentLink(EntityView*);
void SetParent(ParentLink*, JPSGeneralEntity* const&);
void AddChild(ChildList*, EntityView*);

#ifdef RANGE_ChildCreate
JPSGeneralEntity* CreateChildEntity(ChildList* list, ErrorInterface*, AssetManager*, EntityTemplate* source, bool detach) {
    if (!source) return 0;
    JPSGeneralEntity* owner = list->owner;
    Basis rotation;
    ScriptVector position;
    GetPosition(owner, &position);
    GetRotation(owner, &rotation);
    EntityView* view = owner;
    World* scene = world;
    JPSGeneralEntity* child = CloneEntity(scene, view, source, &position, &rotation, 0, OwnerGroup(owner), 1);
    if (!child) return 0;
    ParentLink* link = GetParentLink(child);
    if (!detach) {
        if (!link) AddChild(list, child);
        else SetParent(link, owner);
    } else if (link) {
        SetParent(link, owner);
        SetParent(link, 0);
    }
    return child;
}
#endif

#ifdef RANGE_ChildMembership
void AddChild(ChildList* list, EntityView* child) {
    // Removing a child leaves its slot available for reuse.
    for (unsigned i = 0; i < CountChildren(list); ++i) {
        if (!ChildAt(list, i)) {
            list->WriteEntity(&properties.children->fields[0], child, i);
            return;
        }
    }
    const Name* field = &properties.children->fields[0];
    list->WriteEntity(field, child, CountChildren(list));
}

void RemoveChild(ChildList* list, EntityView* child) {
    for (unsigned i = 0; i < CountChildren(list); ++i) {
        if (ChildAt(list, i) == child)
            list->WriteEntity(&properties.children->fields[0], 0, i);
    }
}
#endif
}
