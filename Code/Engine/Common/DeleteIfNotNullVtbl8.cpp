// Null-checked deleting destructor call via vtable slot +8.

struct VirtDtorObj {
    virtual void Delete(int flags);
};

extern "C" void DeleteIfNotNullVtbl8(VirtDtorObj* obj)
{
    if (obj != 0) {
        obj->Delete(1);
    }
}
