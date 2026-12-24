// Find a registered object by name in a lazily constructed table of up to 64 pointers.
// Every type keeps its own table; the entry type is only known to start with its name.
// The one-time setup is spelled out because its guard and table have separate retail labels.

struct NamedObject {
    const char* name;
};

struct ObjectTable {
    NamedObject* entries[64];
    int count;
};

extern "C" {
int strcmp(const char* a, const char* b);
extern ObjectTable table;
extern signed char tableReady;
extern bool clearTable;
extern char tableCleanup[];
void DestroyTable(ObjectTable* self);
void __register_global_object(void* object, void* destructor, void* node);
}

inline ObjectTable& GetTable()
{
    if (!tableReady) {
        if (clearTable)
            table.count = 0;
        clearTable = false;
        __register_global_object(&table, (void*)DestroyTable, tableCleanup);
        tableReady = 1;
    }
    return table;
}

extern "C" NamedObject* FindByName(const char* name)
{
    if (!name)
        return 0;
    ObjectTable& objects = GetTable();
    NamedObject** entry;
    int count, i;
    for (i = 0, entry = objects.entries, count = objects.count; i < count; entry++, i++) {
        if (strcmp((*entry)->name, name) == 0)
            return objects.entries[i];
    }
    return 0;
}
