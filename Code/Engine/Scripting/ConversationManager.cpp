#include "ConversationSequence.h"

using namespace Dialogue;

extern "C" {
extern void* globalState;
extern const float zero, maxDistance;
bool CheckGlobal(Sequence*);
bool ReadGlobal(void*, const Name&, short&);
bool HasQuestSteps(Sequence*);
bool BranchHasQuestSteps(Branch*);
bool TestSequence(Sequence*, const Handle&);
bool LoadSteps(Sequence*, void*, void*, void*);
bool UnloadSteps(Sequence*);
Handle* GetActor(Conversation*);
void PushSequence(Conversation*, Sequence*, float);
bool IsPlaying(SequenceManager*, const Handle&, const Name&);
bool IsActive(Conversation*);
bool IsUnskippable(Sequence*);
Sequence* GetRootSequence(Conversation*);
Sequence** GetSequence(LookupTable*, const Name&);
bool HasNames(LookupTable*, const Handle&);
Array<Name>* NamesFor(LookupTable*, const Handle&);
bool CanStart(SequenceManager*, const Handle&, const Name&, bool);
void* GetQuestGiver(EntityView*);
bool AutoQuestGiverDisabled(void*);
bool IsQuestGiver(void*);
float GetBeckonRadius(void*);
float Distance(EntityView*, EntityView*);
float DistanceSquared(EntityView*, EntityView*);
bool HasRole(LookupTable*, const Name&);
Array<Handle>* RoleActors(LookupTable*, const Name&);
bool HasBindings(Sequence*);

#ifdef RANGE_TestSequence
bool TestSequence(Sequence* sequence, const Handle& actor) {
    short alreadyPlayed = 0;
    if (CheckGlobal(sequence) && ReadGlobal(globalState, sequence->key, alreadyPlayed) && alreadyPlayed)
        return false;
    return sequence->condition->Test(actor);
}
#endif

#ifdef RANGE_HasQuestSteps
bool HasQuestSteps(Sequence* sequence) {
    for (int i = 0; i < sequence->steps.count; ++i) {
        if (sequence->steps[i]->Type() == 3 || sequence->steps[i]->Type() == 4)
            return true;
        if (sequence->steps[i]->Type() == 6 && BranchHasQuestSteps(static_cast<Branch*>(sequence->steps[i])))
            return true;
    }
    return false;
}
#endif

#ifdef RANGE_StepAt
Step* StepAt(Sequence* sequence, int index) {
    return sequence->steps[index];
}
#endif

#ifdef RANGE_IsBlocking
bool IsBlocking(Sequence* sequence) {
    return (sequence->flags & 0x100) == 0;
}
#endif

#ifdef RANGE_IsPassive
bool IsPassive(Sequence* sequence) {
    int count = sequence->steps.count;
    if (count > 0) return sequence->steps[0]->Type() == 5;
    return false;
}
#endif

#ifdef RANGE_StartSequence
void StartSequence(Sequence* sequence) {
    for (int i = 0; i < sequence->steps.count; ++i)
        sequence->steps[i]->Start();
}
#endif

#ifdef RANGE_BindSequence
void BindSequence(Sequence* sequence, const Handle&) {
    ++sequence->bindings;
}
#endif

#ifdef RANGE_HasBindings
bool HasBindings(Sequence* sequence) {
    return sequence->bindings != 0;
}
#endif

#ifdef RANGE_LoadSteps
bool LoadSteps(Sequence* sequence, void* owner, void* errors, void* assets) {
    for (int i = 0; i < sequence->steps.count; ++i)
        sequence->steps[i]->Load(owner, errors, assets);
    return true;
}
#endif

#ifdef RANGE_UnloadSteps
bool UnloadSteps(Sequence* sequence) {
    bool ok = true;
    for (int i = 0; i < sequence->steps.count; ++i)
        ok = sequence->steps[i]->Unload() && ok;
    return ok;
}
#endif

#ifdef RANGE_BranchHasQuestSteps
bool BranchHasQuestSteps(Branch* branch) {
    for (int i = 0; i < branch->options.count; ++i)
        if (HasQuestSteps(branch->options[i])) return true;
    return false;
}
#endif

#ifdef RANGE_ChooseBranch
void ChooseBranch(Branch* branch, Conversation* conversation, float time) {
    for (int i = 0; i < branch->options.count; ++i) {
        if (TestSequence(branch->options[i], *GetActor(conversation)) || i == branch->options.count) {
            PushSequence(conversation, branch->options[i], time);
            break;
        }
    }
}
#endif

#ifdef RANGE_LoadBranches
bool LoadBranches(Branch* branch, void* owner, void* errors, void* assets) {
    bool ok = true;
    for (int i = 0; i < branch->options.count; ++i)
        ok = LoadSteps(branch->options[i], owner, errors, assets) && ok;
    return ok;
}
#endif

#ifdef RANGE_UnloadBranches
bool UnloadBranches(Branch* branch) {
    bool ok = true;
    for (int i = 0; i < branch->options.count; ++i)
        ok = UnloadSteps(branch->options[i]) && ok;
    return ok;
}
#endif

#ifdef RANGE_CanStart
bool CanStart(SequenceManager* self, const Handle& actor, const Name& name, bool checkDistance) {
    if (IsPlaying(self, actor, name)) return false;
    if (checkDistance) {
        void* giver = GetQuestGiver(ResolveEntity(actor));
        if (giver) {
            float radius = GetBeckonRadius(giver);
            if (radius <= zero) return false;
            World* registry = world;
            Handle source(Handle::ForWrite), player(Handle::ForWrite);
            player = registry->player;
            source = actor;
            EntityView* a = source.id == 0 ? 0 : Resolve(registry, source);
            EntityView* b = player.id == 0 ? 0 : Resolve(registry, player);
            if (Distance(a, b) > radius) return false;
        }
    }
    return TestSequence(*GetSequence(&self->sequences, name), actor);
}
#endif

#ifdef RANGE_HasAvailableQuest
bool HasAvailableQuest(SequenceManager* self, const Handle& actor) {
    void* giver = GetQuestGiver(ResolveEntity(actor));
    if (giver) {
        if (AutoQuestGiverDisabled(giver))
            return IsQuestGiver(giver);
        if (HasNames(&self->names, actor)) {
            for (int i = 0; i < NamesFor(&self->names, actor)->count; ++i) {
                if (CanStart(self, actor, (*NamesFor(&self->names, actor))[i], false) &&
                    HasQuestSteps(*GetSequence(&self->sequences, (*NamesFor(&self->names, actor))[i])))
                    return true;
            }
        }
    }
    return false;
}
#endif

#ifdef RANGE_AnyConversationActive
bool AnyConversationActive(SequenceManager* self) {
    for (int i = 0; i < self->playing.count; ++i)
        if (IsActive(self->playing[i])) return true;
    return false;
}
#endif

#ifdef RANGE_UnskippableActor
Handle UnskippableActor(SequenceManager* self) {
    for (int i = 0; i < self->playing.count; ++i)
        if (IsActive(self->playing[i]) && GetRootSequence(self->playing[i]) &&
            IsUnskippable(GetRootSequence(self->playing[i])))
            return *GetActor(self->playing[i]);
    return Handle();
}
#endif

#ifdef RANGE_NearestRoleActor
Handle NearestRoleActor(SequenceManager* self, const Name& role, const Handle& actor) {
    Handle best;
    float minimum = maxDistance;
    if (HasRole(&self->roles, role)) {
        for (int i = 0; i < RoleActors(&self->roles, role)->count; ++i) {
            if (!actor.id || !(*RoleActors(&self->roles, role))[i].id) continue;
            Handle source(Handle::ForWrite), candidate(Handle::ForWrite);
            candidate = (*RoleActors(&self->roles, role))[i];
            World* registry = world;
            source = actor;
            EntityView* a = source.id == 0 ? 0 : Resolve(registry, source);
            EntityView* b = candidate.id == 0 ? 0 : Resolve(registry, candidate);
            float distance = DistanceSquared(a, b);
            if (distance < minimum) {
                best = (*RoleActors(&self->roles, role))[i];
                minimum = distance;
            }
        }
    }
    return best;
}
#endif
}
