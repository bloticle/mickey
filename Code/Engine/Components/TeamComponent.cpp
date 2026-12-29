#include "TeamComponent.h"
#include "Scripting/ScriptContext.h"

struct TeamProperties {
    PropertyDescriptor* team;
    PropertyDescriptor* current;
    PropertyDescriptor* timeOnTeam;
};
struct TeamSearch {
    char unknown00[8];
    int team;
};

extern "C" {
extern TeamProperties properties;
extern const float zero, noTime;
const int& GetCurrentTeamInternal(const TeamView*);
void SetCurrentTeamInternal(TeamView*, const int&);
float JPSGeneralEntity_GetDeltaTime(JPSGeneralEntity*);
TeamView* NextTeam(TeamSearch*);
int GetCurrentTeam(EntityView*);
bool AreOpponents(int, int);
bool OpposesTeam(TeamView*, int);

#ifdef RANGE_TeamRelations
bool IsOpponent(EntityView* first, EntityView* second) {
    int a = GetCurrentTeam(first);
    int b = GetCurrentTeam(second);
    return AreOpponents(a, b);
}

bool AreOpponents(int a, int b) {
    if (a == 5 || b == 5) return true;
    if (a == 4 || b == 4) return false;
    if ((a == 2 && b != 2) || (a != 2 && b == 2)) return true;
    return false;
}

bool OpposesTeam(TeamView* self, int team) {
    return AreOpponents(self->CurrentTeam(), team);
}

int GetCurrentTeam(EntityView* entity) {
    int team = 0;
    TeamView* component = GetTeam(entity);
    if (component) team = component->CurrentTeam();
    return team;
}

int ReadTeam(const TeamView* self) {
    return GetCurrentTeamInternal(self);
}
#endif

inline int DefaultTeam(TeamView* self) {
    int result;
    self->Properties()->ReadInt(&properties.team->fields[0], &result, 0);
    return result;
}

#ifdef RANGE_TeamChange
void SetCurrentTeam(TeamView* self, int team, float duration) {
    if (!team) return;
    int initial;
    self->Properties()->ReadInt(&properties.team->fields[0], &initial, 0);
    if (duration > zero && team == initial) duration = zero;
    if (duration > zero) {
        self->Properties()->ReadFloat(&properties.timeOnTeam->fields[0], &self->timeLeft, 0);
        if (self->timeLeft > zero) self->temporary = true;
        else self->temporary = false;
    } else {
        self->temporary = false;
        self->timeLeft = zero;
    }
    if (!self->temporary && team != initial)
        self->Properties()->WriteInt(&properties.team->fields[0], team, 0);
    int current = self->CurrentTeam();
    if (current != team) {
        SetCurrentTeamInternal(self, team);
        ScriptEvent event;
        event.dispatch = eventTable;
        event.instigator = 0;
        event.activator = 0;
        event.type = 0x36;
        Handle owner = HandleFor(self->owner);
        event.instigator = owner.id;
        SendEvent(directory, &event, 0);
    }
}
#endif

#ifdef RANGE_TeamSearch
int GetDefaultTeam(TeamView* self) {
    return DefaultTeam(self);
}

TeamView* NextOpponent(TeamSearch* search) {
    TeamView* team;
    do {
        team = NextTeam(search);
    } while (team && !OpposesTeam(team, search->team));
    return team;
}

TeamView* NextFriendly(TeamSearch* search) {
    TeamView* team;
    do {
        team = NextTeam(search);
    } while (team && OpposesTeam(team, search->team));
    return team;
}
#endif

#ifdef RANGE_TeamRestore
void RestoreTeam(TeamView* self) {
    self->SetCurrentTeam(DefaultTeam(self), noTime);
}
#endif

#ifdef RANGE_TeamTimer
void UpdateTeam(TeamView* self) {
    if (self->temporary) {
        int current = self->CurrentTeam();
        int initial;
        self->Properties()->ReadInt(&properties.team->fields[0], &initial, 0);
        if (self->timeLeft > zero)
            self->timeLeft -= JPSGeneralEntity_GetDeltaTime(self->owner);
        if (current != initial && self->timeLeft <= zero)
            self->SetCurrentTeam(initial, noTime);
    }
}
#endif

#ifdef RANGE_Script_SetCurrentTeam
extern int expectedArgs;
int Script_SetCurrentTeam(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 2, "TeamComponent_SetCurrentTeam", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    Handle owner;
    int team = 0;
    float duration = noTime;
    int count = Count(&args);
    if (count > 2) {
        duration = noTime;
        PopFloat(&args, duration);
    }
    if (count > 1) {
        team = 0;
        PopInt(&args, team);
    }
    if (count > 0) PopHandle(&args, owner);
    EntityView* entity = ResolveEntity(owner);
    int requested = team;
    if (entity) {
        TeamView* component = GetTeam(entity);
        if (component) {
            if (duration > zero) component->SetCurrentTeam(requested, duration);
            else component->SetCurrentTeam(requested, noTime);
        }
    }
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
