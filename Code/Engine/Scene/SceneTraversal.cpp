// Depth-first walks over a scene graph with run-time type checks on every object.
// Type descriptors are bound per instance; their class names are not established here.
struct RuntimeType {
    const char* name;
    const RuntimeType* base;
};

struct SceneObject {
    virtual ~SceneObject();
    virtual void DeleteThis();
    virtual const RuntimeType* GetType() const;

    bool IsKindOf(const RuntimeType* type) const
    {
        for (const RuntimeType* current = GetType(); current != 0; current = current->base) {
            if (current == type)
                return true;
        }
        return false;
    }
};

inline bool IsKindOf(const RuntimeType* type, const SceneObject* object)
{
    if (object == 0)
        return false;
    return object->IsKindOf(type);
}

inline SceneObject* Cast(const RuntimeType* type, SceneObject* object)
{
    if (object == 0)
        return 0;
    return object->IsKindOf(type) ? object : 0;
}

struct SceneNode : SceneObject {
    char unknown04[0xB0 - 4];
    SceneObject** children;
    unsigned short capacity;
    unsigned short count;

    unsigned ChildCount() const { return count; }
    SceneObject* ChildAt(unsigned index) const
    {
        if (count <= index)
            return 0;
        return children[index];
    }
};

extern "C" {
extern const RuntimeType TargetType;
extern const RuntimeType lbl_80765AE0;  // scene node type

#ifdef VISIT_ALL
typedef void (*Visitor)(SceneObject* object, void* context);

void VisitObjects(SceneObject* object, void* context, Visitor visitor)
{
    if (IsKindOf(&TargetType, object)) {
        SceneObject* target = Cast(&TargetType, object);
        if (target != 0)
            visitor(target, context);
    }
    if (IsKindOf(&lbl_80765AE0, object)) {
        SceneNode* node = (SceneNode*)object;
        unsigned count = node->ChildCount();
        for (unsigned i = 0; i < count; i++) {
            SceneObject* child = node->ChildAt(i);
            if (child != 0)
                VisitObjects(child, context, visitor);
        }
    }
}
#endif

#ifdef FIND_CONTROLLER
void* fn_8047C8B0(SceneObject* object, const RuntimeType* type);

// Return the first attachment of the target type found on the object or below it.
void* FindAttachment(SceneObject* object)
{
    void* found = fn_8047C8B0(object, &TargetType);
    if (found != 0)
        return found;
    SceneNode* node = (SceneNode*)Cast(&lbl_80765AE0, object);
    if (node != 0) {
        for (unsigned i = 0; i < node->ChildCount(); i++) {
            SceneObject* child = node->ChildAt(i);
            if (child != 0) {
                found = FindAttachment(child);
                if (found != 0)
                    return found;
            }
        }
    }
    return 0;
}
#endif
}
