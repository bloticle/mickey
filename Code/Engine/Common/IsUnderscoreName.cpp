// Return 1 if GetName(arg) is non-null and starts with '_', otherwise 0.

extern "C" {
const char* GetName(void* arg);

int IsUnderscoreName(void* unused, void* arg)
{
    (void)unused;
    int result = 0;
    if (GetName(arg) != 0 && GetName(arg)[0] == '_')
        result = 1;
    return result;
}
}
