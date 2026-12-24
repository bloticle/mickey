// Registration of Kynapse class descriptors: each descriptor type keeps its own list of up to 64 classes, keyed by name.
// REGISTER builds the add-or-replace step, CONSTRUCT the descriptor constructor that calls it.
// The meaning of the two creation callbacks, the kind argument and the shared flag word is provisional.
extern "C" {
struct ClassDescriptor;

struct ClassDescriptorList {
    ClassDescriptor* items[64];
    int count;
};

struct ClassDescriptor {
    const char* name;
    int field4;
    int index;
    const void* vtable;
    void* create;
    void* createArgument;
    unsigned int mask;
};

void __register_global_object(void* object, void* destructor, void* node);
int strcmp(const char* left, const char* right);

extern signed char listReady;
extern unsigned char listNeedsReset;
extern ClassDescriptorList descriptorList;
extern char listDestructorNode[];
void DestroyList();

static inline ClassDescriptorList& GetList()
{
    if (!listReady) {
        if (listNeedsReset)
            descriptorList.count = 0;
        listNeedsReset = 0;
        __register_global_object(&descriptorList, (void*)DestroyList, listDestructorNode);
        listReady = 1;
    }
    return descriptorList;
}

#ifdef REGISTER
unsigned char Register(ClassDescriptor* descriptor)
{
    ClassDescriptorList& list = GetList();
    ClassDescriptor** item;
    int count;
    const char* name = descriptor->name;
    int i = 0;
    item = list.items;
    count = list.count;
    for (; i < count; item++, i++) {
        if (strcmp((*item)->name, name) == 0) {
            list.items[i] = descriptor;
            return true;
        }
    }
    if (list.count == 64)
        return false;
    list.items[list.count] = descriptor;
    list.count++;
    return true;
}
#endif

#ifdef CONSTRUCT
unsigned char Register(ClassDescriptor* descriptor);
unsigned int AllocateMask();
extern const char descriptorVtable[];
extern unsigned int activeMask;

ClassDescriptor* Construct(ClassDescriptor* self, const char* name, void* create, void* createArgument,
                           unsigned int kind, int active)
{
    self->field4 = 0;
    self->vtable = descriptorVtable;
    self->name = name;
    if (!Register(self))
        self->index = -1;
    else
        self->index = GetList().count - 1;
    self->create = create;
    self->createArgument = createArgument;
    if (kind == 1)
        self->mask = AllocateMask();
    else
        self->mask = 0;
    if (active)
        activeMask |= self->mask;
    return self;
}
#endif

#ifdef CONSTRUCT_DERIVED
ClassDescriptor* ConstructBase(ClassDescriptor* self, const char* name, void* create, void* createArgument,
                               unsigned int kind, int active);
extern const char derivedVtable[];

ClassDescriptor* ConstructDerived(ClassDescriptor* self, const char* name, void* create, void* createArgument)
{
    ConstructBase(self, name, create, createArgument, 0, 0);
    self->vtable = derivedVtable;
    return self;
}
#endif

#ifdef INIT_GLOBAL
// Static initialisers of global descriptors.
extern ClassDescriptor globalDescriptor;
extern const char className[];
extern char globalDestructorNode[];
void DestroyDescriptor();
#ifdef CREATE_FUNCTION
void CREATE_FUNCTION();
void ConstructGlobal(ClassDescriptor* self, const char* name, void (*create)(), void* createArgument,
                     unsigned int kind, int active);
#define ARGUMENTS CREATE_FUNCTION, 0, 0, 0
#else
void ConstructGlobal(ClassDescriptor* self, const char* name, void* create, void* createArgument);
#define ARGUMENTS 0, 0
#endif

void InitGlobalDescriptor()
{
    ConstructGlobal(&globalDescriptor, className, ARGUMENTS);
    __register_global_object(&globalDescriptor, (void*)DestroyDescriptor, globalDestructorNode);
}
#endif

#ifdef IS_INTERNAL_NAME
const char* GetClassName(const void* object);

// True for classes whose registered name starts with an underscore.
bool HasInternalName(const void*, const void* object)
{
    if (object && GetClassName(object) && *GetClassName(object) == '_')
        return true;
    return false;
}
#endif
}
