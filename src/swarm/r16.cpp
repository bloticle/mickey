// Provisional names; retail EM1 REL .text 0x306758 and 0x306760.
// lwz r3,0x170(r3)/lwz r3,0x174(r3), each followed by blr.
struct R16Object { unsigned char unknown[0x170]; unsigned field170; unsigned field174; };
extern "C" unsigned r16_get170(const R16Object* object) { return object->field170; }
extern "C" unsigned r16_get174(const R16Object* object) { return object->field174; }
