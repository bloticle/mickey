// Per-class registry: every live instance sits on an intrusive ring, and a
// shared cursor is moved on when the object it points at leaves the ring.
// The owning classes are still unidentified.
struct RegisteredObject {
    const void* dispatch;
    RegisteredObject* next;
    RegisteredObject* previous;
};

extern "C" {
extern RegisteredObject registryHead;
extern RegisteredObject* registryCursor;
extern int registryCount;
extern const char objectTable[];
void Unregister(RegisteredObject* self);
void SetRegistered(RegisteredObject* self, int registered);
void FreeMemory(void*);

#if defined(REGISTER)
void Register(RegisteredObject* self)
{
    if (self->next)
        return;
    RegisteredObject* second = registryHead.next;
    registryHead.next = self;
    self->previous = &registryHead;
    self->next = second;
    second->previous = self;
    ++registryCount;
}
#elif defined(UNREGISTER)
void Unregister(RegisteredObject* self)
{
    if (!self->next)
        return;
    self->previous->next = self->next;
    self->next->previous = self->previous;
    --registryCount;
    if (registryCursor == self)
        registryCursor = registryCursor->next;
    self->next = 0;
}
#elif defined(CONSTRUCT)
RegisteredObject* Construct(RegisteredObject* self)
{
    self->dispatch = objectTable;
    SetRegistered(self, 0);
    return self;
}
#else
RegisteredObject* Destroy(RegisteredObject* self, short deleting)
{
    if (self) {
        self->dispatch = objectTable;
        Unregister(self);
        if (deleting > 0)
            FreeMemory(self);
    }
    return self;
}
#endif
}
