#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct QuestGiver;
QuestGiver* FindQuestGiver(EntityView*);
QuestGiver* GetQuestGiver(EntityView*);
bool IsQuestGiver(QuestGiver*);
bool AutoQuestGiverDisabled(QuestGiver*);
void SetQuestGiver(QuestGiver*, bool);
void DisableAutoQuestGiver(QuestGiver*, bool);

#ifdef RANGE_Script_GetIsQuestGiver
int Script_GetIsQuestGiver(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_GetIsQuestGiver", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    QuestGiver* giver = FindQuestGiver(entity);
    if (!giver) {
        PushBool(&args, false);
        ReleaseArgs(&args, -1);
        return 1;
    }
    PushBool(&args, IsQuestGiver(giver));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_IsAutoQuestGiverDisabled
int Script_IsAutoQuestGiverDisabled(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_IsAutoQuestGiverDisabled", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    QuestGiver* giver = FindQuestGiver(entity);
    if (!giver) {
        PushBool(&args, false);
        ReleaseArgs(&args, -1);
        return 1;
    }
    PushBool(&args, AutoQuestGiverDisabled(giver));
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_SetIsQuestGiver
int Script_SetIsQuestGiver(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_SetIsQuestGiver", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool enabled;
    PopBool(&args, enabled);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    QuestGiver* giver = GetQuestGiver(entity);
    if (!giver) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    SetQuestGiver(giver, enabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_DisableAutoQuestGiver
int Script_DisableAutoQuestGiver(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_DisableAutoQuestGiver", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    bool disabled;
    PopBool(&args, disabled);
    PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    QuestGiver* giver = GetQuestGiver(entity);
    if (!giver) {
        ReleaseArgs(&args, -1);
        return 0;
    }
    DisableAutoQuestGiver(giver, disabled);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
