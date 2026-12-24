// Test whether an object belongs to one type by walking its chain of base types.
struct TypeInfo {
    const char* name;
    const TypeInfo* base;
};
struct TypedObject {
    virtual const TypeInfo* GetType() const;
};

extern "C" const TypeInfo expectedType;

inline bool HasBase(const TypeInfo* type, const TypeInfo* expected)
{
    while (type) {
        if (type == expected)
            return true;
        type = type->base;
    }
    return false;
}

inline bool IsKindOf(const TypeInfo* expected, const TypedObject* object)
{
    if (!object)
        return false;
    return HasBase(object->GetType(), expected);
}

extern "C" int AcceptsObject(void*, const TypedObject* object)
{
    if (object == 0)
        return 0;
    if (IsKindOf(&expectedType, object))
        return 1;
    return 0;
}
