// Allocate a callback wrapper from the shared pool and store it in the caller's
// pointer. The bound arguments are copied before the base constructor runs.
struct Pool;
struct Binding {
    void* object;
    int offset;
    void* function;
};
struct Callback {
    unsigned references;
    const void* methods;
    unsigned unknown08;
    void* context;
    Binding binding;
};

extern "C" {
extern Pool* callbackPool;
extern const char callbackMethods[];
void* PoolAllocate(Pool* pool, unsigned size, int alignment);
void ConstructCallbackBase(Callback* callback);

inline Callback* InitCallback(Callback* callback, void* context, Binding binding)
{
    ConstructCallbackBase(callback);
    callback->methods = callbackMethods;
    callback->context = context;
    callback->binding = binding;
    return callback;
}

void CreateCallback(Callback** out, void* context, const Binding& binding)
{
    Callback* callback = static_cast<Callback*>(PoolAllocate(callbackPool, sizeof(Callback), 0));
    if (callback)
        InitCallback(callback, context, binding);
    *out = callback;
}
}
