// Start-up and shut-down functions for global objects, registries and singletons.
// One body per define; every global is bound per unit and the types are not named yet.
extern "C" {
void __register_global_object(void* object, void* destructor, void* node);

#ifdef DestroyInstance
struct Instance;
extern char InstanceLock[];
extern Instance* instance;
void EnterLock(void* lock);
void LeaveLock(void* lock);
void DestroyObject(Instance* object, int release);
void NiDeleteObject(void* object, unsigned size);

void DestroyInstance()
{
    EnterLock(InstanceLock);
    Instance* object = instance;
    if (object != 0) {
        DestroyObject(object, 0);
        NiDeleteObject(object, 0x18);
    }
    instance = 0;
    LeaveLock(InstanceLock);
}
#endif

#ifdef RegisterNamed
extern char Guard[];
extern char Descriptor[];
extern const char Names[];
extern char Base[];
void InitializeGuard(void* guard);
void RegisterDescriptor(void* descriptor, const char* name, void* base);

void RegisterNamed()
{
    InitializeGuard(Guard);
    RegisterDescriptor(Descriptor, Names + NAME_OFFSET, Base);
}
#endif

#ifdef InitializeEmptyArray
struct EmptyArray {
    int data;
    int size;
    int capacity;
};
extern EmptyArray array;
extern char DestructorNode[];
void DestroyArray();

void InitializeEmptyArray()
{
    array.data = 0;
    array.size = 0;
    array.capacity = 0;
    __register_global_object(&array, DestroyArray, DestructorNode);
}
#endif

#ifdef CacheType
extern void* cachedType;
void* GetType();

void CacheType()
{
    cachedType = GetType();
}
#endif

#ifdef InitializeGlobalClass
extern char object[];
extern const char Descriptor[];
extern char DestructorNode[];
void ConstructClass(void* object, const void* descriptor, int first, int second, int third, int fourth);
void DestroyClass();

void InitializeGlobalClass()
{
    ConstructClass(object, Descriptor, 0, 0, 0, 0);
    __register_global_object(object, DestroyClass, DestructorNode);
}
#endif

#ifdef CreateGlobalInstance
struct GlobalObject {
    const char* dispatch;
    const char* secondDispatch;
};
extern const char Dispatch[];
extern GlobalObject* instance;
void* NiNewObject(unsigned size, unsigned* flags);
void ConstructObject(GlobalObject* object);

inline GlobalObject* NewGlobalObject()
{
    unsigned flags = 0x11;
    GlobalObject* object = (GlobalObject*)NiNewObject(0x80, &flags);
    if (object != 0) {
        ConstructObject(object);
        object->secondDispatch = Dispatch;
        object->dispatch = Dispatch + 8;
    }
    return object;
}

void CreateGlobalInstance()
{
    instance = NewGlobalObject();
}
#endif

#if defined(DescribeEnumClass) || defined(DescribeMemberClass)
struct TypeInfo {
    const char* name;
    void (*finish)();
    void (*cleanup)();
    int unknown0C;
};
extern char classObject[];
extern const char Name[];
extern const char Members[];
extern TypeInfo typeInfo;
void Finish();
void Cleanup();
void ConstructClass(void* self, const char* name, const void* parent, int size, const void* interfaces, int interfaceCount,
                    const void* enums, int enumCount, const void* members, int memberCount, const void* defaults,
                    const void* attributes, int flags, int version);
#endif

#ifdef DescribeMemberClass
void DescribeMemberClass()
{
    ConstructClass(classObject, Name, 0, 8, 0, 0, 0, 0, Members, 2, 0, 0, 0, 0);
    typeInfo.name = Name;
    typeInfo.finish = Finish;
    typeInfo.cleanup = Cleanup;
    typeInfo.unknown0C = 0;
}
#endif

#ifdef DescribeEnumClass
void DescribeEnumClass()
{
    ConstructClass(classObject, Name, 0, 1, 0, 0, Members, 1, 0, 0, 0, 0, 0, 0);
    typeInfo.name = Name;
    typeInfo.finish = 0;
    typeInfo.cleanup = Cleanup;
    typeInfo.unknown0C = 0;
}
#endif
}
