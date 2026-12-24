// Overrides that call the base version first and then handle the members the derived class adds.
// One body per shape and one unit per class. The classes and slot names are not identified yet.
extern "C" {
void ForwardMember(void* member, void* argument);
void StreamMember(void* stream, void* member);

#ifdef FORWARD_STREAM_MEMBER
void ForwardBase(char* object, void* stream);

void Forward(char* object, void* stream)
{
    ForwardBase(object, stream);
    StreamMember(stream, object + MEMBER_OFFSET);
}
#endif

#ifdef FORWARD_SIZED_MEMBER
void ForwardBase(char* object, void* stream);
void StreamWords(void* stream, void* member, int count);

void Forward(char* object, void* stream)
{
    ForwardBase(object, stream);
    StreamWords(stream, object + MEMBER_OFFSET, 2);
}
#endif

#ifdef FORWARD_FOUR_MEMBERS
struct Record {
    char base[0x1c];
    char nested[0x20];
    int values[3];
};
void ForwardBase(Record* record, void* stream);

void Forward(Record* record, void* stream)
{
    ForwardBase(record, stream);
    ForwardMember(record->nested, stream);
    StreamMember(stream, &record->values[0]);
    StreamMember(stream, &record->values[1]);
    StreamMember(stream, &record->values[2]);
}
#endif

#ifdef FORWARD_THREE_MEMBERS
struct Record {
    char base[0x10c];
    int values[3];
};
void ForwardBase(Record* record, void* stream);

void Forward(Record* record, void* stream)
{
    ForwardBase(record, stream);
    StreamMember(stream, &record->values[0]);
    StreamMember(stream, &record->values[1]);
    StreamMember(stream, &record->values[2]);
}
#endif

#ifdef FORWARD_TWO_MEMBERS
struct Record {
    char base[0xc];
    char nested[0x10];
    int value;
};
void ForwardBase(Record* record, void* stream);

void Forward(Record* record, void* stream)
{
    ForwardBase(record, stream);
    ForwardMember(record->nested, stream);
    StreamMember(stream, &record->value);
}
#endif

#ifdef FORWARD_MEMBER_AND_TARGET
struct Stream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void SaveLink(void* target);
};
struct Record {
    char base[0xc];
    char nested[0x10];
    void* target;
};
void ForwardBase(Record* record, Stream* stream);

void Forward(Record* record, Stream* stream)
{
    ForwardBase(record, stream);
    ForwardMember(record->nested, stream);
    stream->SaveLink(record->target);
}
#endif

#ifdef COPY_HALFWORD
struct Record {
    char base[0x38];
    unsigned short value;
};
void CopyBase(const Record* source, Record* target);

void CopyMembers(const Record* source, Record* target)
{
    CopyBase(source, target);
    target->value = source->value;
}
#endif

#ifdef COPY_TWO_FLOATS
struct Pair {
    float first;
    float second;

    Pair& operator=(const Pair& other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }
};
struct Record {
    char base[0x98];
    Pair value;
};
void CopyBase(const Record* source, Record* target);

void CopyMembers(const Record* source, Record* target)
{
    CopyBase(source, target);
    target->value = source->value;
}
#endif

#ifdef FORWARD_OPTIONAL_TARGET
struct Target {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Register(void* stream);
};
struct Record {
    char base[0x1c];
    Target* target;
};
int ForwardBase(Record* record, void* stream);

int Forward(Record* record, void* stream)
{
    if (!ForwardBase(record, stream))
        return 0;
    if (record->target != 0)
        record->target->Register(stream);
    return 1;
}
#endif

#ifdef REGISTER_MEMBER
struct Stream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void RegisterMember(void* member);
};
int ForwardBase(char* object, Stream* stream);

bool Forward(char* object, Stream* stream)
{
    if (!ForwardBase(object, stream))
        return false;
    stream->RegisterMember(object + MEMBER_OFFSET);
    return true;
}
#endif

#ifdef ADVANCE_STATE
struct Record {
    char base[0x14];
    int state;
    int unknown18[2];
    char nested[4];
};
void ForwardBase(Record* record, void* argument);

bool Forward(Record* record, void* argument)
{
    ForwardBase(record, argument);
    if (record->state == 1)
        record->state = 2;
    ForwardMember(record->nested, argument);
    return true;
}
#endif

#ifdef READ_SUMMARY
struct Source {
    char unknown0[0x384];
    int value;
};
struct Record {
    char unknown0[0x10];
    long long total;
    char unknown18[0x70];
    Source* source;
    int count;
    char unknown90[8];
    unsigned unused : 13;
    unsigned enabled : 1;
    unsigned remaining : 18;
};
struct Summary {
    int value;
    int count;
    long long total;
    bool enabled;
};

void ReadSummary(const Record* record, Summary* summary)
{
    summary->value = record->source->value;
    summary->count = record->count;
    summary->total = record->total;
    summary->enabled = record->enabled;
}
#endif

#ifdef BASE_THEN_VIRTUAL
struct Object {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Refresh();
};
void ForwardBase(Object* object);

void Forward(Object* object)
{
    ForwardBase(object);
    object->Refresh();
}
#endif

#ifdef FORWARD_TO_ITEMS
struct Item {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Process(void* argument);
};
struct Owner {
    char base[0x38];
    Item** items;
    unsigned capacity;
    unsigned count;
};
void ForwardBase(Owner* owner, void* argument);

void Forward(Owner* owner, void* argument)
{
    ForwardBase(owner, argument);
    unsigned count = owner->count;
    for (unsigned i = 0; i < count; ++i)
        owner->items[i]->Process(argument);
}
#endif

#ifdef SUM_OVER_ITEMS
struct Owner {
    char base[0xf4];
    void** items;
    unsigned capacity;
    unsigned count;
};
int MeasureItem(void* item, void* argument);

int SumItems(Owner* owner, void* argument)
{
    int total = 0;
    for (unsigned i = 0; i < owner->count; ++i)
        total += MeasureItem(owner->items[i], argument);
    return total;
}
#endif

}
