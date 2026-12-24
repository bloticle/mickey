// Small functions that prepare arguments and forward to one or two helpers, or answer a
// simple question about an object. Owners are not identified.
#include "Objects/UnknownSlots.h"

extern "C" {
#ifdef REPORT_NOTHING
void ReportNothing(const char*, ...) {}
#endif

#ifdef TWO_CALLS
void FirstCall(void* object, void* first, void* second);
void SecondCall(void* object, void* first, void* second);

void TwoCalls(void* object, void* first, void* second)
{
    FirstCall(object, first, second);
    SecondCall(object, first, second);
}
#endif

#ifdef ADD_PAIR
void* AddItem(void* parent, void* key, const char* text, void* value);
extern const char FirstText[], SecondText[];

void* AddPair(void* parent, void* value, void* key)
{
    void* item = AddItem(parent, key, FirstText, 0);
    AddItem(item, 0, SecondText, value);
    return item;
}
#endif

#ifdef FORWARD_TO_FOUND
void* Find(void* source);
void* Forward(void* found, void* first, void* second);

void* ForwardToFound(void* source, void* first, void* second)
{
    void* found = Find(source);
    if (found)
        return Forward(found, first, second);
    return 0;
}
#endif

#ifdef APPLY_CURRENT
void* GetCurrent(void* object, int* index, float* weight);
void Apply(void* object, void* current, int index, float weight);

void ApplyCurrent(void* object)
{
    int index;
    float weight;
    void* current = GetCurrent(object, &index, &weight);
    if (current)
        Apply(object, current, index, weight);
}
#endif

#ifdef ACTIVATE_SELECTED
struct Selected {
    char unknown0[0x1B4];
    void* target;
};
Selected* GetSelected();
void Activate(Selected* selected, int active);
void* GetValue(void* target);
void SetValue(void* object, void* value);

void ActivateSelected(void* object)
{
    Selected* selected = GetSelected();
    if (selected) {
        Activate(selected, 1);
        void* value = GetValue(selected->target);
        if (value)
            SetValue(object, value);
    }
}
#endif

#ifdef READ_COLOR
struct Entry {
    int unknown0[2];
    unsigned char type;
    unsigned char flags;
};
struct Result {
    unsigned char type;
    unsigned char flags;
};
Entry* FindEntry(void* table, void* key);
void CopyType(Result* result, const unsigned char* type);

int ReadColor(void* table, void* key, Result* result)
{
    Entry* entry = FindEntry(table, key);
    if (entry) {
        if (result) {
            CopyType(result, &entry->type);
            result->flags = entry->flags;
        }
        return 1;
    }
    return 0;
}
#endif

#ifdef FIND_BY_TEXT_KEY
void RetainText(void* text);
int FindEntry(void* table, void* const& text, void* result);

int FindByTextKey(void* table, void* text, void* result)
{
    void* key = text;
    RetainText(text);
    return FindEntry(table, key, result);
}
#endif

#ifdef IS_IDLE
struct Object : UnknownSlots<34> {
    virtual int IsBusy();
};

int IsIdle(Object* object, int mode)
{
    if (mode == 0)
        return object->IsBusy() == 0;
    return 0;
}
#endif

#ifdef QUERY_FLAG
struct Context {
    int unknown0[9];
    char* world;
};
struct FirstHundredSlots : SlotsAfter<50, FirstFiftySlots> {
};
struct Object : SlotsAfter<55, FirstHundredSlots> {
    virtual void Query(void* world, bool* result, int);
};
extern Context GlobalContext;

bool QueryFlag(Object* object)
{
    bool result = false;
    object->Query(GlobalContext.world + 4, &result, 0);
    return result;
}
#endif

#ifdef SEND_TEXT_EVENT
struct Name {
    const char* text;
};
struct Owner {
    char unknown0[0x4F0];
    char target[1];
};
extern const char Strings[];
extern Owner* CurrentOwner;
const char* InternText(const char* text);
void SendEvent(void* target, const Name* name);
void ReleaseName(Name* name);

void SendTextEvent()
{
    Name name;
    name.text = InternText(Strings + 0x4E39);
    SendEvent(CurrentOwner->target, &name);
    ReleaseName(&name);
}
#endif

#ifdef ADVANCE_SEED
struct Object {
    int unknown0[2];
    int argument;
    int seed;
    int limit;
};
void Generate(int count, int limit, int* seed, int* argument);

void AdvanceSeed(Object* object)
{
    int seed = object->seed;
    Generate(1, object->limit, &seed, &object->argument);
    object->seed = seed;
}
#endif

#ifdef FORWARD_ACTIVE
struct Object {
    char unknown0[0xD0];
    unsigned char unknownBits : 2;
    unsigned char suspended : 1;
};
struct Message {
    int unknown0;
    void* argument;
};
char* GetReceiver(void* object);
void Receive(void* receiver, void* argument, Message* message);

void ForwardActive(Object* object, Message* message)
{
    if (!object->suspended)
        Receive(GetReceiver(object) + 0xC, message->argument, message);
}
#endif

#ifdef BUMP_AND_REFRESH
struct Object {
    int unknown0[11];
    int revision;
    int unknown30[4];
    int members[1];
};
void UpdateMembers(int* members, void* argument);
void Refresh(Object* object);

void BumpAndRefresh(Object* object, void* argument)
{
    object->revision++;
    UpdateMembers(object->members, argument);
    Refresh(object);
}
#endif

#ifdef BUMP_AND_CLEAR
struct Object {
    int unknown0[11];
    int revision;
    int unknown30[4];
    int members[1];
};
void ClearObject(Object* object, void* argument);
void ClearMembers(int* members);
void Refresh(Object* object);

void BumpAndClear(Object* object, void* argument)
{
    object->revision++;
    ClearObject(object, argument);
    ClearMembers(object->members);
    Refresh(object);
}
#endif

#ifdef TRANSLATE_MODE
int TranslateMode(void*, unsigned mode)
{
    if (mode == 0)
        return 1;
    if (mode == 1)
        return 2;
    int result = 6;
    if (mode == 2)
        result = 0;
    return result;
}
#endif

#ifdef TAKE_RESULT
struct Object {
    int unknown0;
    unsigned char restart;
};
struct Source {
    int unknown0[2];
    int result;
};

int TakeResult(Object* object, void*, const Source* source)
{
    if (object->restart) {
        object->restart = 0;
        return -2;
    }
    if (source)
        return source->result;
    return -1;
}
#endif

#ifdef START_IF_SET
void Handler();
int Start(void* argument, void (*handler)(), void* object, void* callback, void* first, void* second);

int StartIfSet(void* object, void* callback, void* first, void* second)
{
    if (callback)
        return Start(object, Handler, object, callback, first, second);
    return 0;
}
#endif

#ifdef VALIDATE_INDEX
struct Owner {
    char unknown0[0xB0];
    void** items;
    unsigned short unknownB4;
    unsigned short itemCount;
    char unknownB8[0x28];
    int current;
};
void UpdateBase(void* object, Owner* owner);

void ValidateIndex(void* object, Owner* owner)
{
    UpdateBase(object, owner);
    if (owner->current > -1 && (owner->current >= owner->itemCount || owner->items[owner->current] == 0))
        owner->current = -1;
}
#endif
}
