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
