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
