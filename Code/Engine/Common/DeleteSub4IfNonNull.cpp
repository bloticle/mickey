// Null-checked deleting destructor forwarding to (obj + 4, -1).

extern "C" {
void DtorTarget(void* ptr, int flags);

void DeleteSub4IfNonNull(char* obj)
{
    if (obj != 0) {
        DtorTarget(obj + 4, -1);
    }
}
}
