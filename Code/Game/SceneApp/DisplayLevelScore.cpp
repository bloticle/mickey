#include "Scripting/ScriptArgs.h"

struct RawHandle {
    unsigned id;
};

struct ScoreEventBase {
    unsigned short type;
    unsigned instigator, activator;
    const void* dispatch;
};

struct LevelScoreEvent : ScoreEventBase {
    Name levelName;
};

extern "C" {
extern int expectedArgs;
extern const char scriptNames[];
extern void* eventManager;
extern const char levelScoreTable[];
RawHandle* InitScoreHandle(RawHandle*, unsigned);
void InitScoreEventBase(ScoreEventBase*, unsigned short, const RawHandle*, const RawHandle*);
void InitScoreName(Name*);
void AssignScoreName(Name*, const Name*);
void SendEvent(void*, ScoreEventBase*, int);
void DestroyName(Name*, int);
void DestroyScoreEvent(ScoreEventBase*, int);

#ifdef RANGE_Script_DisplayLevelScore
int Script_DisplayLevelScore(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, scriptNames + 0x1C10, expectedArgs, scriptNames + 0x1F9);
    Handle actor;
    Name levelName = {emptyName};
    PopName(&args, levelName);
    PopHandle(&args, actor);
    RawHandle first, second;
    RawHandle* pFirst = InitScoreHandle(&first, 0);
    RawHandle* pSecond = InitScoreHandle(&second, 0);
    LevelScoreEvent event;
    InitScoreEventBase(&event, 0xB1, pSecond, pFirst);
    event.dispatch = levelScoreTable;
    InitScoreName(&event.levelName);
    event.type = 0x800C;
    AssignScoreName(&event.levelName, &levelName);
    SendEvent(eventManager, &event, 0);
    LevelScoreEvent* cleanup = &event;
    DestroyName(&cleanup->levelName, -1);
    DestroyScoreEvent(cleanup, 0);
    ReleaseName(&levelName);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
