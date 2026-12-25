struct ScoreName {
    const char* text;
};

struct ScoreHandle {
    unsigned id;
};

struct ScoreEventBase {
    unsigned short type;
    unsigned instigator;
    unsigned activator;
    const void* dispatch;
};

struct EventManagerBase {
    virtual void Pad00() = 0; // +0x08
    virtual void Pad04() = 0; // +0x0C
    virtual void Cleanup() = 0; // +0x10
};

extern "C" {
extern const char* emptyName;
extern const char eventBaseTable[];
extern const char eventManagerVtbl[];
void FreeMemory(void*);

#ifdef RANGE_InitScoreName
void InitScoreName(ScoreName* name) {
    name->text = emptyName;
}
#endif

#ifdef RANGE_InitScoreEventBase
void InitScoreEventBase(ScoreEventBase* event, unsigned short type,
                        const ScoreHandle* first, const ScoreHandle* second) {
    event->dispatch = eventBaseTable;
    event->type = type;
    event->instigator = first->id;
    event->activator = second->id;
}
#endif

#ifdef RANGE_EventManager_Dtor
EventManagerBase* EventManager_Dtor(EventManagerBase* self, int freeFlag) {
    if (self) {
        *(const void**)self = eventManagerVtbl;
        self->Cleanup();
        if (freeFlag > 0) {
            FreeMemory(self);
        }
    }
    return self;
}
#endif
}
