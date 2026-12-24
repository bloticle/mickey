// Constructors that only run the base constructor and install a dispatch table.
// The table sits after one data word. The class names are not known yet.
struct Object {
    int data;
    const void* dispatch;
};

extern "C" {
extern const void* const ObjectDispatch[];
Object* ConstructBase(Object* object);

Object* ConstructDerived(Object* object)
{
    ConstructBase(object);
    object->dispatch = ObjectDispatch;
    return object;
}
}
