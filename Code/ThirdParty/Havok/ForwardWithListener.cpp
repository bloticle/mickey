// Forward a query to a worker function together with a temporary listener object that
// wraps the caller's last argument. Names are descriptive; the classes are not identified.
class ListenerObject {
public:
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Reset();
};

struct Listener {
    const void* dispatch;
    int field04;
    void* target;
};

extern "C" {
extern const void* const BaseDispatch[];
extern const void* const WrapperDispatch[];
void Process(void* self, void* second, void* first, void* output, Listener* listener);
}

inline void ConstructBase(Listener* listener)
{
    listener->dispatch = BaseDispatch;
    ((ListenerObject*)listener)->Reset();
}

inline void ConstructWrapper(Listener* listener, void* target)
{
    ConstructBase(listener);
    listener->dispatch = WrapperDispatch;
    listener->target = target;
}

extern "C" void ForwardWithListener(void* self, void* first, void* second, void* output, void* target)
{
    Listener listener;
    ConstructWrapper(&listener, target);
    Process(self, second, first, output, &listener);
}
