// Stream methods of engine classes: run the base method, then pass each member to its helper.
// Load and save use the same shape. Offsets come from the code; the classes and the
// meaning of the members are unknown.
struct Stream;

extern "C" {
void ProcessBase(void* self, Stream* stream);
void ProcessValue(Stream* stream, void* value);
void ProcessSecondValue(Stream* stream, void* value);
void ProcessItems(Stream* stream, void* items, unsigned count);
void ProcessMember(void* member, Stream* stream);
void ProcessDerived(void* self, Stream* stream);

#ifdef ProcessOneValue
void ProcessOneValue(char* self, Stream* stream)
{
    ProcessBase(self, stream);
    ProcessValue(stream, self + VALUE_OFFSET);
}
#endif

#ifdef ProcessTwoValues
void ProcessTwoValues(char* self, Stream* stream)
{
    ProcessBase(self, stream);
    ProcessValue(stream, self + VALUE_OFFSET);
    ProcessValue(stream, self + VALUE_OFFSET + 4);
}
#endif

#ifdef ProcessMixedValues
void ProcessMixedValues(char* self, Stream* stream)
{
    ProcessBase(self, stream);
    ProcessValue(stream, self + VALUE_OFFSET);
    ProcessSecondValue(stream, self + VALUE_OFFSET + 4);
}
#endif

#ifdef ProcessItemPair
void ProcessItemPair(char* self, Stream* stream)
{
    ProcessBase(self, stream);
    ProcessItems(stream, self + 0x2c, 2);
}
#endif

#ifdef ProcessFourMembers
void ProcessFourMembers(char* self, Stream* stream)
{
    ProcessBase(self, stream);
    ProcessMember(self + 0x1c, stream);
    ProcessMember(self + 0x28, stream);
    ProcessMember(self + 0x34, stream);
    ProcessMember(self + 0x40, stream);
    ProcessValue(stream, self + 0x4c);
    ProcessValue(stream, self + 0x50);
}
#endif

#ifdef ProcessThreeMembers
void ProcessThreeMembers(char* self, Stream* stream)
{
    ProcessBase(self, stream);
    ProcessValue(stream, self + 0xe0);
    ProcessMember(self + 0xe4, stream);
    ProcessMember(self + 0xf0, stream);
    ProcessMember(self + 0xfc, stream);
}
#endif

#ifdef ProcessTwice
void ProcessTwice(void* self, Stream* stream)
{
    ProcessBase(self, stream);
    ProcessDerived(self, stream);
}
#endif

#ifdef RegisterObjects
struct ObjectArray {
    char unknown00[0x38];
    struct Registered** items;
    char unknown3C[4];
    unsigned count;
};
struct Registered {
#define UNKNOWN_METHOD(n) virtual void Unknown##n();
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1) UNKNOWN_METHOD(2) UNKNOWN_METHOD(3) UNKNOWN_METHOD(4) UNKNOWN_METHOD(5)
    virtual bool Register(Stream* stream);
};
bool RegisterBase(ObjectArray* self, Stream* stream);

bool RegisterObjects(ObjectArray* self, Stream* stream)
{
    if (!RegisterBase(self, stream))
        return false;
    unsigned count = self->count;
    for (unsigned i = 0; i < count; ++i)
        self->items[i]->Register(stream);
    return true;
}
#endif

#ifdef SaveObjects
struct ObjectArray {
    char unknown00[0x38];
    void** items;
    char unknown3C[4];
    unsigned count;
};
struct ObjectStream {
#define UNKNOWN_METHOD(n) virtual void Unknown##n();
    UNKNOWN_METHOD(0) UNKNOWN_METHOD(1) UNKNOWN_METHOD(2) UNKNOWN_METHOD(3) UNKNOWN_METHOD(4)
    UNKNOWN_METHOD(5) UNKNOWN_METHOD(6) UNKNOWN_METHOD(7) UNKNOWN_METHOD(8) UNKNOWN_METHOD(9)
    UNKNOWN_METHOD(10) UNKNOWN_METHOD(11) UNKNOWN_METHOD(12)
    virtual void SaveLink(void* object);
};
void SaveBase(ObjectArray* self, ObjectStream* stream);
void SaveCount(ObjectStream* stream, const unsigned& count);

void SaveObjects(ObjectArray* self, ObjectStream* stream)
{
    SaveBase(self, stream);
    unsigned count = self->count;
    SaveCount(stream, count);
    unsigned total = count;
    for (unsigned i = 0; i < total; ++i)
        stream->SaveLink(self->items[i]);
}
#endif
}
