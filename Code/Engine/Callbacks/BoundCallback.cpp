// Wrap a target in a stack callback, then pass it to the function that uses it.
// The callback classes are unnamed so far. The base table is installed and used before the
// derived one, which is what an inlined base constructor calling a virtual function produces.
struct CallbackTable {
    const void* entries[5];
};

class CallbackBody {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Prepare();
};

extern "C" {
extern const CallbackTable BaseDispatch;
extern const CallbackTable BoundDispatch;
}

struct BoundCallback {
    const CallbackTable* dispatch;
    int reserved;
    void* target;

    BoundCallback(void* object) {
        dispatch = &BaseDispatch;
        reinterpret_cast<CallbackBody*>(this)->Prepare();
        target = object;
        dispatch = &BoundDispatch;
    }
};

extern "C" {
void Forward(void* second, void* first, void* third, BoundCallback* callback);

#ifdef MEMBER_FORM
void InvokeBound(void*, void* first, void* second, void* third, void* target)
#else
void InvokeBound(void* first, void* second, void* third, void* target)
#endif
{
    BoundCallback callback(target);
    Forward(second, first, third, &callback);
}
}
