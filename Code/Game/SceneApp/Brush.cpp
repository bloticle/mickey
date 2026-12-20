// Partial source. Unmatched methods are isolated at the end of this file.
#if !(defined(DRAFT_BrushStreamUpdate))
// Recovered brush methods. Range selectors preserve the original REL link order.
// Input, motion and stream selection share the first block.
#if defined(RANGE_Brush) || defined(RANGE_BrushIndex) || defined(RANGE_BrushHandle)
// SEME4Q REL .text 0xA94F8..0xA9704. Partial layouts only.
struct BrushInputName { const char* interned; };
struct BrushEvent { unsigned short id; };
struct BrushSetting {
    unsigned char unknown[0x1C];
    float value;
};
struct MotionContext {
    unsigned char unknown[0x210];
    bool flag210;
    unsigned char unknown211[0x3A4 - 0x211];
    unsigned int state3A4;
    unsigned char unknown3A8[4];
    bool flag3AC;
};
struct Brush {
    unsigned char unknown00[0x14];
    unsigned int streamSelector;
    unsigned char unknown18[0x5C - 0x18];
    unsigned int flags;
    unsigned char unknown60[0x88 - 0x60];
    MotionContext* motion;
    unsigned char unknown8C[8];
    BrushSetting* setting94;
    unsigned char unknown98[0xBC - 0x98];
    BrushInputName startPaint, startPaintInstant, endPaint, startThinner, endThinner;
    unsigned char unknownD0[0x148 - 0xD0];
    BrushSetting* setting148;
};

#if !defined(BRUSH_STREAM)
enum BrushFlags { PaintHeld = 4, ThinnerHeld = 8 };

extern "C" {
unsigned int Brush_GetField14(const Brush* brush) {
    return brush->streamSelector;
}

bool Brush_ProcessInput(Brush* brush, const BrushInputName& input, float, float) {
    if (input.interned == brush->startPaint.interned) {
        brush->flags |= PaintHeld;
        return true;
    }
    if (input.interned == brush->startThinner.interned) {
        brush->flags |= ThinnerHeld;
        return true;
    }
    if (input.interned == brush->endPaint.interned) {
        brush->flags &= ~PaintHeld;
        return true;
    }
    if (input.interned == brush->endThinner.interned) {
        brush->flags &= ~ThinnerHeld;
        return true;
    }
    return false;
}

bool Brush_ShouldBeBrushingInMotionState(const Brush* brush, int state) {
    switch (state) {
    case 0: return brush->motion->state3A4 == 0;
    case 1: case 2: return true;
    case 3: case 5: case 6: case 7: case 8:
    case 9: case 10: case 11: case 12: return false;
    default: return false;
    }
}

bool Brush_ProcessEvent(Brush* brush, const BrushEvent& event) {
    switch (event.id) {
    case 0x8024:
        brush->flags |= 1;
        return true;
    case 0x8025:
        brush->flags &= ~1u;
        return true;
    case 0x29:
        brush->flags |= 0x10;
        return true;
    default: return false;
    }
}
}

extern "C" {
void SetMotionFlag(MotionContext*, bool);
void SetMotionParameter(MotionContext*, unsigned, float);
void SetMotionValue350(MotionContext*, float);
void Brush_ChangeContext(Brush*, bool);
void Brush_SetupMotionStateVariables(Brush* brush) {
    if (brush->motion) {
        SetMotionFlag(brush->motion, true);
        SetMotionParameter(brush->motion, 1, brush->setting94->value);
        brush->motion->flag210 = true;
        brush->motion->flag3AC = false;
        SetMotionValue350(brush->motion, brush->setting148->value);
    }
}
void Brush_Reset(Brush* brush) {
    Brush_ChangeContext(brush, 0);
    brush->flags &= ~(PaintHeld | ThinnerHeld);
}
}

#else
struct StreamHandle { unsigned int id; };
struct HandleManager;
struct StreamInterface;
struct ProjectileStream;

extern "C" {
extern HandleManager *streamHandleManager;
StreamInterface *ResolveStreamHandle(HandleManager *, const StreamHandle *);
ProjectileStream *CastToProjectileStream(StreamInterface *);

#ifdef STREAM_INDEX
unsigned int Brush_GetBrushStreamIndex(const Brush *brush) {
    return brush->streamSelector != 0;
}
#else
ProjectileStream *Brush_ResolveStream(const StreamHandle *handle) {
    HandleManager *manager = streamHandleManager;
    return CastToProjectileStream(!handle->id ? 0 : ResolveStreamHandle(manager, handle));
}

// Adjacent helper. The receiver's class has not been established.
struct StreamParticipant { unsigned char prefix[0xD1]; unsigned char flags; };
void Brush_SetFlagD1_20(StreamParticipant* participant) {
    participant->flags |= 0x20;
}
#endif
}


#endif
#endif

#ifdef RANGE_BrushContext
struct OwnerPrefix { unsigned char unknown[8]; };
struct EntityView { unsigned char unknown; };
struct BrushOwner : OwnerPrefix, EntityView {};
struct BrushContextView {
    virtual void Unknown08();
    virtual void Unknown0C();
    virtual void Unknown10();
    virtual void Unknown14();
    virtual void Unknown18();
    virtual void Unknown1C();
    virtual void Unknown20();
    virtual void Unknown24();
    virtual void Unknown28();
    virtual void Unknown2C();
    virtual void Unknown30();
    virtual void Unknown34();
    virtual void Unknown38();
    virtual void Unknown3C();
    virtual void Unknown40();
    virtual void Unknown44();
    virtual void Unknown48();
    virtual void Unknown4C();
    virtual bool IsActive() const;
    virtual void Unknown54();
    virtual void Unknown58();
    virtual void Unknown5C();
    virtual void Unknown60();
    virtual void Unknown64();
    virtual void Unknown68();
    virtual void Unknown6C();
    virtual void SetActive(bool);
    unsigned char unknown04[12];
    BrushOwner* owner;
};
struct OwnerComponent;

extern "C" {
void Brush_Start(BrushContextView*);
void Brush_Stop(BrushContextView*);
OwnerComponent* FindOwnerComponent(EntityView*);
void SetOwnerMode(OwnerComponent*, int);

void Brush_ChangeContext(BrushContextView* brush, bool mode) {
    if (mode != brush->IsActive()) {
        brush->SetActive(mode);
        int ownerMode = 0;
        if (mode) {
            Brush_Start(brush);
            ownerMode = 3;
        } else {
            Brush_Stop(brush);
        }
        OwnerComponent* component = FindOwnerComponent(brush->owner);
        if (component)
            SetOwnerMode(component, ownerMode);
    }
}
}
#endif

#ifdef RANGE_BrushCursor
typedef __vec2x32float__ Pair;
struct Vector4 { Pair xy, zw; };
struct Bounds { Vector4 minimum, maximum; };
struct EntityBase { char unknown[8]; };
struct Interface { unsigned int tag; };
struct Entity : EntityBase, Interface {};
struct Setting { char unknown[0x1C]; float value; };
struct Brush {
    virtual void slot08(); virtual void slot0C();
    virtual void slot10(); virtual void slot14();
    virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24();
    virtual void slot28(); virtual void slot2C();
    virtual void slot30(); virtual void slot34();
    virtual void slot38(); virtual void slot3C();
    virtual void slot40(); virtual void slot44();
    virtual void slot48(); virtual void slot4C();
    virtual bool Active();
    char pad04[12];
    Entity* owner;
    unsigned selector;
    char pad18[0x84 - 0x18];
    void* cursor;
    char pad88[4];
    void* context;
    char pad90[0x144 - 0x90];
    Setting* range;
    char pad148[8];
    Setting* scale;
    char pad154[0x16c - 0x154];
    void* modifier;
};
extern "C" {
extern const float zero;
void GetOwnerPose(Interface*,Vector4*);
void CopyPosition(Vector4*,Vector4*);
void MakeBounds(Vector4*, Vector4*, Bounds*);
void SetBounds(void*, Bounds*);
void GetOrigin(Brush*,Vector4*);
void UpdateFromOrigin(void*,Vector4*,int,float,int,int,void*);
void UpdateDefault(void*,int,float,int,int,void*,float);
void Brush_UpdateCursor(Brush* brush) {
    if (!brush->context) return;
    int mode = 1;
    if (!brush->selector) mode = 0;
    if (brush->modifier) {
        Bounds result __attribute__((aligned(16)));
        Vector4 center __attribute__((aligned(16)));
        Vector4 pose __attribute__((aligned(16)));
        GetOwnerPose(brush->owner,&pose);
        CopyPosition(&pose,&center);
        Vector4 scale __attribute__((aligned(16)));
        scale.zw = scale.xy = (Pair)brush->scale->value;
        MakeBounds(&center,&scale,&result);
        SetBounds(brush->modifier,&result);
    }
    if (brush->Active()) {
        Vector4 origin __attribute__((aligned(16)));
        GetOrigin(brush,&origin);
        UpdateFromOrigin(brush->cursor,&origin,mode,brush->range->value,0,1,brush->modifier);
    } else {
        UpdateDefault(brush->cursor,mode,brush->range->value,0,1,brush->modifier,zero);
    }
}
}
#endif

#ifdef RANGE_BrushStop
struct Setting { unsigned char prefix[0x18]; int value; };
struct Animation;
struct Motion {
    char prefix[0x178];
    Animation* animation;
    char unknown17C[0x210-0x17C];
    bool flag210, flag211;
    char unknown212[0x3AC-0x212];
    bool flag3AC;
};
struct BrushStopView {
    char prefix[0x58];
    Setting* setting;
    char unknown5C[0x88-0x5C];
    Motion* motion;
    void* field8C;
    char unknown90[0x120-0x90];
    float field120;
    unsigned effectHandles[2];
    char unknown12C[0x168-0x12C];
    bool flag168;
};
struct Manager { char prefix[0x7C]; void* controller; };
struct Constants { float one, tolerance, zero, epsilon, minimum, maximum; };
extern "C" {
extern const Constants constants;
extern Manager* manager;
extern void* settings;
extern const char strings[];
void ClearControl(void*, unsigned);
void* GetEffect(unsigned*);
void StopEffect(void*,int,int);
void Trigger(Animation*, int);
void SetAnimationFlag(Animation*, int, bool);
Setting* GetSetting(void*,const char*,const char*,float,float);
void SetMotionFlag(Motion*, bool);
void ClearMotionParameter(Motion*,int);
void FinishMotion(Motion*);

void Brush_Stop(BrushStopView* brush) {
    const Constants& values = constants;
    register Animation* anim;
    if (brush->field8C) {
        if (!brush->setting->value)
            ClearControl(manager->controller,8);
        unsigned* effectHandle=brush->effectHandles;
        for (int i=0; i<2; ++i, ++effectHandle) {
            void* effect = GetEffect(effectHandle);
            if (effect) StopEffect(effect,0,0);
        }
    }
    brush->field120 = values.zero;
    if (brush->motion) {
        anim = brush->motion->animation;
        if (anim) {
            Trigger(anim,0x33);
            SetAnimationFlag(anim,0x3A,false);
        }
        // The retail pool stores "CharacterMaintainVelocity" and "false".
        Setting* maintain = GetSetting(settings, strings + 0x8521, strings + 0x53, values.minimum, values.maximum);
        SetMotionFlag(brush->motion, maintain->value != 0);
        brush->motion->flag211 = true;
        ClearMotionParameter(brush->motion,1);
        brush->motion->flag210 = false;
        brush->motion->flag3AC = true;
        FinishMotion(brush->motion);
    }
    brush->flag168 = false;
}
}
#endif

#ifdef RANGE_BrushStreams
// Recovered stream lifetime callbacks. Names are provisional.
struct StreamName { const char* text; };
struct Handle { unsigned int value; };
struct StreamList { Handle* head; Handle* tail; };
struct StreamIterator { StreamList *list; Handle *current; };
struct StreamOwner {
    unsigned char unknown00[0xDC];
    StreamName names[2];
    unsigned char unknownE4[0x170 - 0xE4];
    StreamList streams[2];
};
struct HandleManager;
struct EntityBase { unsigned char unknown[8]; };
struct Component { unsigned int unknown; };
struct StreamEntity : EntityBase, Component {};

extern "C" {
extern HandleManager* streamHandleManager;
void RetainName(StreamName*);
void ReleaseName(StreamName*);
void SetupStreamList(StreamOwner*, StreamName*, StreamList*);
Component* ResolveStreamHandle(HandleManager*, Handle*);
void AdvanceStreamIterator(StreamIterator*);
void ReleaseStreamEntity(void*);
void Brush_ReleaseStreamList(StreamOwner*, StreamList*);

void Brush_SetupStreams(StreamOwner* owner) {
    RetainName(&owner->names[0]);
    StreamName first = owner->names[0];
    SetupStreamList(owner, &first, &owner->streams[0]);
    ReleaseName(&first);
    RetainName(&owner->names[1]);
    StreamName second = owner->names[1];
    SetupStreamList(owner, &second, &owner->streams[1]);
    ReleaseName(&second);
}

void Brush_ReleaseStreams(StreamOwner* owner) {
    Brush_ReleaseStreamList(owner, &owner->streams[0]);
    Brush_ReleaseStreamList(owner, &owner->streams[1]);
}

void Brush_ReleaseStreamList(StreamOwner*, StreamList* list) {
    StreamIterator it;
    it.list = list;
    it.current = 0;
    it.current = list->head;
    while (it.current) {
        Handle h = *it.current;
        HandleManager* manager = streamHandleManager;
        Component* component = !h.value ? 0 : ResolveStreamHandle(manager, &h);
        StreamEntity* entity = static_cast<StreamEntity*>(component);
        if (entity)
            ReleaseStreamEntity(entity);
        AdvanceStreamIterator(&it);
    }
}

void Brush_EmptyHook(StreamOwner*) {}
}
#endif

#ifdef RANGE_BrushStreamSetup
// SEME4Q REL 1 0xAA8CC..0xAA9E8. List and handle layouts are partial.
#pragma use_lmw_stmw on
struct Brush;
struct StreamName { const char* text; };
struct EntityBase { char unknown[8]; };
struct Interface { unsigned int tag; };
struct Entity : EntityBase, Interface {};
struct EntityManager { char unknown[0x8c]; unsigned int field8C; };
struct Handle {
    unsigned int value;
    Handle() : value(0) {}
    Handle(const Handle& h) : value(h.value) {}
};
struct Node { Handle handle; Node* next; Node* prev; };
struct StreamList { Node* head; Node* tail; };
struct Allocator {};
extern "C" {
extern EntityManager* streamHandleManager;
extern const char streamDefaults[];
void* FindStreamTemplate(EntityManager*, const char*);
Entity* CloneStream(Brush*, void*, const void*, int, int);
Handle MakeHandle(EntityManager*, Interface*);
void AppendFirst(StreamList*, const Handle*);
Node* AllocateNode(Allocator*, unsigned int, unsigned int*);

inline void Append(StreamList* list, const Handle& handle) {
    if (!list->head) {
        AppendFirst(list, &handle);
    } else {
        unsigned int hint = 0;
        Allocator allocator = {};
        Node* node = AllocateNode(&allocator, sizeof(Node), &hint);
        if (node) {
            node->handle = handle;
            node->next = 0;
            node->prev = 0;
        }
        list->tail->next = node;
        list->tail->next->prev = list->tail;
        list->tail = list->tail->next;
    }
}

inline Handle GetHandle(EntityManager* manager, Interface* stream) {
    if (!stream) return Handle();
    return MakeHandle(manager, stream);
}

void Brush_SetupStreamList(Brush* brush, const StreamName* name, StreamList* list) {
    void* source = FindStreamTemplate(streamHandleManager, name->text);
    for (int i = 0; i < 8; ++i) {
        Interface* stream = CloneStream(brush, source, streamDefaults, 0,
                                       streamHandleManager->field8C == 0);
        EntityManager* manager = streamHandleManager;
        Append(list, GetHandle(manager, stream));
    }
}
}
#endif

#ifdef RANGE_BrushClone
// SEME4Q REL 1 0xAA7E0..0xAA8CC. Component identities provisional.
struct EntityBase { char unknown[8]; };
struct Interface { unsigned int tag; };
struct Entity : EntityBase, Interface {};
struct Brush { char unknown[0x10]; Entity* owner; };
struct EntityManager;
typedef void (*ReleaseCallback)(Entity*);
struct PrimaryComponent { char unknown[0x140]; ReleaseCallback release; };
struct SecondaryComponent;
struct ThirdComponent;

extern "C" {
extern EntityManager* streamHandleManager;
Entity* CloneBrushEntity(EntityManager*, Interface*, void*, const void*, int, int, int, int);
PrimaryComponent* GetPrimaryComponent(Interface*);
SecondaryComponent* GetSecondaryComponent(Interface*);
ThirdComponent* GetThirdComponent(Interface*);
void ReleaseStreamEntity(Entity*);
void SetSecondaryCallback(SecondaryComponent*, ReleaseCallback);
void SetThirdCallback(ThirdComponent*, ReleaseCallback);

Entity* CloneStream(Brush* brush, void* source, const void* position, int option, int mode) {
    Entity* clone = CloneBrushEntity(streamHandleManager, brush->owner, source,
                                     position, option, mode, 0, 1);
    if (PrimaryComponent* primary = GetPrimaryComponent(clone))
        primary->release = ReleaseStreamEntity;
    if (SecondaryComponent* secondary = GetSecondaryComponent(clone))
        SetSecondaryCallback(secondary, ReleaseStreamEntity);
    if (ThirdComponent* third = GetThirdComponent(clone))
        SetThirdCallback(third, ReleaseStreamEntity);
    return clone;
}
}
#endif

#ifdef RANGE_BrushRelease
// SEME4Q REL 1 0xA9DEC..0xAA030. Unknown virtual slots retain their offsets.
struct Entity;
struct Interface { unsigned tag; };
struct ComponentBase { char unknown[8]; };
struct Component : ComponentBase, Interface { char pad0C[0x58-0xC]; unsigned char flag58; };
struct Handle { unsigned int value; };
struct Name { const char* text; Name(const Name&); Name(const char* p): text(p) {} };
struct Manager { char pad[0x68]; Handle player; };
struct Brush { char pad[0x134]; Handle paint, thinner; };
struct EntityBase {
    virtual void slot08();
    virtual void slot00C(); virtual void slot010(); virtual void slot014(); virtual void slot018();
    virtual void slot01C(); virtual void slot020(); virtual void slot024(); virtual void slot028();
    virtual void slot02C(); virtual void slot030(); virtual void slot034(); virtual void slot038();
    virtual void slot03C(); virtual void slot040(); virtual void slot044(); virtual void slot048();
    virtual void slot04C(); virtual void slot050(); virtual void slot054(); virtual void slot058();
    virtual void slot05C(); virtual void slot060(); virtual void slot064(); virtual void slot068();
    virtual void slot06C(); virtual void slot070(); virtual void slot074(); virtual void slot078();
    virtual void slot07C(); virtual void slot080(); virtual void slot084(); virtual void slot088();
    virtual void slot08C(); virtual void slot090(); virtual void slot094(); virtual void slot098();
    virtual void slot09C(); virtual void slot0A0(); virtual void slot0A4(); virtual void slot0A8();
    virtual void slot0AC(); virtual void slot0B0(); virtual void slot0B4(); virtual void slot0B8();
    virtual void slot0BC(); virtual void slot0C0(); virtual void slot0C4(); virtual void slot0C8();
    virtual void slot0CC(); virtual void slot0D0(); virtual void slot0D4(); virtual void slot0D8();
    virtual void slot0DC(); virtual void slot0E0(); virtual void slot0E4(); virtual void slot0E8();
    virtual void slot0EC(); virtual void slot0F0(); virtual void slot0F4(); virtual void slot0F8();
    virtual void slot0FC(); virtual void slot100(); virtual void slot104(); virtual void slot108();
    virtual void slot10C(); virtual void slot110(); virtual void slot114(); virtual void slot118();
    virtual void slot11C(); virtual void slot120(); virtual void slot124(); virtual void slot128();
    virtual void slot12C(); virtual void slot130(); virtual void slot134(); virtual void slot138();
    virtual void slot13C(); virtual void slot140(); virtual void slot144(); virtual void slot148();
    virtual void slot14C(); virtual void slot150(); virtual void slot154(); virtual void slot158();
    virtual void slot15C(); virtual void slot160(); virtual void slot164(); virtual void slot168();
    virtual void slot16C(); virtual void slot170(); virtual void slot174(); virtual void slot178();
    virtual void slot17C(); virtual void slot180(); virtual void slot184(); virtual void slot188();
    virtual void slot18C(); virtual void slot190(); virtual void slot194(); virtual void slot198();
    virtual void slot19C(); virtual void slot1A0(); virtual void slot1A4(); virtual void slot1A8();
    virtual void slot1AC(); virtual void slot1B0(); virtual void slot1B4(); virtual void slot1B8();
    virtual void slot1BC(); virtual void slot1C0(); virtual void slot1C4(); virtual void slot1C8();
    virtual void slot1CC(); virtual void slot1D0(); virtual void slot1D4(); virtual void slot1D8();
    virtual void slot1DC(); virtual void slot1E0(); virtual void slot1E4(); virtual void slot1E8();
    virtual void slot1EC(); virtual void slot1F0(); virtual void slot1F4(); virtual void slot1F8();
    virtual void slot1FC(); virtual void slot200(); virtual void slot204(); virtual void slot208();
    virtual void slot20C(); virtual void slot210(); virtual void slot214(); virtual void slot218();
    virtual void slot21C(); virtual void slot220(); virtual void slot224();
    virtual Name GetName();
    char pad04[4];
};
struct Entity : EntityBase, Interface {
    char pad0C[0xC];
    Interface** components;
    char pad1C[0xC];
    char lookup[0x1C];
    unsigned char* indices;
};
struct Vector4 { float x,y,z,w; };

extern "C" {
extern Manager* streamHandleManager;
extern unsigned char componentIndex;
extern const char namePool[];
void* GetLookup(void*);
unsigned char LookupIndex(void*, unsigned char);
void ReleaseProjectile(Component*);
Interface* ResolveStreamHandle(Manager*, Handle*);
void* GetPlayerController(Interface*);
const char* Intern(const char*);
Brush* FindBrush(void*, Name*);
void ReleaseName(Name*);
void GetPosition(Interface*, Vector4*);
void SetPosition(Interface*, Vector4*);
void* CastStream(Interface*);
void SetActive(void*, int, int);

#pragma dont_inline on
Component* FindProjectile(Entity* entity);
Component* AsProjectile(Interface* entity) {
    if (!entity) return 0;
    return FindProjectile(static_cast<Entity*>(entity));
}

Component* FindProjectile(Entity* entity) {
    unsigned char id = componentIndex;
    unsigned char slot = entity->indices ? entity->indices[id] : LookupIndex(GetLookup(entity->lookup), id);
    if (slot == 0xff) return 0;
    return static_cast<Component*>(entity->components[slot]);
}

#pragma dont_inline off
void ReleaseStreamEntity(Entity* entity) {
    ReleaseProjectile(AsProjectile(entity));
    Component* projectile = AsProjectile(entity);
    if (projectile && projectile->flag58) {
        Manager* manager = streamHandleManager;
        Handle player = manager->player;
        void* controller = GetPlayerController(!player.value ? 0 : ResolveStreamHandle(manager, &player));
        Interface* effect;
        Brush* brush = 0;
        if (controller) {
            Name name(Intern(namePool + 0x78e0));
            brush = FindBrush(controller, &name);
            ReleaseName(&name);
        }
        Name name = entity->GetName();
        Handle* h = name.text[0] == 'p' ? &brush->paint : &brush->thinner;
        manager = streamHandleManager;
        effect = !h->value ? 0 : ResolveStreamHandle(manager, h);
        ReleaseName(&name);
        if (effect) {
            Vector4 position __attribute__((aligned(16)));
            GetPosition(entity, &position);
            SetPosition(effect, &position);
            void* stream = CastStream(effect);
            if (stream) SetActive(stream, 1, 0);
        }
    }
}
}
#endif

#if defined(RANGE_BrushFacing) || defined(RANGE_BrushOrigin)
#include "BrushAttachment.h"

extern "C" {
int OSDisableInterrupts();
void OSRestoreInterrupts(int);
void RetainName(Name*);
void ReleaseName(Name*);
Interface* LookupPart(Interface*,Name*);
void GetOwnerFacing(Interface*,Basis*);
void* GetSkeleton(Interface*);
void GetJointTransform(void*, const char*, Transform*, int);
void ExtractFacing(const float*,Basis*);
void ExtractOrigin(const float*,Vector4*);
Node* GetRoot(Interface*);
void GetPosition(Interface*,Vector4*);
}

inline void Retain(Node* node) {
    if (node) {
        bool state = OSDisableInterrupts();
        ++node->refs;
        OSRestoreInterrupts(state);
    }
}
inline void Release(Node* node) {
    if (node) {
        bool state = OSDisableInterrupts();
        unsigned remaining = --node->refs;
        OSRestoreInterrupts(state);
        if (!remaining) node->DeleteThis();
    }
}
#endif

#ifdef RANGE_BrushFacing
extern "C" void Brush_GetFacing(Brush* brush, Vector4* out) {
    struct FacingQuery {
        Name name;
        Transform joint;
        Basis facing __attribute__((aligned(16)));
    } query __attribute__((aligned(16)));
    Node* root;
    Node* node;
    RetainName(&brush->brush);
    query.name = brush->brush;
    Interface* part = LookupPart(brush->owner, &query.name);
    ReleaseName(&query.name);
    GetOwnerFacing(brush->owner,&query.facing);
    if (part) {
        if (void* skeleton = GetSkeleton(part)) {
            GetJointTransform(skeleton,brush->nozzle.text,&query.joint,0);
            ExtractFacing(query.joint.rotation,&query.facing);
        } else {
            root = GetRoot(part);
            Retain(root);
            int valid = root != 0;
            if (valid) {
                node = root->Find(brush->nozzle);
                Retain(node);
                int found = node != 0;
                if (found) ExtractFacing(node->world.rotation,&query.facing);
                Release(node);
            }
            Release(root);
        }
    }
    const Vector4& forward = query.facing.forward;
    out->xy = forward.xy;
    out->zw = forward.zw;
}
#endif

#ifdef RANGE_BrushOrigin
inline Node* Acquire(Node* node) { Retain(node); return node; }

extern "C" void Brush_GetBrushOriginPos(Brush* brush,Vector4* out) {
    Node* node;
    Node* root;
    RetainName(&brush->brush);
    Name name = brush->brush;
    Interface* part = LookupPart(brush->owner,&name);
    ReleaseName(&name);
    if (part) {
        if (void* skeleton = GetSkeleton(part)) {
            Transform joint;
            GetJointTransform(skeleton,brush->nozzle.text,&joint,0);
            ExtractOrigin(joint.translation,out);
        } else {
            root = Acquire(GetRoot(part));
            if (root) {
                node = Acquire(root->Find(brush->nozzle));
                if (node) ExtractOrigin(node->world.translation,out);
                else GetPosition(brush->owner,out);
                Release(node);
            } else GetPosition(brush->owner,out);
            Release(root);
        }
    } else GetPosition(brush->owner,out);
}
#endif

#elif defined(DRAFT_BrushStreamUpdate)

// Unmatched. Excluded from retail builds and progress totals.
// SEME4Q module 1 .text 0xA8990..0xA8D84. Draft, not yet byte-matched.
typedef __vec2x32float__ Pair;
struct Vector4 {
    union { struct { Pair xy, zw; }; struct { float x, y, z, w; }; };
};
struct EntityBase { char pad[8]; };
struct Interface { unsigned int tag; };
struct Entity : EntityBase, Interface {};
struct Stream;
struct Manager;
struct Handle { unsigned int id; };
struct Name { const char* text; };
struct FloatSetting { char pad[0x1c]; float value; };
struct IntSetting { char pad[0x18]; int value; };
struct Owner { char pad[0x1c]; Entity *entity; };
struct Pose { char pad[0x60]; Vector4 target; };
struct Brush {
    virtual void unknown08();
    virtual void unknown0C();
    virtual void unknown10();
    virtual void unknown14();
    virtual void unknown18();
    virtual void unknown1C();
    virtual void unknown20();
    virtual void unknown24();
    virtual void unknown28();
    virtual void unknown2C();
    virtual void unknown30();
    virtual void unknown34();
    virtual void unknown38();
    virtual void unknown3C();
    virtual void unknown40();
    virtual void unknown44();
    virtual void unknown48();
    virtual void unknown4C();
    virtual void unknown50();
    virtual void unknown54();
    virtual void unknown58();
    virtual void unknown5C();
    virtual void unknown60();
    virtual void unknown64();
    virtual void unknown68();
    virtual void unknown6C();
    virtual void unknown70();
    virtual float getRate(void*, unsigned, int);
    char pad04[0x10];
    unsigned selector;
    char pad18[0x2c];
    char budget[0x40];
    Pose* pose;
    char pad88[4];
    Owner* owner;
    void* meter;
    char pad94[0xc];
    IntSetting* projectileCount;
    char padA4[0x40];
    Name magicBrush;
    char padE8[0x2c];
    char streamState[0xc];
    float multiplier;
    Handle streams[2];
    int countdown;
    int lastIndex;
    char pad134[8];
    FloatSetting* interval;
    char pad140[0xc];
    FloatSetting* verticalOffset;
    char pad150[4];
    float elapsed;
    float ProjectileInterval() const { return interval->value; }
};

extern "C" {
extern Manager* streamHandleManager;
extern const float constants[];
extern const char namePool[];
void UpdateStreamState(void*, unsigned, int);
int Brush_GetBrushStreamIndex(Brush*);
Interface* ResolveStreamHandle(Manager*, Handle*);
void RetainName(Name*);
void ReleaseName(Name*);
void* LookupPart(Interface*, Name*);
void* AsBrushPart(void*);
const char* Intern(const char*);
Entity* LookupNamedEntity(void*, Name*);
void AssignHandle(Handle*, Manager*, Interface*);
void* AsStreamProperty(Interface*);
void SetStreamProperty(void*, Name*);
void AdjustTarget(Brush*, Vector4*);
void GetOrigin(Brush*, Vector4*);
void SetPosition(Interface*, Vector4*);
float Length(Vector4*);
void Scale(Vector4*, const float&);
void SetDirection(Interface*, Vector4*, float);
Stream* Brush_ResolveStream(Handle*);
void SetActive(Stream*, int, int);
Stream* CastToProjectileStream(Interface*);
void ResetStream(Stream*);
int CheckMeter(void*, unsigned, float, int);
void SpawnProjectile(Brush*, Vector4*, Vector4*, int);

void Brush_UpdateStream(Brush* brush, float dt) {
    const float* values = constants;
    UpdateStreamState(brush->streamState, brush->selector != 0, 1);
    brush->multiplier = values[0];
    int index = Brush_GetBrushStreamIndex(brush);

    Manager* manager = streamHandleManager;
    int invalid = brush->streams[index].id == 0;
    Interface* current = invalid ? 0 : ResolveStreamHandle(manager, &brush->streams[index]);
    if (!current) {
        RetainName(&brush->magicBrush);
        Name partName = brush->magicBrush;
        void* part = LookupPart(brush->owner->entity, &partName);
        ReleaseName(&partName);
        void* source = AsBrushPart(part);
        if (source) {
            Name name = { Intern(index == 0 ? namePool + 0x761d : namePool + 0x7629) };
            current = LookupNamedEntity(source, &name);
            ReleaseName(&name);
            Handle found;
            Manager* handles = streamHandleManager;
            if (!current) found.id = 0;
            else AssignHandle(&found, handles, current);
            brush->streams[index] = found;
        }
        void* property = AsStreamProperty(current);
        if (property) {
            Name empty = { 0 };
            SetStreamProperty(property, &empty);
        }
    }
    Vector4 target __attribute__((aligned(16)));
    Vector4 origin __attribute__((aligned(16)));
    const Vector4& initial = brush->pose->target;
    target.xy = initial.xy;
    target.zw = initial.zw;
    AdjustTarget(brush, &target);
    float offset = brush->verticalOffset->value;
    target.y = target.y + offset;
    GetOrigin(brush, &origin);
    if (current) {
        SetPosition(current, &origin);
        Vector4 direction __attribute__((aligned(16)));
        direction.xy = target.xy - origin.xy;
        direction.zw = target.zw - origin.zw;
        union { Pair pair; float lanes[2]; } squared;
        Pair xySquared = direction.xy * direction.xy;
        squared.pair = direction.zw * direction.zw + xySquared;
        if (squared.lanes[0] + squared.lanes[1] > values[0x364 / 4]) {
            float length = Length(&direction);
            if (length > values[1]) Scale(&direction, values[0] / length);
            SetDirection(current, &direction, values[2]);
        }
        if (brush->lastIndex != index) {
            if (brush->lastIndex >= 0) {
                Stream* previous = Brush_ResolveStream(&brush->streams[brush->lastIndex]);
                if (previous) SetActive(previous, 0, 0);
            }
            brush->lastIndex = index;
            brush->countdown = 2;
        }
        if (brush->countdown >= -2 && --brush->countdown == 0) {
            Stream* stream = CastToProjectileStream(current);
            ResetStream(stream);
            SetActive(stream, 1, 0);
        }
    }
    float cost = dt * brush->getRate(brush->budget, brush->selector, 1);
    if (brush->meter && !CheckMeter(brush->meter, brush->selector, cost, 1)) return;
    if (brush->countdown <= -2 && brush->elapsed >= brush->ProjectileInterval()) {
        for (int i = 0; i < brush->projectileCount->value; ++i)
            SpawnProjectile(brush, &target, &origin, 1);
        brush->elapsed = values[2];
    } else {
        brush->elapsed += dt;
    }
    if (brush->meter) CheckMeter(brush->meter, brush->selector, cost, 0);
}
}

#endif
