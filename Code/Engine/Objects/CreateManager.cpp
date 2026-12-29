// Create a global manager object at startup. The manager combines a dispatch pair, a hash
// table, two float limits, a pooled list and a named member; its game class is unknown.
struct AllocationHint {
    unsigned value;
    AllocationHint(unsigned kind) : value(kind) {}
};

extern "C" {
struct HashTable;
struct Pool;
struct NamedMember;
extern const char BaseDispatch[];
extern const char ManagerDispatch[];
extern const char TableDispatch[];
extern const char MemberDispatch[];
extern const float InitialLimit;
extern const char* const EmptyName;

void* NiNewObject(unsigned size, const AllocationHint& hint);
void TableHash();
void TableCompare();
void PoolCreate();
void PoolDestroy();
void ConstructTable(HashTable* table, int buckets, int entrySize, void (*hash)(), void (*compare)());
void ConstructPool(Pool* pool, int count, int flags, void (*create)(), void (*destroy)());
void ConstructMember(NamedMember* member);
void ReservePool(Pool* pool, int count, int flags);
}

struct HashTable {
    const void* dispatch;
    int fields[7];
};
struct Pool {
    int fields[8];
};
struct SharedName {
    const char* text;
};
struct NamedMember {
    const void* dispatch;
    int fields[3];
    SharedName name;
    int field14;
};
struct Manager {
    const void* secondaryDispatch;
    const void* dispatch;
    HashTable table;
    float lowerLimit;
    float upperLimit;
    Pool pool;
    NamedMember member;
#ifdef MANAGER_EXTRA_BYTES
    char unknown68[MANAGER_EXTRA_BYTES];
#endif
};

extern "C" Manager* Instance;

inline void SetDispatch(Manager* manager, const char* table)
{
    manager->dispatch = table;
    manager->secondaryDispatch = table + 8;
}

inline void ConstructNamed(NamedMember* member)
{
    ConstructMember(member);
    member->dispatch = MemberDispatch;
    member->name.text = EmptyName;
    member->field14 = 0;
}

inline Manager* ConstructManager(Manager* manager)
{
    SetDispatch(manager, BaseDispatch);
    HashTable* table = &manager->table;
    ConstructTable(table, 8, 12, TableHash, TableCompare);
    table->dispatch = TableDispatch;
    manager->lowerLimit = InitialLimit;
    manager->upperLimit = InitialLimit;
    ConstructPool(&manager->pool, 3, 0, PoolCreate, PoolDestroy);
    ConstructNamed(&manager->member);
    ReservePool(&manager->pool, 20, 0);
    SetDispatch(manager, ManagerDispatch);
    return manager;
}

extern "C" void CreateManager()
{
    Manager* manager = (Manager*)NiNewObject(sizeof(Manager), AllocationHint(17));
    if (manager)
        ConstructManager(manager);
    Instance = manager;
}
