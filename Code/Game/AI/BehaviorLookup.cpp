#include "Brain.h"

// Each specialization identifies its behavior by the factory returned by
// the first virtual method. The array can change during the virtual call.
extern "C" Behavior* CreateBehavior();

inline Behavior* Lookup(Brain* brain) {
    for (int i = 0; i < brain->behaviorCount; ++i) {
        if (brain->BehaviorAt(i)->GetFactory() == CreateBehavior)
            return brain->BehaviorAt(i);
    }
    return 0;
}

extern "C" Behavior* FindBehavior(Brain* brain) {
    return Lookup(brain);
}
