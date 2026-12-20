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
