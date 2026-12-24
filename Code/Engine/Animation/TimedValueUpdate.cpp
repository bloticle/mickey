// Per-frame update of a controller driven by one interpolated float. Work is
// skipped when neither the time nor the scaled time changed and no refresh was
// requested. Flag names describe behaviour; class names are provisional.
class ValueSource {
public:
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual bool Evaluate(float time, void* target, float& value);
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual bool AlwaysUpdate();
};

class TimedController {
public:
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual float ComputeScaledTime(float time);
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7C();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8C();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9C();
    virtual void SlotA0();
    virtual void SlotA4();
    virtual void SlotA8();
    virtual void SlotAC();
    virtual void SlotB0();
    virtual void SlotB4();
    virtual void SlotB8();
    virtual void SlotBC();
    virtual void SlotC0();
    virtual void Apply(float value);

    enum {
        kActive = 0x08,
        kDisabled = 0x20,
        kScaleTime = 0x40,
        kForceUpdate = 0x80
    };

    int reference;
    unsigned short flags;
    char unknown0C[0x14];
    float lastTime;
    float unknown24;
    float scaledTime;
    void* target;
    int unknown30;
    ValueSource* source;

    bool TimeUnchanged(float time)
    {
        if (!(flags & kActive) || (lastTime == time && !(flags & kForceUpdate)))
            return true;
        if (flags & kScaleTime) {
            float scaled = ComputeScaledTime(time);
            if (scaledTime == scaled && !(flags & kForceUpdate))
                return true;
            scaledTime = scaled;
        }
        flags &= ~kForceUpdate;
        return false;
    }
};

extern "C" void Update(TimedController* self, float time)
{
    if (self->flags & TimedController::kDisabled)
        return;
    if (self->TimeUnchanged(time)) {
        if (!self->source || !self->source->AlwaysUpdate())
            return;
    }
    float value;
    if (self->source && self->source->Evaluate(self->scaledTime, self->target, value))
        self->Apply(value);
}
