// Return a global pointer (SDA21 or HA/L).

extern "C" {
extern void* GlobalPtr;

void* GetGlobalPtr()
{
    return GlobalPtr;
}
}
