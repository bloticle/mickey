// Store a global float value into an object's float field.
// Matches retail 16-byte functions emitting `lis r4, s@ha; lfs f0, s@l(r4); stfs f0, OFF(r3); blr`.

extern "C" {
extern float globalFloat;

void SetFieldGlobalFloat(char* object)
{
    *reinterpret_cast<float*>(object + FIELD_OFFSET) = globalFloat;
}
}
