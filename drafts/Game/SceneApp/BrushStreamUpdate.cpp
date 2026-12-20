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
