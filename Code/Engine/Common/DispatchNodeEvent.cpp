// Dispatch a typed event payload with a resolved entity handle.

extern "C" {
extern void* EventTag;
extern void* HandleManager;
extern void* EventDispatcher;

void PreNotify(void* self);
void MakeHandle(unsigned int* outHandle, void* manager, void* target);
void SendEvent(void* dispatcher, const void* event, void* payload);

struct EventMsg {
    unsigned short kind;
    unsigned short pad02;
    unsigned int handle;
    unsigned int extra;
    void* tag;
};

struct Base08 {
    unsigned char pad[8];
};

struct OwnerBase {
    unsigned char pad[4];
};

struct Owner : Base08, OwnerBase {
};

struct NodeBase2C {
    unsigned char pad[0x2C];
};

struct NodePayload {
    unsigned char pad[4];
};

struct Node : NodeBase2C, NodePayload {
    // owner sits at offset 0x1C inside NodeBase2C
};

void DispatchNodeEvent(Node* self)
{
    PreNotify(self);

    EventMsg msg;
    msg.tag = &EventTag;
    msg.handle = 0;
    msg.extra = 0;
    msg.kind = 0xF;

    Owner* owner = *reinterpret_cast<Owner**>(reinterpret_cast<char*>(self) + 0x1C);
    OwnerBase* target = static_cast<OwnerBase*>(owner);
    unsigned int handle;
    void* mgr = HandleManager;
    if (target == 0) {
        handle = 0;
    } else {
        MakeHandle(&handle, mgr, target);
    }
    msg.handle = handle;

    NodePayload* payload = static_cast<NodePayload*>(self);
    SendEvent(EventDispatcher, &msg, payload);
}
}
