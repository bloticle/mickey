// Tiny wrappers: constructors that only run their base constructor, and calls made in pairs.
extern "C" {
#ifdef RETURN_SELF
void Initialize(void* self);

void* ConstructFromBase(void* self)
{
    Initialize(self);
    return self;
}
#endif

#ifdef CALL_BOTH
void First(void* self);
void Second(void* self);

void CallBoth(void* self)
{
    First(self);
    Second(self);
}
#endif
}
