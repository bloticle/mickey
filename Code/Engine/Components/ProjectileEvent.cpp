// Provisional projectile event notification and optional owner action.
struct Actor { char reserved[0x1c]; char* owner; char padding[0x78]; int state; };
struct Event { unsigned short type; unsigned short padding; unsigned owner; unsigned target; void* descriptor; };
extern "C" {
extern char eventDescriptor[];
extern void* registryHandle;
extern void* eventManager;
void MakeHandle(unsigned*, void*, void*);
void* ResolveTarget(void*);
void Dispatch(void*, Event*, int);
void* GetOwnerAction(void*);
void TriggerAction(void*);
void NotifyProjectileTarget(Actor* self, void* target) {
    Event event;
    event.descriptor = eventDescriptor;
    event.owner = 0;
    event.target = 0;
    event.type = 0x38;
    char* owner = self->owner;
    if (owner) owner += 8;
    unsigned ownerHandle;
    void* registry = registryHandle;
    if (!owner) ownerHandle = 0;
    else MakeHandle(&ownerHandle, registry, owner);
    event.owner = ownerHandle;
    void* resolved = ResolveTarget(target);
    unsigned targetHandle;
    registry = registryHandle;
    if (!resolved) targetHandle = 0;
    else MakeHandle(&targetHandle, registry, resolved);
    event.target = targetHandle;
    Dispatch(eventManager, &event, 0);
    if (self->state != 8 && self->state != 10) {
        char* actionOwner = self->owner;
        if (actionOwner) actionOwner += 8;
        void* action = GetOwnerAction(actionOwner);
        if (action) TriggerAction(action);
    }
}
}
