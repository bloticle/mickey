// Runtime type checks that walk a chain of type descriptors, and the queries built on them.
// Descriptor and member names are provisional; the chain layout is taken from the retail loops.
struct TypeDescriptor {
    const char* name;
    const TypeDescriptor* base;
};

class TypedObject {
public:
    virtual ~TypedObject();
    virtual void DeleteThis();
    virtual const TypeDescriptor* GetType() const;

    bool IsKindOf(const TypeDescriptor* type) const {
        const TypeDescriptor* current = GetType();
        while (current) {
            if (current == type)
                return true;
            current = current->base;
        }
        return false;
    }
};

template <class T>
inline T* Cast(const TypeDescriptor* type, TypedObject* object)
{
    if (!object)
        return 0;
    if (object->IsKindOf(type))
        return (T*)object;
    return 0;
}

#ifdef CAST_ARGUMENT
extern "C" {
extern const TypeDescriptor TargetType;

TypedObject* CastArgument(const void*, TypedObject* object)
{
    return Cast<TypedObject>(&TargetType, object);
}
}
#endif

#ifdef CHECK_MEMBER
extern "C" {
extern const TypeDescriptor TargetType;

struct Owner {
    char fields[0x2C];
    TypedObject* member;
};

bool IsMemberKind(const Owner* owner)
{
    TypedObject* member = owner->member;
    if (!member)
        return false;
    return member->IsKindOf(&TargetType);
}
}
#endif

#ifdef MATCH_TARGET
class NamedObject : public TypedObject {
public:
    unsigned references;
    unsigned name;
};

class ObjectSet : public TypedObject {
public:
    char fields[0x34];
    NamedObject** objects;
    int reserved;
    unsigned count;

    NamedObject* Find(const unsigned& name) const {
        for (unsigned i = 0; i < count; i++) {
            NamedObject* object = objects[i];
            if (object->name == name)
                return object;
        }
        return 0;
    }
};

struct TargetNode {
    char fields[0x20];
    TypedObject** properties;
    int reserved;
    unsigned propertyCount;
};

struct Target {
    char fields[0x1D4];
    TargetNode* node;
};

struct Controller {
    char fields[0x38];
    unsigned name;
};

extern "C" {
extern const TypeDescriptor SetType;
extern const TypeDescriptor MemberType;
bool AcceptsTarget(const Controller* controller, const Target* target);

bool MatchesTarget(const Controller* controller, const Target* target)
{
    if (!AcceptsTarget(controller, target))
        return false;
    TargetNode* node = target->node;
    ObjectSet* set = 0;
    for (unsigned i = 0; i < node->propertyCount; i++) {
        set = Cast<ObjectSet>(&SetType, node->properties[i]);
        if (set)
            break;
    }
    NamedObject* object = set->Find(controller->name);
    if (!object)
        return false;
    return object->IsKindOf(&MemberType);
}
}
#endif
