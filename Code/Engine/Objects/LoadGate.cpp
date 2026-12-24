// Start a stream operation if the stream is open and in a usable state. The lock
// is entered first; the nested-entry hooks run only at the outermost level.
struct Lock {
    char unknown00[12];
    unsigned depth;
};
#define SLOTS10(n) virtual void Slot##n##0(); virtual void Slot##n##1(); virtual void Slot##n##2(); \
    virtual void Slot##n##3(); virtual void Slot##n##4(); virtual void Slot##n##5(); virtual void Slot##n##6(); \
    virtual void Slot##n##7(); virtual void Slot##n##8(); virtual void Slot##n##9();
struct Stream {
    SLOTS10(0) SLOTS10(1) SLOTS10(2) SLOTS10(3) SLOTS10(4) SLOTS10(5) SLOTS10(6)
    virtual void Slot70(); virtual void Slot71(); virtual void Slot72(); virtual void Slot73();
    virtual void Slot74(); virtual void Slot75(); virtual void Slot76(); virtual void Slot77();
    virtual void OnEnter();
    virtual void OnLeave();
    virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83();
    virtual void Slot84(); virtual void Slot85(); virtual void Slot86();
    virtual int Start(void* target, void* options);

    char unknown04[16];
    void* target;
    char unknown18[28];
    Lock lock;
    char unknown44[56];
    unsigned char busy;
    int state;

    static int IsUsable(int state) {
        unsigned index;
        int ready = 0;
        index = state - 1;
        if (index <= 3 && (1 << index & 0xB)) // states 1, 2 and 4
            ready = 1;
        return ready;
    }
    int CanStart() const {
        int current = state;
        if (!IsUsable(current))
            return 0;
        if (!busy || current == 4)
            return 1;
        return 0;
    }
};

extern "C" {
extern const char missingTargetMessage[];
void ReportError(const char* format, ...);
void EnterLock(Lock* lock);
void LeaveLock(Lock* lock);

int StartStream(Stream* stream, void* target, void* options)
{
    if (!stream->CanStart())
        return 0;
    if (!target) {
        ReportError(missingTargetMessage);
        return 0;
    }
    EnterLock(&stream->lock);
    if (stream->lock.depth == 1)
        stream->OnEnter();
    stream->target = target;
    int result = stream->Start(target, options);
    if (result) {
        stream->busy = 1;
    } else {
        if (stream->lock.depth == 1)
            stream->OnLeave();
        LeaveLock(&stream->lock);
    }
    return result;
}
}
