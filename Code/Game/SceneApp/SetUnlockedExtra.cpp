#include "Scripting/ScriptArgs.h"

struct StrBuf {
    char pad[0x4];
};

extern "C" {
extern int expectedArgs;
extern void* unlockMgr;
extern const char pool[];
void PopBoolAlt(ScriptArgs*, bool&);
void PopString(ScriptArgs*, StrBuf&);
void InitStrBuf(StrBuf*, int);
void TrimLeft(StrBuf*, int);
void TrimRight(StrBuf*, int);
const char* GetStr(StrBuf*);
Name MakeName(const char*);
void SetUnlockedExtraInternal(void*, const Name*, int, bool);
void ReleaseName(Name*);
void DestroyStr(StrBuf*, int);

#ifdef RANGE_Script_SetUnlockedExtra
int Script_SetUnlockedExtra(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 1, pool + 0xE794, expectedArgs, pool + 0x2AF5);
    StrBuf extra;
    InitStrBuf(&extra, 0x64);
    bool unlocked = true;
    int count = Count(&args);
    if (count > 1) {
        unlocked = true;
        PopBoolAlt(&args, unlocked);
    }
    if (count > 0) {
        PopString(&args, extra);
    }
    TrimLeft(&extra, 0x20);
    TrimRight(&extra, 0x20);
    Name key = MakeName(GetStr(&extra));
    SetUnlockedExtraInternal(unlockMgr, &key, 1, unlocked);
    ReleaseName(&key);
    DestroyStr(&extra, -1);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
