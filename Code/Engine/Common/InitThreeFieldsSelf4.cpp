// Zero two word fields and point the third at the second (+0x4).

extern "C" {
struct Obj {
    unsigned int field0;
    unsigned int field4;
    unsigned int* field8;
};

void InitThreeFieldsSelf4(Obj* obj)
{
    obj->field0 = 0;
    obj->field4 = 0;
    obj->field8 = &obj->field4;
}
}
