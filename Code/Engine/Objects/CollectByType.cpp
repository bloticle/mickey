// Walk a scene graph below a node and add every object of one run-time type to
// an array. Node and object layouts are only known as far as they are used.
struct RuntimeType {
    const char* name;
    const RuntimeType* base;
};

struct SceneObject {
    virtual ~SceneObject();
    virtual void DeleteThis();
    virtual const RuntimeType* GetRuntimeType() const;
};

struct SceneNode : SceneObject {
    char unknown[0xAC];
    SceneObject** children;
    unsigned short childCapacity;
    unsigned short childCount;

    SceneObject* GetChild(unsigned index) const
    {
        if (childCount <= index)
            return 0;
        return children[index];
    }
};

#define ARRAY_ELEMENT SceneObject*
#include "Containers/GrowableArray.h"

typedef GrowableArray<SceneObject*> ObjectArray;

extern "C" {
extern const RuntimeType nodeType;
extern const RuntimeType wantedType;
void InsertObject(ObjectArray* array, unsigned index, SceneObject* const& object);
}

inline bool IsKindOf(const RuntimeType* wanted, const SceneObject* object)
{
    if (!object)
        return false;
    for (const RuntimeType* type = object->GetRuntimeType(); type; type = type->base) {
        if (type == wanted)
            return true;
    }
    return false;
}

extern "C" void CollectObjects(ObjectArray* found, SceneObject* object)
{
    if (object && IsKindOf(&nodeType, object)) {
        SceneNode* node = (SceneNode*)object;
        int count = node->childCount;
        found->Reserve(count + found->size);
        for (int i = 0; i < count; i++) {
            SceneObject* child = node->GetChild(i);
            if (child) {
                if (IsKindOf(&wantedType, child))
                    InsertObject(found, found->size, child);
                else
                    CollectObjects(found, child);
            }
        }
    }
}
