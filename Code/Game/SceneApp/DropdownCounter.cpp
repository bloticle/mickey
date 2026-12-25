#include "Scripting/ScriptArgs.h"

struct DropdownEntry {
    Name icon;
    float current;
    float target;
    float max;
    int mode;
};

struct DropdownQueue {
    DropdownEntry** data;
    unsigned short count;
};

struct DropdownCounter {
    char pad00[0x28];
    DropdownQueue queue;
};

extern "C" {
extern int expectedArgs;
extern DropdownCounter* dropdownCounter;
extern void* ui;
void* Alloc(unsigned int);
void ConstructName(DropdownEntry*);
void CopyName(DropdownEntry*, const char*);
void QueueAppend(DropdownQueue*, unsigned short, DropdownEntry**);
void CallMovie(void*, const char*, const char*, const char*);
void DropdownCounter_Queue(DropdownCounter*, const Name&, int, int, int, int);
void DropdownCounter_Hide(DropdownCounter*);

#ifdef DRAFT_DropdownCounter_Queue
void DropdownCounter_Queue(DropdownCounter* self, const Name& icon,
                           int current, int target, int max, int mode) {
    DropdownEntry* entry = static_cast<DropdownEntry*>(Alloc(sizeof(DropdownEntry)));
    if (entry) {
        const char* text = icon.text;
        ConstructName(entry);
        CopyName(entry, text);
        float c = (float)current;
        float t = (float)target;
        float m = (float)max;
        entry->current = c;
        entry->target = t;
        entry->max = m;
        entry->mode = mode;
    }
    DropdownEntry* item = entry;
    QueueAppend(&self->queue, self->queue.count, &item);
}
#endif

#ifdef RANGE_DropdownCounter_Hide
void DropdownCounter_Hide(DropdownCounter*) {
    CallMovie(ui, "DropdownCounterCommand", "Hide", "");
}
#endif

#ifdef RANGE_Script_QueueDropdownCounter
int Script_QueueDropdownCounter(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "DropDownCounter_QueueDropdownCounter", expectedArgs);
    Name icon = {emptyName};
    int value;
    PopInt(&args, value);
    PopName(&args, icon);
    RetainName(&icon);
    Name copy = icon;
    DropdownCounter_Queue(dropdownCounter, copy, value, value, value, 0);
    ReleaseName(&copy);
    ReleaseName(&icon);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_ShowDropdownCounter
int Script_ShowDropdownCounter(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "DropDownCounter_ShowDropdownCounter", expectedArgs);
    Name icon = {emptyName};
    int value;
    PopInt(&args, value);
    PopName(&args, icon);
    RetainName(&icon);
    Name copy = icon;
    DropdownCounter_Queue(dropdownCounter, copy, value, value, value, 2);
    ReleaseName(&copy);
    ReleaseName(&icon);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_HideDropdownCounter
int Script_HideDropdownCounter(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, "DropDownCounter_HideDropdownCounter", expectedArgs);
    DropdownCounter_Hide(dropdownCounter);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
