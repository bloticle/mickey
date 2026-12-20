// Partial source. Unmatched methods are isolated at the end of this file.
#if !(defined(DRAFT_PlayerPickupUpdate) || defined(DRAFT_PlayerPickupAttraction))
#ifdef RANGE_PlayerPickupComponent
// EM1 REL 0x3885A8. Property identities inferred from registration strings,
// matching byte/float access patterns and the EM2 Wii U getter/setter names.
template<class T> struct PickupProperty {
    unsigned unknown;
    T value;
};

extern "C" {
void WriteFloatProperty(PickupProperty<float>*, const float&);
const float& ReadFloatProperty(const PickupProperty<float>*);
void WriteBoolProperty(PickupProperty<bool>*, const bool&);
const bool& ReadBoolProperty(const PickupProperty<bool>*);
}

class PlayerPickupComponent {
public:
    void SetAutoAttracts(const bool& value);
    const bool& GetAutoAttracts() const;
    void SetAutoAttractRadius(const float& value);
    const float& GetAutoAttractRadius() const;
    void SetAutoAttractSpeed(const float& value);
    const float& GetAutoAttractSpeed() const;
    void SetShouldBob(const bool& value);
    const bool& GetShouldBob() const;

private:
    unsigned char unknownBase[0x2C];
    PickupProperty<bool> autoAttracts;
    PickupProperty<float> autoAttractRadius;
    PickupProperty<float> autoAttractSpeed;
    PickupProperty<bool> shouldBob;
};

void PlayerPickupComponent::SetAutoAttracts(const bool& value) {
    WriteBoolProperty(&autoAttracts, value);
}

const bool& PlayerPickupComponent::GetAutoAttracts() const {
    return ReadBoolProperty(&autoAttracts);
}

void PlayerPickupComponent::SetAutoAttractRadius(const float& value) {
    WriteFloatProperty(&autoAttractRadius, value);
}

const float& PlayerPickupComponent::GetAutoAttractRadius() const {
    return ReadFloatProperty(&autoAttractRadius);
}

void PlayerPickupComponent::SetAutoAttractSpeed(const float& value) {
    WriteFloatProperty(&autoAttractSpeed, value);
}

const float& PlayerPickupComponent::GetAutoAttractSpeed() const {
    return ReadFloatProperty(&autoAttractSpeed);
}

void PlayerPickupComponent::SetShouldBob(const bool& value) {
    WriteBoolProperty(&shouldBob, value);
}

const bool& PlayerPickupComponent::GetShouldBob() const {
    return ReadBoolProperty(&shouldBob);
}
#endif

#ifdef RANGE_PlayerPickupTarget
// Target handle and event callbacks, EM1 REL .text 0x38A0F8..0x38A2C0.

struct Entity;
struct World;
struct Handle { unsigned id; Handle() : id(0) {} Handle(const Handle& other) : id(other.id) {} };

struct PickupTargetView {
    char pad[0x5c];
    float delay;
    unsigned char pending;
    char unknown[15];
    Handle target;
};
extern "C" {
extern World* world;
Entity* Resolve(World*, const Handle&);
__declspec(noinline) int Pickup_HasTarget(const PickupTargetView* self) {
    int valid = self->target.id != 0;
    if (valid) {
        World* manager = world;
        Entity* entity = self->target.id == 0 ? 0 : Resolve(manager, self->target);
        valid = entity != 0;
    }
    return valid;
}
__declspec(noinline) void Pickup_SetTarget(PickupTargetView* self, const Handle& handle) { self->target.id = handle.id; }
__declspec(noinline) void Pickup_ClearTarget(PickupTargetView* self) { self->target.id = 0; }
__declspec(noinline) void Pickup_ClearMatchingTarget(PickupTargetView* self, const Handle& target) {
    if (target.id == self->target.id)
        Pickup_ClearTarget(self);
}


Entity* GetOwner(void*);
PickupTargetView* GetPickup(Entity*);
Entity* GetEntity(void*);
int IsValid(Entity*);
Handle MakeHandle(World*, Entity*);
inline Handle GetHandle(World* manager, Entity* entity) {
    if (!entity) return Handle();
    return MakeHandle(manager, entity);
}
__declspec(noinline) void Pickup_Start(void*, void** args) {
    PickupTargetView* self = GetPickup(GetOwner(args[0]));
    if (!Pickup_HasTarget(self)) {
        Entity* entity = GetEntity(args[1]);
        if (IsValid(entity)) {
            World* manager = world;
            Pickup_SetTarget(self, GetHandle(manager, entity));
        }
    }
}
__declspec(noinline) void Pickup_Stop(void*, void* const* args) {
    void* arg = *args;
    PickupTargetView* self = GetPickup(GetOwner(arg));
    if (Pickup_HasTarget(self)) {
        Entity* entity = GetEntity(args[1]);
        World* manager = world;
        Pickup_ClearMatchingTarget(self, GetHandle(manager, entity));
    }
}
__declspec(noinline) void Pickup_SetPendingActivation(PickupTargetView* self, float delay) {
    self->delay = delay;
    self->pending = 1;
}
}
#endif

#elif defined(DRAFT_PlayerPickupUpdate)

// Unmatched. Excluded from retail builds and progress totals.
#pragma fp_contract on
#pragma abi_frame_align_16 off
#pragma use_lmw_stmw on
// REL .text 389694..389C1C draft. Slots and fields named by observed use.
// Positions are read and written as four floats using paired singles.
typedef __vec2x32float__ Pair;
struct Position { Pair xy, zw; };
struct Handle {
    unsigned id;
    Handle() : id(0) {}
    Handle(const Handle& h) : id(h.id) {}
};
struct Entity { virtual void AddReference() = 0; virtual void RemoveReference() = 0; };
struct RefObject { virtual void DeleteThis() = 0; unsigned refs; };
struct Owner : RefObject, Entity {
    // The primary table includes slots from the secondary Entity interface.
    virtual void ownerSlot01C(); virtual void ownerSlot020(); virtual void ownerSlot024(); virtual void ownerSlot028();
    virtual void ownerSlot02C(); virtual void ownerSlot030(); virtual void ownerSlot034(); virtual void ownerSlot038();
    virtual void ownerSlot03C(); virtual void ownerSlot040(); virtual void ownerSlot044(); virtual void ownerSlot048();
    virtual void ownerSlot04C(); virtual void ownerSlot050(); virtual void ownerSlot054(); virtual void ownerSlot058();
    virtual void ownerSlot05C(); virtual void ownerSlot060(); virtual void ownerSlot064(); virtual void ownerSlot068();
    virtual void ownerSlot06C(); virtual void ownerSlot070(); virtual void ownerSlot074(); virtual void ownerSlot078();
    virtual void ownerSlot07C(); virtual void ownerSlot080(); virtual void ownerSlot084(); virtual void ownerSlot088();
    virtual void ownerSlot08C(); virtual void ownerSlot090(); virtual void ownerSlot094(); virtual void ownerSlot098();
    virtual void ownerSlot09C(); virtual void ownerSlot0A0(); virtual void ownerSlot0A4(); virtual void ownerSlot0A8();
    virtual void ownerSlot0AC(); virtual void ownerSlot0B0(); virtual void ownerSlot0B4(); virtual void ownerSlot0B8();
    virtual void ownerSlot0BC(); virtual void ownerSlot0C0(); virtual void ownerSlot0C4(); virtual void ownerSlot0C8();
    virtual void ownerSlot0CC(); virtual void ownerSlot0D0(); virtual void ownerSlot0D4(); virtual void ownerSlot0D8();
    virtual void ownerSlot0DC(); virtual void ownerSlot0E0(); virtual void ownerSlot0E4(); virtual void ownerSlot0E8();
    virtual void ownerSlot0EC(); virtual void ownerSlot0F0(); virtual void ownerSlot0F4(); virtual void ownerSlot0F8();
    virtual void ownerSlot0FC(); virtual void ownerSlot100(); virtual void ownerSlot104(); virtual void ownerSlot108();
    virtual void ownerSlot10C(); virtual void ownerSlot110(); virtual void ownerSlot114(); virtual void ownerSlot118();
    virtual void ownerSlot11C(); virtual void ownerSlot120(); virtual void ownerSlot124(); virtual void ownerSlot128();
    virtual void ownerSlot12C(); virtual void ownerSlot130(); virtual void ownerSlot134(); virtual void ownerSlot138();
    virtual void ownerSlot13C(); virtual void ownerSlot140(); virtual void ownerSlot144(); virtual void ownerSlot148();
    virtual void ownerSlot14C(); virtual void ownerSlot150(); virtual void ownerSlot154(); virtual void ownerSlot158();
    virtual void ownerSlot15C(); virtual void ownerSlot160(); virtual void ownerSlot164(); virtual void ownerSlot168();
    virtual void ownerSlot16C(); virtual void ownerSlot170(); virtual void ownerSlot174(); virtual void ownerSlot178();
    virtual void ownerSlot17C(); virtual void ownerSlot180(); virtual void ownerSlot184(); virtual void ownerSlot188();
    virtual void ownerSlot18C(); virtual void ownerSlot190(); virtual void ownerSlot194(); virtual void ownerSlot198();
    virtual void ownerSlot19C(); virtual void ownerSlot1A0(); virtual void ownerSlot1A4(); virtual void ownerSlot1A8();
    virtual void ownerSlot1AC(); virtual void ownerSlot1B0(); virtual void ownerSlot1B4(); virtual void ownerSlot1B8();
    virtual void ownerSlot1BC(); virtual void ownerSlot1C0(); virtual void ownerSlot1C4(); virtual void ownerSlot1C8();
    virtual void ownerSlot1CC(); virtual void ownerSlot1D0(); virtual void ownerSlot1D4(); virtual void ownerSlot1D8();
    virtual void ownerSlot1DC(); virtual unsigned char IsBlocked();
};
struct ParentComponent;
struct World { char pad[0x68]; Handle player; };
struct Event {
    unsigned short type;
    unsigned target;
    unsigned flags;
    const void* table;
    unsigned source;
};
struct Pickup {
    virtual void slot008(); virtual void slot00C(); virtual void slot010(); virtual void slot014();
    virtual void slot018(); virtual void slot01C(); virtual void slot020(); virtual void slot024();
    virtual void slot028(); virtual void slot02C(); virtual void slot030(); virtual void slot034();
    virtual void slot038(); virtual void slot03C(); virtual void slot040(); virtual void slot044();
    virtual void slot048(); virtual void slot04C(); virtual void slot050(); virtual void slot054();
    virtual void slot058(); virtual void slot05C(); virtual void slot060(); virtual void slot064();
    virtual void slot068(); virtual void slot06C(); virtual void slot070(); virtual void slot074();
    virtual void slot078(); virtual void slot07C(); virtual void slot080(); virtual void slot084();
    virtual void slot088(); virtual void slot08C(); virtual void slot090(); virtual void slot094();
    virtual void slot098(); virtual void slot09C(); virtual void slot0A0(); virtual void slot0A4();
    virtual void slot0A8(); virtual void slot0AC(); virtual void slot0B0(); virtual void slot0B4();
    virtual void slot0B8(); virtual void slot0BC(); virtual void slot0C0(); virtual void slot0C4();
    virtual void slot0C8(); virtual void slot0CC(); virtual void slot0D0(); virtual void slot0D4();
    virtual void slot0D8(); virtual void slot0DC(); virtual void slot0E0(); virtual void slot0E4();
    virtual void slot0E8(); virtual void slot0EC(); virtual void slot0F0(); virtual void slot0F4();
    virtual void slot0F8(); virtual void slot0FC(); virtual void slot100(); virtual void slot104();
    virtual void slot108(); virtual void slot10C(); virtual void slot110(); virtual void slot114();
    virtual void slot118(); virtual void slot11C(); virtual void slot120(); virtual void slot124();
    virtual void slot128(); virtual void slot12C(); virtual void slot130(); virtual void slot134();
    virtual void slot138(); virtual void slot13C(); virtual void slot140(); virtual void slot144();
    virtual void slot148(); virtual void slot14C(); virtual void slot150(); virtual void slot154();
    virtual void slot158(); virtual void slot15C(); virtual void slot160(); virtual void slot164();
    virtual void slot168(); virtual void slot16C(); virtual void slot170(); virtual void slot174();
    virtual void slot178(); virtual void slot17C(); virtual void slot180(); virtual void slot184();
    virtual void slot188(); virtual void slot18C(); virtual void slot190(); virtual void slot194();
    virtual void slot198(); virtual void slot19C(); virtual void slot1A0(); virtual void slot1A4();
    virtual void slot1A8(); virtual void slot1AC(); virtual void slot1B0(); virtual void slot1B4();
    virtual void slot1B8(); virtual void slot1BC(); virtual void slot1C0(); virtual void slot1C4();
    virtual void slot1C8(); virtual void slot1CC(); virtual void slot1D0(); virtual void slot1D4();
    virtual void slot1D8(); virtual void slot1DC(); virtual void slot1E0(); virtual void slot1E4();
    virtual void slot1E8(); virtual void slot1EC(); virtual void slot1F0(); virtual void slot1F4();
    virtual void slot1F8(); virtual void slot1FC(); virtual void slot200(); virtual void slot204();
    virtual void slot208(); virtual void slot20C(); virtual void slot210(); virtual void slot214();
    virtual void slot218(); virtual void slot21C(); virtual void slot220(); virtual void slot224();
    virtual void slot228(); virtual void slot22C(); virtual void slot230(); virtual void slot234();
    virtual void slot238(); virtual void slot23C(); virtual void slot240(); virtual void slot244();
    virtual void slot248(); virtual void slot24C(); virtual void slot250(); virtual void slot254();
    virtual void slot258(); virtual void slot25C(); virtual void slot260(); virtual void slot264();
    virtual void slot268(); virtual void slot26C(); virtual int ReadFloat(const char*,float*,unsigned); virtual int ReadBool(const char*,unsigned char*,unsigned);
    virtual void slot278(); virtual void slot27C(); virtual void slot280(); virtual void slot284();
    virtual void slot288(); virtual void slot28C(); virtual void slot290(); virtual void slot294();
    virtual void slot298(); virtual void slot29C(); virtual void slot2A0(); virtual void slot2A4();
    virtual void slot2A8(); virtual void slot2AC(); virtual void slot2B0(); virtual void slot2B4();
    virtual void slot2B8(); virtual void slot2BC(); virtual void slot2C0(); virtual void slot2C4();
    virtual void slot2C8(); virtual void slot2CC(); virtual void slot2D0(); virtual void slot2D4();
    virtual void slot2D8(); virtual void slot2DC(); virtual void slot2E0(); virtual void slot2E4();
    virtual void slot2E8(); virtual void slot2EC(); virtual void slot2F0(); virtual int SkipUpdate();
    char pad[0x18];
    Owner* owner;
    char unknown20[0x38];
    float elapsed, delay;
    unsigned char pending, attracting;
    float wait, phase, baseline;
    Handle target;
};
struct Constants {
    char pad[32];
    float one;
    char pad24[28];
    float turn;
    char pad44[0x15c];
    double zero;
    char pad1A8[0x50];
    float tolerance;
};
struct Settings {
    char pad[0x1330];
    struct PropertyTable {const char* names[8];};
    PropertyTable properties;
    const char* property(unsigned index) const { return properties.names[index] + 4; }
    char pad1350[0x44];
    float amplitude, frequency;
};
extern "C" {
extern const Constants constants;
extern Settings settings;
extern World* world;
extern void* eventManager;
extern char eventTable[], baseTable[];
int CanAttract(Pickup*);
const unsigned char& ShouldBob(Pickup*);
const float& AttractSpeed(Pickup*);
ParentComponent* ParentOf(Entity*);
Owner* const& GetParent(ParentComponent*);
void SetParent(ParentComponent*, Owner* const&);
void RemoveParent(World*,Entity*&);
float DeltaTime(Owner*);
int HasTarget(Pickup*);
Handle MakeHandle(World*,Entity*);
Entity* Resolve(World*, const Handle&);
void Dispatch(void*,Event*,int);
void GetPosition(Entity*, Position&);
void SetPosition(Entity*, const Position&);
float Length(const Position&);
void Multiply(Position&, const float&);
void* GetBody(Entity*);
void* GetAlternateBody(Entity*);
void MoveBody(void*,const Position&);
void MoveAlternateBody(void*,const Position&);
int CheckPickup(Pickup*,Entity*);
double sin(double);
}
inline Entity* player() {
    World* w = world;
    Handle h = w->player;
    return ((unsigned)__cntlzw(h.id) >> 5) ? 0 : Resolve(w,h);
}
inline Handle handle(World* w, Entity* e) {
    return !e ? Handle() : MakeHandle(w,e);
}
inline void send(Pickup* self, const Handle& owner) {
    Event event;
    event.table = baseTable;
    event.type = 0x34;
    event.target = self->target.id;
    event.flags = 0;
    event.table = eventTable;
    event.source = owner.id;
    Dispatch(eventManager,&event,0);
}
extern "C" void PlayerPickupComponent_Update(Pickup* self) {
    register Settings* config = &settings;
    register const Constants* pool = &constants;
    Entity* parent;
    unsigned bob;
    if (self->SkipUpdate() || self->owner->IsBlocked()) return;
    parent = GetParent(ParentOf(self->owner));
    bob = ShouldBob(self);
    if (parent || self->attracting || CanAttract(self)) {
        __declspec(align(16)) Position pos;
        GetPosition(self->owner,pos);
        self->baseline = reinterpret_cast<float*>(&pos)[1];
    }
    float dt = DeltaTime(self->owner);
    if (self->pending) {
        self->elapsed += dt;
        if (self->elapsed >= self->delay) self->pending = 0;
        return;
    }
    if (HasTarget(self)) {
        const Handle& source = handle(world,self->owner);
        send(self, source);
    }
    if (self->attracting) {
        if (self->wait > pool->zero) {
            self->wait -= dt;
            return;
        }
        if (CanAttract(self)) {
            float speed = AttractSpeed(self);
            __declspec(align(16)) Position current, destination;
            GetPosition(self->owner,current);
            GetPosition(player(),destination);
            Position dir __attribute__((aligned(16)));
            Pair a = destination.xy - current.xy;
            Pair b = destination.zw - current.zw;
            dir.xy = a;
            dir.zw = b;
            float distance = Length(dir);
            if (distance > pool->tolerance)
                Multiply(dir,pool->one/distance);
            Position& direction = dir;
            Pair rate = speed;
            // Retail rounds the timestep to single precision before scaling.
            float tick = (float)(double)dt;
            Pair step = tick;
            Pair dx = (direction.xy * rate) * step;
            Pair dy = (direction.zw * rate) * step;
            direction.xy = dx;
            direction.zw = dy;
            Pair movedXY = current.xy + dx;
            Pair movedZW = current.zw + dy;
            current.xy = movedXY;
            current.zw = movedZW;
            SetPosition(self->owner,current);
            void* body = GetBody(self->owner);
            if (body) MoveBody(body,current);
            else {
                body = GetAlternateBody(self->owner);
                if (body) MoveAlternateBody(body,current);
            }
        } else self->attracting = 0;
    } else if (CanAttract(self)) {
        self->attracting = 1;
        self->ReadFloat(config->property(4),&self->wait,0);
        self->pending = 0;
        ParentComponent* link = ParentOf(self->owner);
        unsigned char remove = 0;
        self->ReadBool(config->property(6),&remove,0);
        int special = CheckPickup(self,player());
        if (link && (remove || special)) {
            Owner* old = GetParent(link);
            if (!old) return;
            SetParent(link,0);
            if (!special) {
                Entity* held = old;
                if (held) held->AddReference();
                RemoveParent(world,held);
                if (held) held->RemoveReference();
            }
        }
    } else if (!parent && bob) {
        self->phase += dt * config->frequency;
        const float& turn = pool->turn;
        if (self->phase > turn) self->phase -= turn;
        float offset = config->amplitude * (float)sin(self->phase);
        __declspec(align(16)) Position pos;
        GetPosition(self->owner,pos);
        reinterpret_cast<float*>(&pos)[1] = self->baseline + offset;
        SetPosition(self->owner,pos);
    }
}

#elif defined(DRAFT_PlayerPickupAttraction)

// Unmatched. Excluded from retail builds and progress totals.
#pragma fp_contract on
#pragma abi_frame_align_16 off
// Candidate REL .text 0x389464. Entity positions use paired-single arithmetic.
struct Entity;
struct EntityBase { virtual void unknown() = 0; unsigned refs; };
struct Entity { virtual void unknown() = 0; };
struct Owner : EntityBase, Entity {};
struct Handle {
    unsigned id;
    Handle() : id(0) {}
    Handle(const Handle& other) : id(other.id) {}
};
struct Pickup { char reserved[0x1c]; Owner* owner; };
struct World { char reserved[0x68]; Handle player; };
typedef __vec2x32float__ Pair;
struct __declspec(align(16)) Position { Pair xy, zw; };
struct Query {
    unsigned short type;
    unsigned player;
    unsigned flags;
    const void* dispatch;
    unsigned pickup;
    Query(const Handle& target);
};
struct PlayerComponent;
struct Constants {
    char unknown[12];
    float half;
    char pad[16];
    float one;
    char unused[0x17c];
    double zero;
};
extern "C" {
extern World* world;
extern const Constants constants;
extern const float infinity;
extern const char pickupDispatch[];
const bool& GetAutoAttracts(Pickup*);
const float& GetAutoAttractRadius(Pickup*);
Entity* Resolve(World*, const Handle&);
int IsPlayerReady(Entity*, int);
void GetPosition(Entity*, Position&);
PlayerComponent* GetPlayerComponent(Entity*);
int CheckPickup(Pickup*, Entity*);
Handle MakeHandle(World*, Entity*);
int TestPickup(PlayerComponent*, Query&);
}
inline Query::Query(const Handle& target) {
    unsigned owner = world->player.id;
    unsigned zero = 0;
    type = 0x34;
    player = owner;
    flags = zero;
    dispatch = pickupDispatch;
    pickup = target.id;
}
inline Handle GetHandle(World* manager, Entity* e) {
    if (!e) return Handle();
    return MakeHandle(manager, e);
}
inline float Distance(register Pair xyB, register Pair zwB, register Pair xyA, register Pair zwA, const Constants* pool) {
    union DistanceTerms {
        Pair pair;
        float axis[2];
    };
    Pair xy = xyA - xyB;
    Pair zw = zwA - zwB;
    DistanceTerms terms;
    terms.pair = xy * xy + zw * zw;
    float x = terms.axis[0] + terms.axis[1];
    float estimate = (float)__frsqrte(x);
    float refined = estimate + (pool->one - x * (estimate * estimate)) * (pool->half * estimate);
    float inverse = (float)__fsel(refined,refined,pool->zero);
    return (float)__fsel(x,x*inverse,infinity);
}
extern "C" int PlayerPickupComponent_CanAttract(Pickup* self) {
    register const Constants* pool = &constants;
    if (GetAutoAttracts(self)) {
        World* manager = world;
        Handle handle = manager->player;
        Entity* player = ((unsigned)__cntlzw(handle.id) >> 5) ? 0 : Resolve(manager, handle);
        if (IsPlayerReady(player, 1)) {
            float radius = GetAutoAttractRadius(self);
            __declspec(align(16)) Position pickupPosition, playerPosition;
            GetPosition(self->owner, pickupPosition);
            GetPosition(player, playerPosition);
            if (Distance(pickupPosition.xy, pickupPosition.zw,
                         playerPosition.xy, playerPosition.zw, pool) <= radius) {
                PlayerComponent* component = GetPlayerComponent(player);
                if (component) {
                    int alternative = CheckPickup(self, player);
                    register const Handle& target = GetHandle(world, self->owner);
                    Query query(target);
                    if (TestPickup(component, query) || alternative)
                        return 1;
                }
            }
        }
    }
    return 0;
}

#endif
