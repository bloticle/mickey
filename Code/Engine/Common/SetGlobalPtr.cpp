// Store a pointer argument into a global variable (HA/L or SDA21).

extern "C" {
extern void* GlobalPtr;

void SetGlobalPtr(void* val)
{
    GlobalPtr = val;
}
}
