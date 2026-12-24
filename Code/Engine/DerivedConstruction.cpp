// Constructors that only run the base constructor and install the derived dispatch table.
// The classes are not identified yet, so the table is bound explicitly for each one.
struct DispatchedObject {
    const void* dispatch;
};

extern "C" {
extern const char DerivedDispatch[];
void ConstructBase(DispatchedObject* object);

DispatchedObject* ConstructDerived(DispatchedObject* object)
{
    ConstructBase(object);
    object->dispatch = DerivedDispatch;
    return object;
}
}
