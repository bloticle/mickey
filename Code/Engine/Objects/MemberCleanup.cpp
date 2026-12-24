// Cleanup and reference helpers of single members and globals: release the target, then clear the slot.
// One body per shape and one unit per class. The classes are unknown, so names describe behaviour only.
extern "C" {
void CleanupBase(void* object);
void CleanupMember(void* member);
void ReleaseItem(void* item);
void RetainItem(void* item);

#ifdef CLEANUP_LIST_OWNER
struct ItemList {
    void** items;
    unsigned count;
};
struct ListOwner {
    char base[0x48];
    char first[0xc];
    char second[0xc];
    ItemList* list;
};

void Cleanup(ListOwner* owner)
{
    CleanupBase(owner);
    CleanupMember(owner->first);
    CleanupMember(owner->second);
    if (owner->list != 0) {
        unsigned count = owner->list->count;
        for (unsigned i = 0; i < count; ++i) {
            void* item = owner->list->items[i];
            if (item != 0)
                ReleaseItem(item);
        }
    }
}
#endif

#ifdef CLEANUP_TWO_OWNED
struct Owner {
    char base[0x30];
    void* first;
    void* second;
    int field38;
    char member[4];
};

void Cleanup(Owner* owner)
{
    CleanupBase(owner);
    if (owner->first != 0)
        ReleaseItem(owner->first);
    if (owner->second != 0)
        ReleaseItem(owner->second);
    CleanupMember(owner->member);
}
#endif

#ifdef CLEANUP_THREE_BUFFERS
struct BufferOwner {
    char base[0x2c];
    char first[0x10];
    bool ready;
    char unknown3D[3];
    char second[0x10];
    char third[0x10];
};
void CleanupBuffer(void* buffer);

void Cleanup(BufferOwner* owner)
{
    CleanupBuffer(owner->first);
    owner->ready = false;
    CleanupBuffer(owner->second);
    CleanupBuffer(owner->third);
}
#endif

#ifdef DESTROY_GLOBAL
extern void* instance;
void Destroy(void* object, int release);

void DestroyInstance()
{
    Destroy(instance, 1);
    instance = 0;
}
#endif

#ifdef DELETE_GLOBAL
struct Object {
    virtual void Destroy(int release);
};
extern Object* instance;

void DeleteInstance()
{
    if (instance != 0)
        instance->Destroy(1);
    instance = 0;
}
#endif

#ifdef CLEAR_POINTER
void ClearPointer(void** slot)
{
    if (*slot != 0)
        ReleaseItem(*slot);
    *slot = 0;
}
#endif

#ifdef CLEAR_MEMBER
struct Owner {
    char base[0x1c];
    void* member;
};

void ClearMember(Owner* owner)
{
    if (owner->member != 0) {
        ReleaseItem(owner->member);
        owner->member = 0;
    }
}
#endif

#ifdef CLEAR_TABLE_ENTRY
// Table entries mark a free slot with the link value -2.
struct Entry {
    int next;
    int hash;
    char value[4];
};
void DestroyValue(void* value, int release);

void ClearEntry(Entry* entry)
{
    DestroyValue(entry->value, -1);
    entry->next = -2;
}
#endif

#ifdef COPY_RETAINED
void** CopyReference(void** target, void* const* source)
{
    if (*source != 0)
        RetainItem(*source);
    *target = *source;
    return target;
}
#endif

#ifdef ASSIGN_RETAINED
void** AssignReference(void** target, void* const* source)
{
    if (*source != 0)
        RetainItem(*source);
    if (*target != 0)
        ReleaseItem(*target);
    *target = *source;
    return target;
}
#endif

#ifdef STOP_AND_RELEASE
struct Player {
    char base[0x190];
    char member[0x60];
    void* item;
};
void StopMember(void* member);

void Stop(Player* player)
{
    StopMember(player->member);
    if (player->item != 0)
        ReleaseItem(player->item);
}
#endif

#ifdef RESET_FLAGGED
struct Target {
    char base[0xaf0];
    unsigned flags;
};
struct Owner {
    char base[0xa0];
    Target* target;
    int fieldA4;
    char member[4];
};
void ResetMember(void* member);

void Reset(Owner* owner)
{
    ResetMember(owner->member);
    owner->target->flags |= 0x400;
}
#endif

#ifdef SET_PROPERTY
struct Object {
    char base[0x30];
    char member[4];
};
void SetBase(Object* object, const void* value);
void SetMember(void* member, const void* value);

void SetProperty(Object* object, const void* value)
{
    SetBase(object, value);
    SetMember(object->member, value);
}
#endif
}
