// Start-up functions: construct a static object, cache registered handles and queue the
// destructor. Static blocks are bound as one structure because retail addresses their
// members from one base. The registered types are not named yet.
struct TypeRecord {
    const char* name;
    const TypeRecord* base;
};

extern "C" {
void ConstructType(TypeRecord* type, const char* name, const TypeRecord* base);
extern const char TypeName[];
extern const TypeRecord BaseType;
void* __register_global_object(void* object, void* destroy, void* chain);
#ifndef NAME_OFFSET
#define NAME_OFFSET 0
#endif

#ifdef CACHE_FIVE_AND_REGISTER
struct StaticBlock {
    void* handles[6];
    TypeRecord type;
};
extern StaticBlock Statics;
void* GetFirst();
void* GetSecond();
void* GetThird();
void* GetFourth();
void* GetFifth();

void CacheFiveAndRegister()
{
    StaticBlock* block = &Statics;
    block->handles[0] = GetFirst();
    block->handles[1] = GetSecond();
    block->handles[2] = GetThird();
    block->handles[3] = GetFourth();
    block->handles[4] = GetFifth();
    ConstructType(&block->type, TypeName + 0xE, &BaseType);
}
#endif

#ifdef CACHE_THREE
extern void* Statics[3];
void* GetFirst();
void* GetSecond();
void* GetThird();

void CacheThree()
{
    void** handles = Statics;
    handles[0] = GetFirst();
    handles[1] = GetSecond();
    handles[2] = GetThird();
}
#endif

#ifdef REGISTER_GUARDED_TYPE
extern char Guard[];
extern TypeRecord TypeObject;
void InitializeGuard(void* guard);

void RegisterGuardedType()
{
    InitializeGuard(Guard);
    ConstructType(&TypeObject, TypeName + NAME_OFFSET, &BaseType);
}
#endif

#ifdef CONSTRUCT_STATIC_OBJECT
extern char Object[], Argument[], Storage[], Chain[];
void Callback();
void ConstructObject(void* object, void* argument, void (*callback)(), void* storage);
void DestroyObject(void* object, int release);

void ConstructStaticObject()
{
    ConstructObject(Object, Argument, Callback, Storage);
    __register_global_object(Object, DestroyObject, Chain);
}
#endif

#ifdef FILL_CALLBACKS
void CallbackA();
void CallbackB();
void CallbackC();
void CallbackD();
void CallbackE();
void CallbackF();
typedef void (*Callback)();
struct CallbackTable {
    int unknown0[12];
    Callback entries[7];
};

int FillCallbacks(void*, CallbackTable* table)
{
    table->entries[1] = CallbackA;
    table->entries[0] = CallbackB;
    table->entries[2] = CallbackC;
    table->entries[3] = CallbackD;
    table->entries[4] = 0;
    table->entries[5] = CallbackE;
    table->entries[6] = CallbackF;
    return 1;
}
#endif
}
