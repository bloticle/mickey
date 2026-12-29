#include "Scripting/ScriptArgs.h"

struct GlobalValue {
    short value;
    bool save;
};
typedef unsigned short Index;

struct Tag {
    unsigned id;
    Tag() : id(0) {}
};
struct Allocator { unsigned char state; Allocator() : state(0) {} };
extern "C" GlobalValue* Resize(const Allocator&, GlobalValue*, unsigned, unsigned, const Tag&);
extern "C" GlobalValue* Allocate(const Allocator&, unsigned, const Tag&);

struct GlobalArray {
    GlobalValue* data;
    Index count;
    Index capacity;

    static int Growth(Index capacity, Index requested) {
        // Stop doubling once the next capacity would overflow an Index.
        if (capacity > 0x7FFF)
            return 0xFFFF - capacity;
        return requested > Index(capacity * 2) ? requested - capacity : capacity;
    }

    void Grow(Index extra) {
        Index next = capacity + extra;
        if (data)
            data = Resize(Allocator(), data, count, next, Tag());
        else
            data = Allocate(Allocator(), next * sizeof(GlobalValue), Tag());
        capacity = next;
    }

    void Reserve(int requested) {
        Index current = capacity;
        if (requested > current) {
            int extra = Growth(current, requested);
            if (extra > 0)
                Grow(extra);
        }
    }

    void SetCount(int requested) {
        Reserve(requested);
        Index size = requested;
        if (size < count) {
            for (Index i = size; i < count; ++i) data[i].~GlobalValue();
        }
        count = size;
    }
};
struct GlobalDataManager {
    char unknown00[0x28];
    GlobalArray values, defaults;
};

extern "C" {
extern GlobalDataManager* globals;
extern int expectedArgs;
void PushNil(ScriptArgs*);
unsigned FixedString_Length(const Name&);
bool GetGlobal(GlobalDataManager*, const Name&, short&);
bool SetGlobal(GlobalDataManager*, const Name&, short, bool);
bool SaveQuestGlobal(GlobalDataManager*, const Name&);

#ifdef RANGE_GlobalResize
void ResizeGlobals(GlobalDataManager* self, unsigned short count) {
    self->defaults.SetCount(count);
    self->values.SetCount(count);
}
#endif

#ifdef RANGE_GlobalArchive
struct Archive;
bool Archive_IsLoading(Archive*);
void ReadWord(Archive*, const char*, int&, int);
void ReadData(Archive*, const char*, void*, unsigned);
void Archive_WriteWord(Archive*, const char*, unsigned);
void Archive_WriteData(Archive*, const char*, const void*, unsigned, unsigned);

void SaveLoadGlobals(GlobalDataManager* self, Archive* archive) {
    if (Archive_IsLoading(archive)) {
        int count;
        ReadWord(archive, "GDMArraySize", count, 0);
        self->values.SetCount(count);
        ReadData(archive, "GDMArray", self->values.data, self->values.count * sizeof(GlobalValue));
        // Only globals marked for saving retain the value read from the archive.
        for (int i = 0; i < count; ++i) {
            if (!self->values.data[(Index)i].save)
                self->values.data[(Index)i].value = self->defaults.data[(Index)i].value;
        }
    } else {
        Archive_WriteWord(archive, "GDMArraySize", self->values.count);
        Archive_WriteData(archive, "GDMArray", self->values.data, self->values.count * sizeof(GlobalValue), 4);
    }
}
#endif

inline int ReturnNil(ScriptArgs& args, Name& name) {
    PushNil(&args);
    ReleaseName(&name);
    ReleaseArgs(&args, -1);
    return 1;
}

#ifdef RANGE_Script_SetGlobal
int Script_SetGlobal(ScriptState* state) {
    ScriptArgs args = {state};
    CheckMinimum(args, 2, "ScriptSetGlobal", expectedArgs,
                 "Too few arguments passed to %s - got %d, needed %d");
    Name name = {emptyName};
    int value = 0;
    bool silent = false;
    int count = Count(&args);
    if (count > 2) {
        silent = false;
        PopBool(&args, silent);
    }
    if (count > 1) {
        value = 0;
        PopInt(&args, value);
    }
    if (count > 0) PopName(&args, name);
    if (SetGlobal(globals, name, value, silent)) {
        PushInt(&args, value);
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 1;
    }
    return ReturnNil(args, name);
}
#endif

#ifdef RANGE_Script_GetGlobal
int Script_GetGlobal(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptGetGlobal", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Name name = {emptyName};
    PopName(&args, name);
    if (FixedString_Length(name) < 1) return ReturnNil(args, name);
    short value = 0;
    if (GetGlobal(globals, name, value)) {
        PushInt(&args, value);
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 1;
    }
    return ReturnNil(args, name);
}
#endif

#ifdef RANGE_Script_SaveQuestGlobal
int Script_SaveQuestGlobal(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, "ScriptSaveQuestGlobal", expectedArgs,
               "Wrong number of arguments passed to %s - got %d, expected %d");
    Name name = {emptyName};
    PopName(&args, name);
    if (FixedString_Length(name) < 1) return ReturnNil(args, name);
    short value = 0;
    if (GetGlobal(globals, name, value)) {
        SaveQuestGlobal(globals, name);
        PushInt(&args, value);
        ReleaseName(&name);
        ReleaseArgs(&args, -1);
        return 1;
    }
    return ReturnNil(args, name);
}
#endif
}
