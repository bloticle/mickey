// Null-checked deleting destructor call via vtable slot +8.

struct VirtDtorObj {
    virtual void Slot0();
    virtual void Slot4();
    virtual void Slot8();
    virtual void Delete(int flags);
};

extern "C" void DeleteIfNotNullVtbl8(VirtDtorObj* obj)
{
    if (obj != 0) {
        obj->Delete(1);
    }
}
