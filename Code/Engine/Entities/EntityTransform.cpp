#ifdef RANGE_EntityTransform
struct Entity;
struct Node;
struct Point { float x,y,z; };
struct Matrix { float elements[9]; };
struct Transform { Matrix rotation; Point translation; float scale; };
extern "C" {
Node* GetNode(Entity*);
Node* GetRoot(Entity*);
void SetTranslate(Node*,const Point&);
void SetRotate(Node*,const Matrix&);
void SetScale(Node*,const float&);
void* GetObserver(Entity*);
void Notify(void*);
const Point& GetTranslate(Node*);
const Matrix& GetRotate(Node*);
const float& GetScale(Node*);

const Matrix& GetEntityRotation(Entity* entity) {
    return GetRotate(GetRoot(entity));
}

__declspec(noinline) void ApplyTransform(Entity* entity,const Transform& transform,int includeScale) {
    Node* node = GetNode(entity);
    SetTranslate(node, transform.translation);
    SetRotate(node, transform.rotation);
    if (includeScale) SetScale(node, transform.scale);
    if (void* observer = GetObserver(entity)) Notify(observer);
}

void SetTransform(Entity* entity,const Transform& transform) {
    ApplyTransform(entity, transform, 1);
}

__declspec(noinline) void SetPose(Entity* entity,const Transform& transform) {
    ApplyTransform(entity, transform, 0);
}

__declspec(noinline) void GetTransform(Entity* entity, Transform& transform) {
    Node* node = GetRoot(entity);
    const Point& point = GetTranslate(node);
    transform.translation.x = point.x;
    transform.translation.y = point.y;
    transform.translation.z = point.z;
    transform.rotation = GetRotate(node);
    transform.scale = GetScale(node);
}
}

struct ExternalPose;
extern "C" {
extern signed char exportReady, importReady;
extern Transform exportScratch, importScratch;
void ToExternal(const Transform&, ExternalPose&);
void FromExternal(const ExternalPose&, Transform&);

void ExportTransform(Entity* entity, ExternalPose& out) {
    if (!exportReady) exportReady = 1;
    GetTransform(entity, exportScratch);
    ToExternal(exportScratch, out);
}

void ImportPose(Entity* entity, const ExternalPose& pose) {
    if (!importReady) importReady = 1;
    FromExternal(pose, importScratch);
    SetPose(entity, importScratch);
}
}
#endif

#ifdef RANGE_EntityRotation
struct Entity;
struct Matrix;
struct Basis;
extern "C" {
const Matrix& GetEntityRotation(Entity*);
void ConvertRotation(const Matrix&, Basis&);
void GetRotation(Entity* entity, Basis& out) {
    ConvertRotation(GetEntityRotation(entity), out);
}
}
#endif

#ifdef RANGE_EntityScale
struct Entity;
struct Node;
extern "C" {
Node* GetNode(Entity*);
void SetScale(Node*, const float&);
const float& GetScale(Node*);
extern const float zeroScale;

void SetEntityScale(Entity* entity, float scale) {
    Node* node = GetNode(entity);
    if (node)
        SetScale(node, scale);
}

float GetEntityScale(Entity* entity) {
    Node* node = GetNode(entity);
    return node == 0 ? zeroScale : GetScale(node);
}
}
#endif

#ifdef RANGE_EntityVisibility
// Bit zero in the scene object's flags controls application culling.
struct Entity;
struct SceneObject { char unknown00[0x18]; unsigned short flags; };
extern "C" {
SceneObject* GetSceneRoot(Entity*);

void SetApplicationCulled(Entity* entity, int hidden) {
    if (!entity)
        return;
    SceneObject* node = GetSceneRoot(entity);
    if (node) {
        if (hidden)
            node->flags |= 1;
        else
            node->flags &= ~1;
    }
}

int IsApplicationCulled(Entity* entity) {
    if (!entity)
        return 0;
    SceneObject* node = GetSceneRoot(entity);
    return node ? (node->flags & 1) : 0;
}
}
#endif
