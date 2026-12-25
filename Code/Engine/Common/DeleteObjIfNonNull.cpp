// Null-checked deleting destructor forwarding to (obj, -1).

extern "C" {
void DtorTarget(void* ptr, int flags);

void DeleteObjIfNonNull(void* obj)
{
    if (obj != 0) {
        DtorTarget(obj, -1);
    }
}
}
