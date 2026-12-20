#pragma once

struct ScriptState;
typedef int (*ScriptFunction)(ScriptState*);
extern "C" {
extern const char scriptNames[];
struct Registry { ScriptState* state; };
extern Registry* scripts;
Registry* AllocateRegistry(unsigned);
void InitRegistry(Registry*);
void RegisterFunction(Registry*, const char*, ScriptFunction);

inline Registry* GetRegistry() {
    if (!scripts) {
        Registry* registry = AllocateRegistry(sizeof(Registry));
        if (registry)
            registry->state = 0;
        scripts = registry;
        InitRegistry(scripts);
    }
    return scripts;
}

}
