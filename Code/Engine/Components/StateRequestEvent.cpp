// Forward an event to the base handler, then switch the owner to state 3 when the
// event is of kind 9 and carries command 0x1C8. The command's name is unknown.
struct EventData {
    unsigned short kind;
    char unknown02[14];
    int command;
};
struct Event {
    void* sender;
    EventData* data;
};
struct Handler {
    char unknown00[20];
    int state;
};

extern "C" {
void HandleBaseEvent(Handler* self, Event* event);

int HandleStateRequest(Handler* self, Event* event)
{
    int handled = 0;
    HandleBaseEvent(self, event);
    EventData* data = event->data;
    if (data->kind == 9 && data->command == 0x1C8) {
        self->state = 3;
        handled = 1;
    }
    return handled;
}
}
