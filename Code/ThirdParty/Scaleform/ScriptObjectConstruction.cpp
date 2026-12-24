// Constructors of ActionScript objects and prototypes in the Scaleform region, one unit per class.
// Each object carries two virtual tables (at 0xC and 0x10); prototypes add a third inside their last member.
// Class names are unknown. The tables are stored by hand so they can name the retail data.

extern "C" {
struct ScriptContext;

#define UNKNOWN_METHODS_4(n) virtual void method##n##0(); virtual void method##n##1(); \
    virtual void method##n##2(); virtual void method##n##3();

// The table pointer follows three words of the garbage collected base.
struct ScriptObjectPart {
    int collected[3];

    UNKNOWN_METHODS_4(0) UNKNOWN_METHODS_4(1) UNKNOWN_METHODS_4(2)
    UNKNOWN_METHODS_4(3) UNKNOWN_METHODS_4(4) UNKNOWN_METHODS_4(5)
    UNKNOWN_METHODS_4(6) UNKNOWN_METHODS_4(7) UNKNOWN_METHODS_4(8)
    virtual void method90();
    virtual void SetPrototype(ScriptContext* context, void* prototype);

    void SetTable(const char* table) { ((const char**)this)[3] = table; }
};

struct ScriptInterfacePart {
    virtual void method0();

    void SetTable(const char* table) { *(const char**)this = table; }
};

struct ScriptObject : ScriptObjectPart, ScriptInterfacePart {
    int members[7];
#ifdef EXTRA_MEMBER
    int extra;
#endif
};

struct PrototypeMember {
    int members[7];
    const char* table;
};

struct ScriptPrototype : ScriptObject {
    PrototypeMember prototype;
};

extern const char objectTables[];

static inline void SetTables(ScriptObject* self)
{
    self->ScriptObjectPart::SetTable(objectTables);
    self->ScriptInterfacePart::SetTable(objectTables + 0x14);
}

static inline void SetPrototypeTables(ScriptPrototype* self)
{
    SetTables(self);
    self->prototype.table = objectTables + 0xC4;
}

#ifdef CONSTRUCT_WITH_PROTOTYPE
void ConstructBase(ScriptObject* self, ScriptContext* context);

ScriptObject* ConstructObject(ScriptObject* self, ScriptContext* context, void* prototype)
{
    ConstructBase(self, context);
    SetTables(self);
#ifdef EXTRA_MEMBER
    self->extra = 0;
#endif
    self->SetPrototype(context, prototype);
    return self;
}
#endif

#ifdef CONSTRUCT_PROTOTYPE
void ConstructBase(ScriptPrototype* self, ScriptContext* context, void* prototype);
void ConstructPrototypeMember(PrototypeMember* member);
void InitPrototype(PrototypeMember* member, ScriptPrototype* self, ScriptContext* context, const void* constructor);

ScriptPrototype* ConstructObject(ScriptPrototype* self, ScriptContext* context, void* prototype, const void* constructor)
{
    ConstructBase(self, context, prototype);
    ConstructPrototypeMember(&self->prototype);
    SetPrototypeTables(self);
    InitPrototype(&self->prototype, self, context, constructor);
    return self;
}
#endif

#ifdef CONSTRUCT_NAMED_PROTOTYPE
void ConstructBase(ScriptPrototype* self, ScriptContext* context, void* prototype, const void* constructor);
extern const char functionTable[];
void AddFunctions(PrototypeMember* member, ScriptPrototype* self, ScriptContext* context, const void* functions,
                  const char* flags);

ScriptPrototype* ConstructObject(ScriptPrototype* self, ScriptContext* context, void* prototype, const void* constructor)
{
    ConstructBase(self, context, prototype, constructor);
    SetPrototypeTables(self);
    char flags = 1;
    AddFunctions(&self->prototype, self, context, functionTable, &flags);
    return self;
}
#endif

#ifdef CONSTRUCT_FUNCTION
void Invoke(void* call);
void ConstructBase(ScriptObject* self, ScriptContext* context, void (*invoke)(void* call));
extern const char functionTable[];
void AddFunctions(ScriptInterfacePart* target, ScriptContext* context, const void* functions, int flags);

ScriptObject* ConstructObject(ScriptObject* self, ScriptContext* context)
{
    ConstructBase(self, context, Invoke);
    SetTables(self);
    AddFunctions(self, context, functionTable, 7);
    return self;
}
#endif

#ifdef FINISH_MEMBERS
struct ReferenceArray {
    void** items;
    unsigned int count;
};

struct ReferenceOwner {
    char base[0x34];
    int first[3];
    int second[3];
    ReferenceArray* references;
};

void FinishBase(ReferenceOwner* self);
void FinishTable(void* table);
void FinishReference(void* reference);

void FinishMembers(ReferenceOwner* self)
{
    FinishBase(self);
    FinishTable(self->first);
    FinishTable(self->second);
    if (self->references) {
        unsigned int count = self->references->count;
        for (unsigned int i = 0; i < count; i++) {
            void* reference = self->references->items[i];
            if (reference)
                FinishReference(reference);
        }
    }
}
#endif
}
