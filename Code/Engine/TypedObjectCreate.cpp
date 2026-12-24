// Allocate a small object from a global allocator, construct it, and record
// its class in a table the first time one is made. Class names are unknown.
class ObjectAllocator {
public:
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual int Allocate(unsigned bytes, void** memory);
};

struct ClassRecord {
    int word;
    const void* dispatch;
};

struct ClassTable {
    ClassRecord* records[0xF00];
    int count;
};

struct TypedObject {
    const void* dispatch;
    int words[OBJECT_WORDS];
};

typedef void (*AllocationHook)(void* memory, unsigned bytes, int result);

extern "C" {
extern ObjectAllocator* objectAllocator;
extern AllocationHook allocationHook;
extern const char objectTable[];
extern ClassRecord classRecord;
extern ClassTable classTable;
extern signed char classTableReady;
void ConstructBase(TypedObject* self, void* first, void* second);
}

inline void* AllocateObject(unsigned bytes)
{
    void* memory = 0;
    int result = objectAllocator->Allocate(bytes, &memory);
    if (allocationHook)
        allocationHook(memory, bytes, result);
    return memory;
}

inline ClassTable& GetClassTable()
{
    if (!classTableReady) {
        classTable.count = 0;
        classTableReady = 1;
    }
    return classTable;
}

inline void RecordClass(const void* dispatch)
{
    if (classRecord.dispatch == 0) {
        classRecord.dispatch = dispatch;
        ClassTable& table = GetClassTable();
        table.records[table.count++] = &classRecord;
    }
}

extern "C" TypedObject* CreateObject(void* first, void* second)
{
    TypedObject* object = (TypedObject*)AllocateObject(sizeof(TypedObject));
    if (object) {
        ConstructBase(object, first, second);
        object->dispatch = objectTable;
    }
    RecordClass(object->dispatch);
    return object;
}
