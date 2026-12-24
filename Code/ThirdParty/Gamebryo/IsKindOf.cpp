// Test whether an object's runtime type equals or derives from one particular type.
struct RuntimeType {
    const char* name;
    const RuntimeType* base;
};

class RuntimeObject {
public:
    virtual ~RuntimeObject();
    virtual void DeleteThis();
    virtual const RuntimeType* GetType() const;
};

extern "C" {
extern const RuntimeType ExpectedType;

bool IsExpectedType(void* unused, const RuntimeObject* object)
{
    if (!object)
        return false;
    for (const RuntimeType* type = object->GetType(); type; type = type->base) {
        if (type == &ExpectedType)
            return true;
    }
    return false;
}
}
