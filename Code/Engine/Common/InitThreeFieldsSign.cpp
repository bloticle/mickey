// Zero two word fields and initialize the third to 0x80000000.

extern "C" {
struct Obj {
    unsigned int field0;
    unsigned int field4;
    unsigned int field8;
};

void InitThreeFieldsSign(Obj* obj)
{
    obj->field0 = 0;
    obj->field4 = 0;
    obj->field8 = 0x80000000u;
}
}
