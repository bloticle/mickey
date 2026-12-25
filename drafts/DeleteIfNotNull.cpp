// Null-checked virtual deleting destructor call (vtable offset +8, arg 1).

extern "C" {
struct Deletable {
    virtual void Destroy(int flag);
};

void DeleteIfNotNull(Deletable* obj)
{
    if (obj != 0)
        obj->Destroy(1);
}
}
