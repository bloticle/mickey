#pragma once
#include "Entities/GeneralEntityView.h"
#include "Name.h"

struct ChildList;
extern "C" {
ChildList* GetChildren(EntityView*);
JPSGeneralEntity* ChildAt(ChildList*, unsigned);
JPSGeneralEntity* FindChild(ChildList*, const Name&);
unsigned CountChildren(ChildList*);
}
