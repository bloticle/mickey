// MouseTrap virtual int property getter with default value (REL, 136 B).
struct FixedString {
    const char* str;
};

extern "C" {
void IncStringRef(const FixedString* s);
void DestroyString(FixedString* s);
}

struct PropNameHolder {
    char pad[HOLDER_OFF];
    FixedString* propName;
};

struct PropNameBox {
    char pad[NAME_OFF];
    FixedString name;
};

struct PropTarget {
    virtual void Pad00() = 0; virtual void Pad04() = 0; virtual void Pad08() = 0; virtual void Pad0C() = 0;
    virtual void Pad10() = 0; virtual void Pad14() = 0; virtual void Pad18() = 0; virtual void Pad1C() = 0;
    virtual void Pad20() = 0; virtual void Pad24() = 0; virtual void Pad28() = 0; virtual void Pad2C() = 0;
    virtual void Pad30() = 0; virtual void Pad34() = 0; virtual void Pad38() = 0; virtual void Pad3C() = 0;
    virtual void Pad40() = 0; virtual void Pad44() = 0; virtual void Pad48() = 0; virtual void Pad4C() = 0;
    virtual void Pad50() = 0; virtual void Pad54() = 0; virtual void Pad58() = 0; virtual void Pad5C() = 0;
    virtual void Pad60() = 0; virtual void Pad64() = 0; virtual void Pad68() = 0; virtual void Pad6C() = 0;
    virtual void Pad70() = 0; virtual void Pad74() = 0; virtual void Pad78() = 0; virtual void Pad7C() = 0;
    virtual void Pad80() = 0; virtual void Pad84() = 0; virtual void Pad88() = 0; virtual void Pad8C() = 0;
    virtual void Pad90() = 0; virtual void Pad94() = 0; virtual void Pad98() = 0; virtual void GetIntPropA4(const FixedString* name, int* outVal, int idx) = 0; // +0xA4
    virtual void PadA0() = 0; virtual void PadA4() = 0; virtual void PadA8() = 0; virtual void PadAC() = 0;
    virtual void PadB0() = 0; virtual void PadB4() = 0; virtual void PadB8() = 0; virtual void PadBC() = 0;
    virtual void PadC0() = 0; virtual void PadC4() = 0; virtual void PadC8() = 0; virtual void PadCC() = 0;
    virtual void PadD0() = 0; virtual void PadD4() = 0; virtual void PadD8() = 0; virtual void PadDC() = 0;
    virtual void PadE0() = 0; virtual void PadE4() = 0; virtual void PadE8() = 0; virtual void PadEC() = 0;
    virtual void PadF0() = 0; virtual void PadF4() = 0; virtual void PadF8() = 0; virtual void PadFC() = 0;
    virtual void Pad100() = 0; virtual void Pad104() = 0; virtual void Pad108() = 0; virtual void Pad10C() = 0;
    virtual void Pad110() = 0; virtual void Pad114() = 0; virtual void Pad118() = 0; virtual void Pad11C() = 0;
    virtual void Pad120() = 0; virtual void Pad124() = 0; virtual void Pad128() = 0; virtual void Pad12C() = 0;
    virtual void Pad130() = 0; virtual void Pad134() = 0; virtual void Pad138() = 0; virtual void Pad13C() = 0;
    virtual void Pad140() = 0; virtual void Pad144() = 0; virtual void Pad148() = 0; virtual void Pad14C() = 0;
    virtual void Pad150() = 0; virtual void Pad154() = 0; virtual void Pad158() = 0; virtual void Pad15C() = 0;
    virtual void Pad160() = 0; virtual void Pad164() = 0; virtual void Pad168() = 0; virtual void Pad16C() = 0;
    virtual void Pad170() = 0; virtual void Pad174() = 0; virtual void Pad178() = 0; virtual void Pad17C() = 0;
    virtual void Pad180() = 0; virtual void Pad184() = 0; virtual void Pad188() = 0; virtual void Pad18C() = 0;
    virtual void Pad190() = 0; virtual void Pad194() = 0; virtual void Pad198() = 0; virtual void Pad19C() = 0;
    virtual void Pad1A0() = 0; virtual void Pad1A4() = 0; virtual void Pad1A8() = 0; virtual void Pad1AC() = 0;
    virtual void Pad1B0() = 0; virtual void Pad1B4() = 0; virtual void Pad1B8() = 0; virtual void Pad1BC() = 0;
    virtual void Pad1C0() = 0; virtual void Pad1C4() = 0; virtual void Pad1C8() = 0; virtual void Pad1CC() = 0;
    virtual void Pad1D0() = 0; virtual void Pad1D4() = 0; virtual void Pad1D8() = 0; virtual void Pad1DC() = 0;
    virtual void Pad1E0() = 0; virtual void Pad1E4() = 0; virtual void Pad1E8() = 0; virtual void Pad1EC() = 0;
    virtual void Pad1F0() = 0; virtual void Pad1F4() = 0; virtual void Pad1F8() = 0; virtual void Pad1FC() = 0;
    virtual void Pad200() = 0; virtual void Pad204() = 0; virtual void Pad208() = 0; virtual void Pad20C() = 0;
    virtual void Pad210() = 0; virtual void Pad214() = 0; virtual void Pad218() = 0; virtual void Pad21C() = 0;
    virtual void Pad220() = 0; virtual void Pad224() = 0; virtual void Pad228() = 0; virtual void Pad22C() = 0;
    virtual void Pad230() = 0; virtual void Pad234() = 0; virtual void Pad238() = 0; virtual void Pad23C() = 0;
    virtual void Pad240() = 0; virtual void Pad244() = 0; virtual void Pad248() = 0; virtual void Pad24C() = 0;
    virtual void Pad250() = 0; virtual void Pad254() = 0; virtual void Pad258() = 0; virtual void Pad25C() = 0;
    virtual void Pad260() = 0; virtual void Pad264() = 0; virtual void Pad268() = 0; virtual void Pad26C() = 0;
    virtual void Pad270() = 0; virtual void Pad274() = 0; virtual void Pad278() = 0; virtual void Pad27C() = 0;
    virtual void Pad280() = 0; virtual void Pad284() = 0; virtual void Pad288() = 0; virtual void Pad28C() = 0;
    virtual void GetIntProp298(const FixedString* name, int* outVal, int idx) = 0; // +0x298
    virtual void GetIntProp29C(const FixedString* name, int* outVal, int idx) = 0; // +0x29C
    virtual void GetIntProp2A0(const FixedString* name, int* outVal, int idx) = 0; // +0x2A0
    virtual void GetIntProp2A4(const FixedString* name, int* outVal, int idx) = 0; // +0x2A4
    virtual void GetIntProp2A8(const FixedString* name, int* outVal, int idx) = 0; // +0x2A8
    virtual void GetIntProp2AC(const FixedString* name, int* outVal, int idx) = 0; // +0x2AC
};

extern "C" {
extern PropNameBox* gHolder[HOLDER_OFF / 4 + 1];

int Entry(PropTarget* target) {
    int val = DEFAULT_VAL;
    FixedString* src = &gHolder[HOLDER_OFF / 4]->name;
    IncStringRef(src);
    FixedString name;
    name.str = src->str;
    target->GET_PROP_FN(&name, &val, 0);
    int result = val;
    DestroyString(&name);
    return result;
}
}
