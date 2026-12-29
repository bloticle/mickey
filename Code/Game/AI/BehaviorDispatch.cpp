// REL dispatch records. Method addresses are stored here, never called through
// this erased signature. See BehaviorManager.cpp for the known call signatures.
typedef void (*Method)();

struct DispatchHeader {
    const void* typeInfo;
    int adjustment;
};

template<unsigned Count>
struct Interface {
    DispatchHeader header;
    Method methods[Count];
};

struct BehaviorDispatch {
    DispatchHeader header;
    Method GetFactory;
    Method Unknown0C;
    Method LoadSettings;
    Method Unknown14;
    Method Shutdown;
    Method CanRun;
    Method Unknown20;
    Method Unknown24;
    Method Unknown28;
    Method Unknown2C;
    Method GetName;
    Method GetConfigName;
    Method Unknown38;
    Method Configure;
    Method Destroy;
    Method Requirement;
    Method UpdateBackground;
    Method Unknown4C;
    Method Exit;
    Method Update;
    Method OnTaskFinished;
    Method OnEvent;
    Method OnAnyEvent;
};
