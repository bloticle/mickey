// Recovered stream lifetime callbacks. Names are provisional.
struct StreamName { const char* text; };
struct Handle { unsigned int value; };
struct StreamList { Handle* head; Handle* tail; };
struct StreamIterator { StreamList *list; Handle *current; };
struct StreamOwner {
    unsigned char unknown00[0xDC];
    StreamName names[2];
    unsigned char unknownE4[0x170 - 0xE4];
    StreamList streams[2];
};
struct HandleManager;
struct EntityBase { unsigned char unknown[8]; };
struct Component { unsigned int unknown; };
struct StreamEntity : EntityBase, Component {};

extern "C" {
extern HandleManager* streamHandleManager;
void RetainName(StreamName*);
void ReleaseName(StreamName*);
void SetupStreamList(StreamOwner*, StreamName*, StreamList*);
Component* ResolveStreamHandle(HandleManager*, Handle*);
void AdvanceStreamIterator(StreamIterator*);
void ReleaseStreamEntity(void*);
void Brush_ReleaseStreamList(StreamOwner*, StreamList*);

void Brush_SetupStreams(StreamOwner* owner) {
    RetainName(&owner->names[0]);
    StreamName first = owner->names[0];
    SetupStreamList(owner, &first, &owner->streams[0]);
    ReleaseName(&first);
    RetainName(&owner->names[1]);
    StreamName second = owner->names[1];
    SetupStreamList(owner, &second, &owner->streams[1]);
    ReleaseName(&second);
}

void Brush_ReleaseStreams(StreamOwner* owner) {
    Brush_ReleaseStreamList(owner, &owner->streams[0]);
    Brush_ReleaseStreamList(owner, &owner->streams[1]);
}

void Brush_ReleaseStreamList(StreamOwner*, StreamList* list) {
    StreamIterator it;
    it.list = list;
    it.current = 0;
    it.current = list->head;
    while (it.current) {
        Handle h = *it.current;
        HandleManager* manager = streamHandleManager;
        Component* component = !h.value ? 0 : ResolveStreamHandle(manager, &h);
        StreamEntity* entity = static_cast<StreamEntity*>(component);
        if (entity)
            ReleaseStreamEntity(entity);
        AdvanceStreamIterator(&it);
    }
}

void Brush_EmptyHook(StreamOwner*) {}
}
