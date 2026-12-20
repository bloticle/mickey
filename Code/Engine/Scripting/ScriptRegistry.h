#pragma once

struct ScriptState;
typedef int (*ScriptFunction)(ScriptState*);
extern "C" {
struct Registry { ScriptState* state; };
extern Registry* scripts;
void* AllocateStorage(unsigned);
void InitRegistry(Registry*);
void RegisterFunction(Registry*, const char*, ScriptFunction);

inline Registry* GetRegistry() {
    if (!scripts) {
        Registry* registry = static_cast<Registry*>(AllocateStorage(sizeof(Registry)));
        if (registry)
            registry->state = 0;
        scripts = registry;
        InitRegistry(scripts);
    }
    return scripts;
}

}
