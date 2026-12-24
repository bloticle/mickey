// Small queries, flag setters and adapters that pass a result from one function to the next.
// One body per shape and one unit per copy. Owners are unknown, so names describe behaviour only.
extern "C" {

#ifdef SET_FLAG
struct Object {
    int unknown0[2];
    unsigned short flags;
};

void SetFlag(Object* object, bool enabled)
{
    if (enabled)
        object->flags |= FLAG;
    else
        object->flags &= ~FLAG;
}
#endif

#ifdef MAP_CODE
int MapCode(int code)
{
    switch (code) {
    case FIRST:
        return FIRST_RESULT;
    case SECOND:
        return SECOND_RESULT;
    default:
        return OTHER_RESULT;
    }
}
#endif

#ifdef CALL_FOUR
void First();
void Second();
void Third();
void Fourth();

void CallFour()
{
    First();
    Second();
    Third();
    Fourth();
}
#endif

#ifdef STATUS_FROM_RESULT
int Perform();

int StatusFromResult()
{
    return Perform() != 0 ? -1 : 0;
}
#endif

#ifdef SCALED_FUNCTION
extern const float scale;
double EvaluateDouble(double value);

float Evaluate(float value)
{
    return EvaluateDouble(scale * value);
}
#endif

#ifdef FORWARD_SECOND_FLOAT
#define SLOTS8(n) \
    virtual void Slot##n##0(); virtual void Slot##n##1(); virtual void Slot##n##2(); virtual void Slot##n##3(); \
    virtual void Slot##n##4(); virtual void Slot##n##5(); virtual void Slot##n##6(); virtual void Slot##n##7();
struct Object {
    SLOTS8(0) SLOTS8(1) SLOTS8(2) SLOTS8(3) SLOTS8(4)
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53();
    virtual void Slot54(); virtual void Slot55(); virtual void Slot56();
    virtual void Update(float value);
};

bool ForwardFloat(Object* object, float, float value)
{
    object->Update(value);
    return true;
}
#endif

#ifdef CALL_TWICE
void First(void* argument);
void Second(void* argument);

void CallTwice(void*, void* argument)
{
    First(argument);
    Second(argument);
}
#endif

#ifdef FORWARD_BYTE
char* GetOwner(void* object);
void Apply(void* member, unsigned char value);

void ForwardByte(void* object, const unsigned char* value)
{
    Apply(GetOwner(object) + 0xc, *value);
}
#endif

#ifdef GET_THEN_STORE
void* GetValue(const void* source);
void StoreValue(void* target, void* value);

void GetThenStore(void* target, const void* source)
{
    StoreValue(target, GetValue(source));
}
#endif

#ifdef COMPARE_DOUBLE
extern const char constant[];
int CompareBytes(const void* first, const void* second, unsigned size);

bool IsConstant(double value)
{
    return CompareBytes(&value, constant, sizeof(value)) == 0;
}
#endif

#ifdef GET_DOUBLE
extern const char constant[];
void* memcpy(void* target, const void* source, unsigned size);

double GetConstant()
{
    double value;
    memcpy(&value, constant, sizeof(value));
    return value;
}
#endif

#ifdef READ_GUARDED
extern unsigned char flag;
int OSDisableInterrupts();
void OSRestoreInterrupts(int enabled);

unsigned char ReadFlag()
{
    int enabled = OSDisableInterrupts();
    unsigned char value = flag;
    OSRestoreInterrupts(enabled);
    return value;
}
#endif

#ifdef CALL_OR_TRUE
struct Owner {
    char base[0x2c];
    char table[4];
};
void* Find(void* table, void* key);
int Use(void* item, void* argument);

int CallOrTrue(Owner* owner, void* key, void* argument)
{
    void* item = Find(owner->table, key);
    if (item != 0)
        return Use(item, argument);
    return 1;
}
#endif

#ifdef LOOKUP_BY_FLAGS
void* Find(void* table, unsigned flags);
void* Use(void* argument, void* item);

void* Lookup(void* table, void* argument, unsigned flags)
{
    if (flags & 0x01000000)
        return Use(argument, Find(table, flags));
    return 0;
}
#endif

#ifdef SIGN_EXTEND
int ReadBits(void* reader, int bits);

int ReadSigned(void* reader, int bits)
{
    int value = ReadBits(reader, bits);
    if (value & (1 << (bits - 1)))
        value |= -1 << bits;
    return value;
}
#endif

#ifdef CALL_UNLESS_BUSY
struct Target {
    char unknown0[0x28];
    void* activity;
};
bool IsBusy(void* activity);
int Perform(void* object, Target** target);

int Call(void* object, Target** target)
{
    if (IsBusy((*target)->activity))
        return 0;
    return Perform(object, target);
}
#endif

#ifdef WRITE_ITEMS
struct Stream {
    int unknown0;
    unsigned position;
    int unknown8;
    unsigned (*write)(Stream* stream, const void* data, unsigned bytes, const unsigned* itemSizes, unsigned sizeCount);
};

void WriteItems(Stream* stream, const void* data, unsigned count)
{
    unsigned itemSize = ITEM_SIZE;
    stream->position += stream->write(stream, data, count * ITEM_SIZE, &itemSize, 1);
}
#endif

#ifdef GET_THEN_SET
void* GetManager(void* argument);
void SetValue(void* manager, void* argument);

void GetThenSet(void* argument)
{
    SetValue(GetManager(argument), argument);
}
#endif

#ifdef FIND_THEN_READ
int FindIndex(void* table, void* key);
int ReadIndex(void* table, int index, void* first, void* second);

int FindThenRead(void* table, void* key, void* first, void* second)
{
    int index = FindIndex(table, key);
    if (index < 0)
        return 0;
    return ReadIndex(table, index, first, second);
}
#endif

#ifdef CREATE_THEN_ATTACH
void* CreateItem(void* owner, void* argument);
void* ResolveItem(void* source);
int Attach(void* item, void* source);

int CreateThenAttach(void* owner, void* source, void* argument)
{
    void* item = CreateItem(owner, argument);
    if (item == 0)
        return 0;
    void* resolved = ResolveItem(source);
    if (resolved != 0)
        return Attach(item, resolved);
    return 0;
}
#endif

#ifdef FORMAT_TEXT
int Print(char* buffer, unsigned size, const char* format, ...);
void Emit(void* target, const char* text);

bool FormatText(void* target, int value, const char* format)
{
    char buffer[LENGTH];
    int length = Print(buffer, LENGTH - 1, format, value);
    if (length >= 0 && length < sizeof(buffer)) {
        Emit(target, buffer);
        return true;
    }
    return false;
}
#endif

#ifdef APPLY_BY_STATE
struct Object {
    char unknown0[0x8c];
    unsigned unused : 12;
    unsigned enabled : 1;
    unsigned remaining : 19;
};
int GetState(Object* object, int enabled);
void ApplyPositive(Object* object, void* argument);
void ApplyNegative(Object* object, void* argument);

void ApplyByState(Object* object, void* argument)
{
    switch (GetState(object, object->enabled)) {
    case 1:
        ApplyPositive(object, argument);
        break;
    case -1:
        ApplyNegative(object, argument);
        break;
    }
}
#endif

#ifdef ASSIGN_TEXT
struct Object {
    char unknown0[0x10];
    char text[0x1a];
    unsigned short flags;
};
unsigned TextLength(const void* text);
void Clear(void* text);
void Assign(void* target, const void* text, unsigned length);

void AssignText(Object* object, const void* text, unsigned length)
{
    if (length == -1)
        length = TextLength(text);
    Clear(object->text);
    Assign(object->text, text, length);
    object->flags |= 0x100;
}
#endif

#ifdef FETCH_TEMPORARY
struct Reference {
    void* target;
};
struct Owner {
    char unknown0[0x30];
    char source[4];
};
void GetSource(Reference* result, const void* source);
void Convert(Reference* result, const Reference* source);
void Destroy(Reference* reference, int release);

void* Fetch(Owner* owner)
{
    Reference source;
    GetSource(&source, owner->source);
    Reference converted;
    Convert(&converted, &source);
    void* target = converted.target;
    Destroy(&converted, -1);
    Destroy(&source, -1);
    return target;
}
#endif

#if defined(EQUALS_TEXT) || defined(COMPARE_TEXT)
struct TextHandle {
    void* data;
};
int Compare(const TextHandle* handle, const char* text);
#endif

#ifdef EQUALS_TEXT
unsigned strlen(const char* text);
unsigned GetLength(const TextHandle* handle);

bool Equals(const TextHandle* handle, const char* text)
{
    if (text == 0)
        return handle->data == (void*)0;
    unsigned length = GetLength(handle);
    unsigned textLength = strlen(text);
    if (textLength != length)
        return false;
    return Compare(handle, text) == 0;
}
#endif

#ifdef COMPARE_TEXT
const char* GetChars(const TextHandle* handle, int count);
int CompareChars(const char* first, const char* second);

int Compare(const TextHandle* handle, const char* text)
{
    if (text == 0 && handle->data == 0)
        return 0;
    if (text == 0)
        return *GetChars(handle, 1);
    if (handle->data == 0)
        return -*text;
    return CompareChars(GetChars(handle, 1), text);
}
#endif
}
