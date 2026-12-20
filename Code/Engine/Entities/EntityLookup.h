#pragma once
#include "Entities/EntityHandle.h"

struct EntityView;
extern "C" {
EntityView* Resolve(World*, const Handle&);
void GetHandle(Handle*, World*, EntityView*);
}
