#include "Scripting/ScriptArgs.h"

struct Collection;
struct Extras;

extern "C" {
extern int expectedArgs;
extern Collection* collection;
extern Extras* extras;
void GiveCollectible(Collection*, const Name&, int, int, int);
bool HasCollectible(Collection*, const Name&);
void IncrementCollectible(Collection*, const Name&);
void GiveAll(Collection*);
bool HasExtra(Extras*, const Name&);
void UnlockAll(Extras*);

// Script entry points

#ifdef RANGE_Script_GiveCollectible
int Script_GiveCollectible(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "GiveCollectible", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    GiveCollectible(collection, name, 1, 1, 0);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_HasCollectible
int Script_HasCollectible(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "PlayerHasCollectible", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    PushBool(&args, HasCollectible(collection, name));
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_IncrementCollectibleCount
int Script_IncrementCollectibleCount(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "IncrementCollectible", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    IncrementCollectible(collection, name);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_GivePlayerAllCollectibles
int Script_GivePlayerAllCollectibles(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "GivePlayerAllCollectibles", expectedArgs);
    Handle target;
    PopHandle(&args, target);
    GiveAll(collection);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif

#ifdef RANGE_Script_PlayerHasUnlockedExtra
int Script_PlayerHasUnlockedExtra(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "PlayerHasUnlockedExtra", expectedArgs);
    Name name = {emptyName};
    PopName(&args, name);
    PushBool(&args, HasExtra(extras, name));
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}
#endif

#ifdef RANGE_Script_Script_UnlockAllExtras
int Script_Script_UnlockAllExtras(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "Script_UnlockAllExtras", expectedArgs);
    Handle target;
    PopHandle(&args, target);
    UnlockAll(extras);
    ReleaseArgs(&args, -1);
    return 0;
}
#endif
}
