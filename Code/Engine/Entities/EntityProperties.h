#pragma once
#include "Entities/EntityHandle.h"
#include "Name.h"

// The entity interface returns its name by value and accepts a named boolean.
struct PropertyEntity : EntityView {
    virtual void Unknown10() = 0;
    virtual void Unknown14() = 0;
    virtual void Unknown18() = 0;
    virtual void Unknown1C() = 0;
    virtual ReturnedName GetName() = 0;
    virtual void Unknown24() = 0;
    virtual void Unknown28() = 0;
    virtual void Unknown2C() = 0;
    virtual void Unknown30() = 0;
    virtual void Unknown34() = 0;
    virtual void Unknown38() = 0;
    virtual void Unknown3C() = 0;
    virtual void Unknown40() = 0;
    virtual void Unknown44() = 0;
    virtual void Unknown48() = 0;
    virtual void Unknown4C() = 0;
    virtual void Unknown50() = 0;
    virtual void Unknown54() = 0;
    virtual void Unknown58() = 0;
    virtual void Unknown5C() = 0;
    virtual void Unknown60() = 0;
    virtual void Unknown64() = 0;
    virtual void Unknown68() = 0;
    virtual void Unknown6C() = 0;
    virtual void Unknown70() = 0;
    virtual void Unknown74() = 0;
    virtual void Unknown78() = 0;
    virtual void Unknown7C() = 0;
    virtual void Unknown80() = 0;
    virtual void Unknown84() = 0;
    virtual void Unknown88() = 0;
    virtual void Unknown8C() = 0;
    virtual void Unknown90() = 0;
    virtual void Unknown94() = 0;
    virtual void Unknown98() = 0;
    virtual void Unknown9C() = 0;
    virtual void UnknownA0() = 0;
    virtual void UnknownA4() = 0;
    virtual void UnknownA8() = 0;
    virtual void UnknownAC() = 0;
    virtual void UnknownB0() = 0;
    virtual void UnknownB4() = 0;
    virtual void UnknownB8() = 0;
    virtual void UnknownBC() = 0;
    virtual void UnknownC0() = 0;
    virtual void UnknownC4() = 0;
    virtual void UnknownC8() = 0;
    virtual void UnknownCC() = 0;
    virtual void UnknownD0() = 0;
    virtual void UnknownD4() = 0;
    virtual void UnknownD8() = 0;
    virtual void UnknownDC() = 0;
    virtual void SetBool(const Name&, bool, int) = 0;
};
