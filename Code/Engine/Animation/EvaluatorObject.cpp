// Object plumbing repeated by each animation evaluator and similar streamable classes:
// creation, cloning, copying, destruction and type registration. The type names registered
// here (NiBSplineCompColorEvaluator and others) identify the family; member names are provisional.
#include "NiSystem/NiMemObject.h"
#include "ReferenceCount.h"

struct Streamable {
    virtual void Destroy(int release);
    virtual void DeleteThis();
    unsigned references;
};

// Constructor arguments: a type tag that must hold -1, then storage holding the old object.
struct ReuseRequest {
    int* tag;
    Streamable* storage;
};

struct CloneProcess;

extern "C" {
Streamable* Construct(void* storage);
Streamable* CreateNew();
void CopyMembers(const Streamable* from, Streamable* to, CloneProcess* process);
void DestroyBase(void* object, int release);

#ifdef CREATE
Streamable* Create(ReuseRequest* request, unsigned count)
{
    Streamable* object = 0;
    if (count == 2 && request != 0 && *request->tag == -1) {
        object = request->storage;
        unsigned references = object->references;
        object->Destroy(-1);
        if (object != 0)
            Construct(object);
        for (unsigned i = 0; i < references; i++)
            IncrementReference(object->references);
    }
#ifdef OBJECT_SIZE
    if (object == 0) {
        unsigned flags = 0;
        void* storage = NiNewObject(OBJECT_SIZE, &flags);
        if (storage != 0)
            storage = Construct(storage);
        object = (Streamable*)storage;
    }
    return object;
#else
    return object != 0 ? object : CreateNew();
#endif
}
#endif

#ifdef CLONE
Streamable* Clone(const Streamable* self, CloneProcess* process)
{
    unsigned flags = 0;
    void* storage = NiNewObject(OBJECT_SIZE, &flags);
    if (storage != 0)
        storage = Construct(storage);
    Streamable* copy = (Streamable*)storage;
    CopyMembers(self, copy, process);
    return copy;
}
#endif

#ifdef DESTROY_NESTED
static inline void DestroyMiddle(void* object)
{
    if (object != 0)
        DestroyBase(object, 0);
}

void* DestroyObject(void* object, int release)
{
    if (object != 0) {
        DestroyMiddle(object);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef DESTROY
void* DestroyObject(void* object, int release)
{
    if (object != 0) {
        DestroyBase(object, 0);
        if (release > 0)
            NiDeleteObject(object, OBJECT_SIZE);
    }
    return object;
}
#endif

#ifdef CONSTRUCT_TWO_FLOATS
struct Evaluator {
    const void* const* dispatch;
    char base[0x34];
    float offset;
    float halfRange;
};
extern const float unsetValue;
extern const void* const EvaluatorDispatch[];
void ConstructBase(Evaluator* self);

Evaluator* ConstructEvaluator(Evaluator* self)
{
    ConstructBase(self);
    self->dispatch = EvaluatorDispatch;
    self->offset = unsetValue;
    self->halfRange = unsetValue;
    return self;
}
#endif

#ifdef STREAM_ARRAY
struct Evaluator {
    char base[MEMBER_OFFSET];
    float values[2];
};
struct Stream;
void StreamBase(Evaluator* self, Stream* stream);
void StreamFloats(Stream* stream, float* values, int count);

void StreamEvaluator(Evaluator* self, Stream* stream)
{
    StreamBase(self, stream);
    StreamFloats(stream, self->values, 2);
}
#endif

#ifdef STREAM_TIMES
struct Evaluator {
    char base[0x1c];
    char times[0x10];
    void* data;
};
struct Stream;
void StreamBase(Evaluator* self, Stream* stream);
void StreamPosture(void* posture, Stream* stream);
void StreamHandle(Stream* stream, void** value);

void StreamEvaluator(Evaluator* self, Stream* stream)
{
    StreamBase(self, stream);
    StreamPosture(self->times, stream);
    StreamHandle(stream, &self->data);
}
#endif

#ifdef REGISTER_TYPE
struct TypeGlobals {
    int ids[5];
    int unknown14;
    char type[1];
};
extern TypeGlobals globals;
extern const char typeName[];
extern char baseType[];
int NextId0();
int NextId1();
int NextId2();
int NextId3();
int NextId4();
void ConstructType(void* type, const char* name, void* base);

void RegisterType()
{
    TypeGlobals& type = globals;
    type.ids[0] = NextId0();
    type.ids[1] = NextId1();
    type.ids[2] = NextId2();
    type.ids[3] = NextId3();
    type.ids[4] = NextId4();
    ConstructType(type.type, typeName, baseType);
}
#endif

#ifdef EVALUATOR_SIZE
struct Evaluator;
bool HasScratchPad(Evaluator* self, int channel, void* a, void* b, unsigned* size);

bool GetScratchPadSize(Evaluator* self, int channel, void* a, void* b, unsigned* size)
{
    if (!HasScratchPad(self, channel, a, b, size))
        return false;
    if (*size != 0)
        *size = 0x1c;
    return true;
}
#endif

#ifdef SETUP_SCRATCH
struct ScratchFloats {
    int unknown0[5];
    float offset;
    float halfRange;
};
struct ScratchPad {
    int unknown0[5];
    void (*evaluate)();
    ScratchFloats* floats;
};
struct Evaluator {
    char base[0x20];
    unsigned char types[0x18];
    float offset;
    float halfRange;
};
struct Handle32 {
    int value;
};
void Evaluate();
bool SetupBase(Evaluator* self, int channel, ScratchPad* pad, void* a, void* b, void* c, Handle32* d);

bool SetupScratchPad(Evaluator* self, int channel, ScratchPad* pad, void* a, void* b, void* c, Handle32* d)
{
    Handle32 copy = *d;
    if (!SetupBase(self, channel, pad, a, b, c, &copy))
        return false;
    if (self->types[channel] & 0x40)
        return true;
    pad->evaluate = Evaluate;
    ScratchFloats* floats = pad->floats;
    floats->offset = self->offset;
    floats->halfRange = self->halfRange;
    return true;
}
#endif

#ifdef CLONE_SHARED
Streamable* Clone(const Streamable* self, CloneProcess* process)
{
    Streamable* copy = CreateNew();
    CopyMembers(self, copy, process);
    return copy;
}
#endif

#ifdef CONSTRUCT_CONSTANT
struct ConstantEvaluator {
    const void* const* dispatch;
    char base[0x20];
    float value;
};
extern const void* const EvaluatorDispatch[];
extern const float unsetValue;
void ConstructBase(ConstantEvaluator* self);
void Initialize(ConstantEvaluator* self);

ConstantEvaluator* ConstructConstant(ConstantEvaluator* self
                                     )
{
    ConstructBase(self);
    self->dispatch = EvaluatorDispatch;
    self->value = unsetValue;
    return self;
}
#endif

#ifdef CONSTANT_VALUE
struct ConstantEvaluator {
    char base[0x20];
    unsigned char types[4];
    float value;
};

bool GetConstantValue(const ConstantEvaluator* self, int channel, float* value)
{
    if (self->types[channel] & 0x40) {
        *value = self->value;
        return true;
    }
    return false;
}
#endif

#ifdef COPY_CONSTANT
struct ConstantEvaluator {
    char base[0x24];
    float value;
};
void CopyBase(const ConstantEvaluator* from, ConstantEvaluator* to, CloneProcess* process);

void CopyConstant(const ConstantEvaluator* from, ConstantEvaluator* to, CloneProcess* process)
{
    CopyBase(from, to, process);
    to->value = from->value;
}
#endif
}
