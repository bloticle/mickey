// Clear obj->b8 and obj->w4, then call NiDeleteObject(obj, 12).

extern "C" {
struct Obj12B {
    unsigned int w0;
    unsigned int w4;
    unsigned char b8;
};

void NiDeleteObject(void* obj, unsigned int size);

void ClearB8W4AndDeleteObj12(void* /*self*/, Obj12B* obj)
{
    obj->b8 = 0;
    obj->w4 = 0;
    NiDeleteObject(obj, 12);
}
}
