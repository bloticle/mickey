// Return the value of a global float variable.
// Matches retail 12-byte functions emitting `lis r3, sym@ha; lfs f1, sym@l(r3); blr`.

extern "C" {
extern float globalFloat;

float GetGlobalFloat()
{
    return globalFloat;
}
}
