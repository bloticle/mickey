#include "Entities/ActorView.h"
#include "Entities/EntityLookup.h"

extern "C" int SetComponentDisabled(const Handle& target, const Name& name, bool disabled) {
    unsigned count;
    bool match;
    Actor* actor;
    unsigned i;
    actor = reinterpret_cast<Actor*>(ResolveEntity(target));
    if (!actor) return 0;
    count = actor->ComponentCount();
    for (i = 0; i < count; ++i) {
        ActorComponentView* component = static_cast<ActorComponentView*>(actor->ComponentAt(i));
        ReturnedName current = component->GetComponentName();
        match = current.text == name.text;
        ReleaseName(&current);
        if (match) {
            component->SetDisabled(disabled);
            return 0;
        }
    }
    return 0;
}
