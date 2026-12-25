// Clear holder->w8 and delete holder via NiDeleteObject(holder, 12).

extern "C" {
struct Obj12 {
    unsigned int w0;
    unsigned int w4;
    unsigned int w8;
};

void NiDeleteObject(void* obj, unsigned int size);

void ClearAndDeleteObj12(void* /*self*/, Obj12* obj)
{
    obj->w8 = 0;
    NiDeleteObject(obj, 12);
}
}
