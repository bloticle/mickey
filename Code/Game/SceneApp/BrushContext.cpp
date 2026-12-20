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
