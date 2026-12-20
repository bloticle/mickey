#include "Scripting/ScriptArgs.h"

struct Objective {
    Name name;
    int current, required;
};
struct ObjectiveList {
    Objective** items;
    unsigned short count, capacity;
};
struct Objectives {
    char unknown00[8];
    unsigned char dirty, fade;
    char unknown0A[6];
    ObjectiveList list;
};

extern "C" {
extern int expectedArgs;
extern Objectives* objectives;
void Deallocate(void*);
void CopyText(Name*, const Name&);
void InitText(Name*, const char*);
void DestroyText(Name*, int);
int Matches(const Name*, const Name&);
int MatchesLiteral(const Name*, const char*);
void InsertObjective(ObjectiveList*, unsigned short, Objective**);
void FreeList(void*, Objective**);
void RefreshObjectives(Objectives*);
int FindObjective(Objectives*, const Name&);
void NewObjective(Objectives*, const Name&, int);
void IncrementObjective(Objectives*, const Name&, int);
bool ObjectiveComplete(Objectives*, const Name&);
void ClearObjective(Objectives*, const Name&);
void ClearAllObjectives(Objectives*);

#ifdef RANGE_NewObjective
void NewObjective(Objectives* self, const Name& name, int required) {
    int index = FindObjective(self, name);
    if (index < 0) {
        Objective* item = static_cast<Objective*>(AllocateStorage(sizeof(Objective)));
        if (item) {
            CopyText(&item->name, name);
            item->current = 0;
            item->required = required;
        }
        Objective* entry = item;
        InsertObjective(&self->list, self->list.count, &entry);
    } else {
        self->list.items[(unsigned short)index]->current = 0;
        self->list.items[(unsigned short)index]->required = required;
    }
    self->dirty = 1;
}
#endif

#ifdef RANGE_IncrementObjective
void IncrementObjective(Objectives* self, const Name& name, int amount) {
    int index = FindObjective(self, name);
    if (index >= 0) {
        self->list.items[(unsigned short)index]->current += amount;
        self->dirty = 1;
    }
}
#endif

#ifdef RANGE_ObjectiveComplete
bool ObjectiveComplete(Objectives* self, const Name& name) {
    int index = FindObjective(self, name);
    if (index >= 0) {
        Objective* item = self->list.items[(unsigned short)index];
        if (item->current == item->required)
            return true;
    }
    return false;
}
#endif

inline void DeleteObjective(Objective* item) {
    if (item) {
        DestroyText(&item->name, -1);
        Deallocate(item);
    }
}

#ifdef RANGE_ClearObjective
void ClearObjective(Objectives* self, const Name& name) {
    int index = FindObjective(self, name);
    if (index >= 0) {
        DeleteObjective(self->list.items[(unsigned short)index]);
        unsigned position = (unsigned short)index;
        --self->list.count;
        if (position != self->list.count)
            self->list.items[(unsigned short)position] = self->list.items[self->list.count];
    }
    RefreshObjectives(self);
}
#endif

#ifdef RANGE_ClearAllObjectives
void ClearAllObjectives(Objectives* self) {
    for (int i = 0; i < self->list.count; ++i)
        DeleteObjective(self->list.items[(unsigned short)i]);
    if (self->list.items) {
        unsigned allocator;
        self->list.count = 0;
        FreeList(&allocator, self->list.items);
        self->list.items = 0;
    }
    self->list.capacity = 0;
    RefreshObjectives(self);
}
#endif

#ifdef RANGE_FindObjective
int FindObjective(Objectives* self, const Name& name) {
    for (int i = 0; i < self->list.count; ++i)
        if (Matches(&self->list.items[(unsigned short)i]->name, name))
            return i;
    return -1;
}
#endif

#ifdef RANGE_OnObjectiveEvent
void OnObjectiveEvent(Objectives* self, const char* text) {
    Name event;
    InitText(&event, text);
    int fade = MatchesLiteral(&event, "ObjectiveFade");
    DestroyText(&event, -1);
    if (fade) self->fade = 1;
}
#endif

// Script entry points

#ifdef RANGE_Script_ObjectiveNew
int Script_ObjectiveNew(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "ScriptAddNewObjective", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle target;
    Name name = {emptyName};
    int value;
    PopInt(&args, value);
    PopName(&args, name);
    PopHandle(&args, target);
    NewObjective(objectives, name, value);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ObjectiveIncrement
int Script_ObjectiveIncrement(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 3, "ScriptIncrementObjective", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle target;
    Name name = {emptyName};
    int value;
    PopInt(&args, value);
    PopName(&args, name);
    PopHandle(&args, target);
    IncrementObjective(objectives, name, value);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ObjectiveComplete
int Script_ObjectiveComplete(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "ScriptObjectiveComplete", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle target;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, target);
    PushBool(&args, ObjectiveComplete(objectives, name));
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_ObjectiveClear
int Script_ObjectiveClear(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "ScriptClearObjective", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle target;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, target);
    ClearObjective(objectives, name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ObjectiveClearAll
int Script_ObjectiveClearAll(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptClearAllObjectives", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle target;
    PopHandle(&args, target);
    ClearAllObjectives(objectives);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
