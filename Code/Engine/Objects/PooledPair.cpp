// Create the two worker objects of an owner through the global allocator. An
// optional hook is told about each allocation before the object is filled in.
struct Allocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int Allocate(unsigned size, void** out);
};
struct Worker {
    const void* methods;
    void* argument;
    unsigned unknown08;
    unsigned unknown0C;
    unsigned unknown10;
};
struct WorkerOwner {
    unsigned unknown00;
    void* context;
    Worker* first;
    Worker* second;
};

extern "C" {
extern Allocator* allocator;
extern void (*allocationHook)(void* storage, unsigned size, int result);
extern const char firstMethods[];
extern const char secondMethods[];

inline void* AllocateObject(unsigned size)
{
    void* storage = 0;
    int result = allocator->Allocate(size, &storage);
    if (allocationHook)
        allocationHook(storage, size, result);
    return storage;
}

inline Worker* InitWorker(Worker* worker, const void* methods, void* argument)
{
    if (worker) {
        worker->methods = methods;
        worker->argument = argument;
        worker->unknown08 = 0;
        worker->unknown0C = 0;
        worker->unknown10 = 0;
    }
    return worker;
}

void CreateWorkers(WorkerOwner* owner, void* context, void* first, void* second)
{
    owner->context = context;
    owner->first = InitWorker(static_cast<Worker*>(AllocateObject(sizeof(Worker))), firstMethods, first);
    owner->second = InitWorker(static_cast<Worker*>(AllocateObject(sizeof(Worker))), secondMethods, second);
}
}
