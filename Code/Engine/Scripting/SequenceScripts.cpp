#include "Scripting/ScriptArgs.h"

extern "C" {
extern int expectedArgs;
struct SequenceManager;
extern SequenceManager* sequences;
void StartSequencesOnRole(SequenceManager*, const Handle&, const Name&);
void StartSequence(SequenceManager*, const Handle&, const Name&);
void ForceSequence(SequenceManager*, const Handle&, const Name&);

#ifdef RANGE_Script_FireSequencesOnRole
int Script_FireSequencesOnRole(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_StartSequencesOnRole", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    StartSequencesOnRole(sequences, owner, name);
    ReleaseName(&name);
    return 0;
}
#endif

#ifdef RANGE_Script_FireSequence
int Script_FireSequence(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_StartSequence", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    StartSequence(sequences, owner, name);
    ReleaseName(&name);
    return 0;
}
#endif

#ifdef RANGE_Script_ForceSequence
int Script_ForceSequence(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 2, "Script_ForceSequence", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Handle owner;
    Name name = {emptyName};
    PopName(&args, name);
    PopHandle(&args, owner);
    ForceSequence(sequences, owner, name);
    ReleaseName(&name);
    return 0;
}
#endif
}
