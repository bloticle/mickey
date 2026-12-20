#pragma once

// Partial Wii layouts. The transform follows the NiTransform field order.
// Only members used by the brush attachment queries are represented.
typedef __vec2x32float__ Pair;
struct Vector4 { Pair xy,zw; };
struct Basis { Vector4 forward, second, third; };
struct Transform { float rotation[9], translation[3], scale; };
struct Base { char unknown[8]; };
struct Interface { unsigned tag; };
struct Entity : Base, Interface {};
struct Name { const char* text; };
struct Brush { char pad00[0x10]; Entity* owner; char pad14[0xD0]; Name brush, nozzle; };
struct Node {
    virtual void slot08(); virtual void DeleteThis();
    virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
    virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
    virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
    virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
    virtual void slot50(); virtual void slot54(); virtual void slot58();
    virtual Node* Find(const Name&);
    unsigned refs;
    char pad08[0x5c];
    Transform world;
};
