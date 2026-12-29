// Dual event/listener registration pair (REL, 88 B).
struct ListenerRef {
    void* target;
};

extern "C" {
void RegisterEvent(void* self, void* target, int eventId, int flag);

void Entry(void* self, ListenerRef* ref) {
    RegisterEvent(self, ref->target, EVENT1, FLAG1);
    RegisterEvent(self, ref->target, EVENT2, FLAG2);
}
}
