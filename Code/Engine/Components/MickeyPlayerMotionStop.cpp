struct Prefix { char unknown[8]; };
struct EntityView { char unknown; };
struct Owner : Prefix, EntityView {};
struct MotionView {
    char unknown00[0x1C];
    Owner* owner;
    char unknown20[0x410-0x20];
    bool doubleJump;
};
struct Event {
    unsigned short id;
    unsigned target, source;
    const void* dispatch;
};
extern "C" {
extern const char motionEventTable[];
extern void* eventManager;
extern unsigned entityHandleType;
void InitializeHandle(unsigned*, unsigned, EntityView*);
void SendEvent(void*, Event&, bool);
void OnDoubleJumpStop(MotionView* self) {
    self->doubleJump = false;
    Event event;
    event.dispatch = motionEventTable;
    event.target = 0;
    event.source = 0;
    event.id = 0x8025;
    EntityView* entity = self->owner;
    unsigned type = entityHandleType;
    unsigned handle;
    if (!entity)
        handle = 0;
    else
        InitializeHandle(&handle, type, entity);
    event.target = handle;
    SendEvent(eventManager, event, false);
}
}
