// Release a cached global name at shutdown and leave the empty name in its place.
extern "C" {
struct Name {
    const char* text;
};
extern const char* cachedName;
const char* InternName(const char* text);
void ReleaseName(Name* name);

void ResetCachedName()
{
    if (cachedName) {
        Name old;
        old.text = cachedName;
        cachedName = InternName(0);
        ReleaseName(&old);
    }
}
}
