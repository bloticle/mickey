// Havok hkRefPtr locked assignment pattern.
extern "C" {
int GetLockMode();
void LockAll();
void UnlockAll();
void AddReference(void*);
void RemoveReference(void*);

void Entry(char* self, void* value) {
    if (GetLockMode() == 2) {
        LockAll();
    }
    if (value) {
        AddReference(value);
    }
    void* old = *reinterpret_cast<void**>(self + FIELD_OFF);
    if (old) {
        RemoveReference(old);
    }
    if (GetLockMode() == 2) {
        UnlockAll();
    }
    *reinterpret_cast<void**>(self + FIELD_OFF) = value;
}
}
