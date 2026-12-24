// Medium-sized methods that retail compiled for two related classes each.
// One body per define. Owners are not identified, so names describe behaviour only.
extern "C" {
#define UNKNOWN_METHOD(n) virtual void Unknown##n();
#define UNKNOWN_METHODS4(n) UNKNOWN_METHOD(n##0) UNKNOWN_METHOD(n##1) UNKNOWN_METHOD(n##2) UNKNOWN_METHOD(n##3)

#ifdef ApplySelection
struct Panel {
    char unknown00[0xa0];
    struct PanelState* state;
};
struct PanelState {
    char unknown00[0x114];
    int enabled;
};
struct PanelNode {
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1)
    virtual int GetKind();
};
struct Selection {
    int unknown00[2];
    PanelNode* node;
    int unknown0C[3];
    int value;
    int count;
};
void* GetSelected(Selection* self, int index);
void SetFirst(void* item, int value);
void SetOther(void* item, int value);
void RefreshPanel(Panel* panel);

void ApplySelection(Selection* self)
{
    if (self->node != 0 && self->node->GetKind() == 4) {
        // The node is a base stored at offset 0x68; the conversion keeps null pointers.
        char* derived = (char*)self->node;
        if (derived != 0)
            derived -= 0x68;
        Panel* panel = (Panel*)derived;
        if (panel->state->enabled != 0) {
            if (self->count >= 1)
                SetFirst(GetSelected(self, 0), self->value);
            if (self->count >= 2)
                SetOther(GetSelected(self, 1), self->value);
            if (self->count >= 3)
                SetOther(GetSelected(self, 2), self->value);
            RefreshPanel(panel);
        }
    }
}
#endif

#ifdef ResolveItems
struct Item {
    char unknown00[0x14];
    unsigned reference; // the top bit marks an unresolved index
    char unknown18[8];
};
struct ItemOwner {
    UNKNOWN_METHODS4(1)
    virtual unsigned GetCount();
    char unknown04[0x28];
    Item* items;
};
void* FindTarget(void* context, unsigned reference);
unsigned ConvertTarget(void* target, void* context);

void ResolveItems(void*, ItemOwner* owner, void* context)
{
    Item* item = owner->items;
    unsigned count = owner->GetCount();
    for (unsigned i = 0; i < count; ++item, ++i) {
        unsigned reference = item->reference;
        if ((reference & 0x80000000) != 0) {
            void* target = FindTarget(context, reference);
            if (target != 0)
                item->reference = ConvertTarget(target, context);
        }
    }
}
#endif

#ifdef SetTextAndNotify
struct TextOwner {
    int unknown00;
    virtual void Unknown0();
    virtual void Notify(int event);
    void* document;
    char unknown0C[0x131];
    unsigned char flags;
};
void PrepareDocument(void* document);
unsigned MeasureText(const char* text);
void SetDocumentText(void* document, const char* text, unsigned size, void* second, int option, void* first, void* third);

void SetTextAndNotify(TextOwner* self, const char* text, unsigned size, void* first, void* second, void* third)
{
    PrepareDocument(self->document);
    if (size == 0xffffffff)
        size = MeasureText(text);
    SetDocumentText(self->document, text, size, second, (self->flags >> 2) & 1, first, third);
    self->Notify(0x106);
}
#endif

#ifdef DetachFromWorld
struct World;
struct Attached {
    char unknown00[8];
    int firstListener;
    int secondListener;
    World* world;
    int unknown14;
    void* extra;
};
void AddReference(Attached* self);
void RemoveReference(Attached* self);
void RemoveFirstListener(World* world, void* listener);
void RemoveSecondListener(World* world, void* listener);
void ReleaseExtra(void* extra);

// Null-checked conversions to the listener bases at offsets 8 and 12.
inline void* FirstListener(Attached* self)
{
    void* listener = self;
    if (self != 0)
        listener = &self->firstListener;
    return listener;
}
inline void* SecondListener(Attached* self)
{
    void* listener = self;
    if (self != 0)
        listener = &self->secondListener;
    return listener;
}

void DetachFromWorld(Attached* self)
{
    AddReference(self);
    if (self->world != 0) {
        RemoveFirstListener(self->world, FirstListener(self));
        RemoveSecondListener(self->world, SecondListener(self));
        self->world = 0;
        RemoveReference(self);
    }
    void* extra = self->extra;
    if (extra != 0) {
        self->extra = 0;
        ReleaseExtra(extra);
    }
    RemoveReference(self);
}
#endif

#ifdef ActivateGlobal
struct GlobalObject {
    UNKNOWN_METHODS4(1) UNKNOWN_METHODS4(2) UNKNOWN_METHODS4(3) UNKNOWN_METHODS4(4) UNKNOWN_METHODS4(5)
    UNKNOWN_METHODS4(6) UNKNOWN_METHODS4(7) UNKNOWN_METHODS4(8) UNKNOWN_METHODS4(9) UNKNOWN_METHODS4(10)
    UNKNOWN_METHODS4(11) UNKNOWN_METHODS4(12) UNKNOWN_METHODS4(13) UNKNOWN_METHODS4(14) UNKNOWN_METHODS4(15)
    UNKNOWN_METHODS4(16) UNKNOWN_METHODS4(17) UNKNOWN_METHODS4(18) UNKNOWN_METHODS4(19) UNKNOWN_METHOD(200)
    UNKNOWN_METHOD(201) UNKNOWN_METHOD(202)
    virtual void Start();
    char unknown04[0x30];
    char lock[0xc];
    unsigned users;
};
extern void* registry;
void* GetManager();
GlobalObject* FindGlobal(void** table, void* key);
void Prepare(GlobalObject* object);
void Register(GlobalObject* object);
void LeaveLock(void* lock);

void ActivateGlobal()
{
    GlobalObject* object = FindGlobal(&registry, GetManager());
    Prepare(object);
    Register(object);
    if (object->users == 1)
        object->Start();
    LeaveLock(object->lock);
}
#endif

#ifdef SetClampedValue
extern const float Minimum;
extern const float Maximum;
void StoreValue(void* target, const float& value);

void SetClampedValue(void*, void* target, const float* source)
{
    float value = *source;
    if (value < Minimum)
        value = Minimum;
    else if (value > Maximum)
        value = Maximum;
    StoreValue(target, value);
}
#endif

#ifdef GetColorFromSource
struct Color {
    float r, g, b, a;

    void Set(const Color& other)
    {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
    }
};
struct ColorState {
    char unknown00[0xc];
    Color color;
};
struct ColorSource {
    char unknown00[0x1c];
    ColorState* state;
};
struct FlaggedObject {
    char unknown00[0x20];
    unsigned char flags[4];
};
bool GetColorFromSource(const FlaggedObject* self, int index, const ColorSource* source, Color* result)
{
    if ((self->flags[index] & 0x40) != 0) {
        result->Set(source->state->color);
        return true;
    }
    return false;
}
#endif

#ifdef UpdateSequence
struct SequenceOwner {
    char unknown00[0x200];
    void* current;
};
void UpdateBase(SequenceOwner* self);
void UpdateMiddle(SequenceOwner* self);
void SetCurrent(SequenceOwner* self, void* current);

void UpdateSequence(SequenceOwner* self)
{
    UpdateBase(self);
    UpdateMiddle(self);
    SetCurrent(self, self->current);
}
#endif

#ifdef ForwardConverted
void* Convert(const char* source);
void Apply(void* self, void* value);

void ForwardConverted(void* self, const char* source)
{
    Apply(self, Convert(source + 8));
}
#endif

#ifdef MarkOwnerDirty
struct DirtyOwner {
    char unknown00[0xaf0];
    unsigned flags;
};
struct OwnedPart {
    int unknown00;
    UNKNOWN_METHODS4(1) UNKNOWN_METHODS4(2) UNKNOWN_METHODS4(3) UNKNOWN_METHODS4(4) UNKNOWN_METHODS4(5)
    virtual DirtyOwner* GetOwner();
};
void MarkOwnerDirty(OwnedPart* self)
{
    self->GetOwner()->flags |= 0x400;
}
#endif

#ifdef GetValueOrDefault
extern const float DefaultValue;
void* FindSource();
float ReadSource(void* source);

float GetValueOrDefault()
{
    void* source = FindSource();
    if (source == 0)
        return DefaultValue;
    return ReadSource(source);
}
#endif

#ifdef InsertCopy
struct TaggedValue {
    int value;
};
int InsertAt(void** self, int flags, void* table, TaggedValue* value);

int InsertCopy(void** self, const TaggedValue* value)
{
    TaggedValue copy = *value;
    return InsertAt(self, 0, *self, &copy);
}
#endif

#ifdef SwapValues
struct Value {
    int words[4];
};
void CopyValue(Value* target, const Value* source);
void AssignValue(Value* target, const Value* source);
void DestroyValue(Value* value, int release);

void SwapValues(Value* left, Value* right)
{
    Value saved;
    CopyValue(&saved, left);
    AssignValue(left, right);
    AssignValue(right, &saved);
    DestroyValue(&saved, -1);
}
#endif

#ifdef AddNamedMember
struct NamedMember {
    int unknown00[2];
    UNKNOWN_METHODS4(1) UNKNOWN_METHODS4(2) UNKNOWN_METHODS4(3) UNKNOWN_METHODS4(4) UNKNOWN_METHOD(5)
    virtual const char* GetName();
};
void AddMember(void* table, const char* name);

void AddNamedMember(char* self, NamedMember* member)
{
    AddMember(self + 0x10, member->GetName());
}
#endif

#ifdef ScaleColor
struct Color {
    float r, g, b, a;
};
void SetColor(void* self, float r, float g, float b, float a);

void ScaleColor(void* self, const Color* color, float scale)
{
    SetColor(self, scale * color->r, scale * color->g, scale * color->b, scale * color->a);
}
#endif

#ifdef ColorsAreEqual
struct ColorKey {
    float time;
    float r, g, b;
};
struct Triple {
    float r, g, b;

    Triple(const Triple& other) : r(other.r), g(other.g), b(other.b) {}
    bool operator==(const Triple& other) const { return r == other.r && g == other.g && b == other.b; }
};

bool ColorsAreEqual(const ColorKey* keys, unsigned count)
{
    if (count > 1) {
        Triple first = *(const Triple*)&keys[0].r;
        for (unsigned i = 1; i < count; ++i) {
            if (!(*(const Triple*)&keys[i].r == first))
                return false;
        }
    }
    return true;
}
#endif

#ifdef HandleEvent
struct Event {
    unsigned short kind;
    void* source;
};
struct EventOwner {
    char unknown00[0x1c];
    char* target;
};
struct Handle {
    void* id;
};
extern void* handleManager;
void GetHandle(Handle* result, void* manager, void* object);
void ProcessEvent(EventOwner* self, const Event* event);

inline void MakeHandle(Handle* result, void* manager, void* object)
{
    if (object == 0)
        result->id = 0;
    else
        GetHandle(result, manager, object);
}

void HandleEvent(EventOwner* self, const Event* event)
{
    char* object = self->target;
    if (object != 0)
        object += 8;
    Handle handle;
    MakeHandle(&handle, handleManager, object);
    if (event->source == handle.id && (int)event->kind == 15)
        ProcessEvent(self, event);
}
#endif

}
