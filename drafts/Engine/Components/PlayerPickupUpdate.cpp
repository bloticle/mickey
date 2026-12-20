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
    // Offset 1E0 in the primary vtable (secondary base displaced by 8).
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
    char pad[0x1c];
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
    const char* properties[8];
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
template <class T> inline T method(void* object, unsigned slot) {
    return (*reinterpret_cast<T**>(object))[slot/4];
}
inline Entity* player() {
    World* w = world;
    Handle h = w->player;
    return ((unsigned)__cntlzw(h.id) >> 5) ? 0 : Resolve(w,h);
}
inline Handle handle(World* w, Entity* e) {
    if (!e) return Handle();
    return MakeHandle(w,e);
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
inline void advance(Position& current, Position& destination, float speed, float dt, const Constants* pool) {
    __declspec(align(16)) Position dir;
    register Pair a = destination.xy, b = destination.zw;
    register Pair x = current.xy, y = current.zw;
    asm {
        ps_sub a, a, x
        ps_sub b, b, y
    }
    dir.xy = a;
    dir.zw = b;
    float distance = Length(dir);
    if (distance > pool->tolerance)
        Multiply(dir,pool->one/distance);
    register Pair dx = dir.xy, dy = dir.zw;
    register float rate = speed, step = dt;
    x = current.xy;
    y = current.zw;
    asm {
        ps_muls0 dx, dx, rate
        ps_muls0 dy, dy, rate
        ps_muls0 dx, dx, step
        ps_muls0 dy, dy, step
        ps_add x, x, dx
        ps_add y, y, dy
    }
    current.xy = x;
    current.zw = y;
}
extern "C" void PlayerPickupComponent_Update(Pickup* pickup) {
    register Settings* config = &settings;
    register const Constants* pool = &constants;
    unsigned char bob;
    Pickup* self = pickup;
    Entity* parent;
    if (method<int (*)(Pickup*)>(self,0x2F4)(self)) return;
    if (method<unsigned char (*)(Owner*)>(self->owner,0x1E0)(self->owner)) return;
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
    if (HasTarget(self)) send(self,handle(world,self->owner));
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
            advance(current,destination,speed,dt,pool);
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
        method<int (*)(Pickup*,const char*,float*,unsigned)>(self,0x270)(
            self,config->properties[4]+4,&self->wait,0);
        self->pending = 0;
        ParentComponent* link = ParentOf(self->owner);
        unsigned char remove = 0;
        method<int (*)(Pickup*,const char*,unsigned char*,unsigned)>(self,0x274)(
            self,config->properties[6]+4,&remove,0);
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
        const float turn = pool->turn;
        if (self->phase > turn) self->phase -= turn;
        float offset = config->amplitude * (float)sin(self->phase);
        __declspec(align(16)) Position pos;
        GetPosition(self->owner,pos);
        reinterpret_cast<float*>(&pos)[1] = self->baseline + offset;
        SetPosition(self->owner,pos);
    }
}
