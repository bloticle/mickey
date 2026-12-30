#include "Components/Dispatch.h"
#include "Name.h"
#include "NiSystem/NiMemObject.h"

struct TypeInfo {
    const char* name;
    TypeInfo* parent;
};
struct Request {
    virtual const TypeInfo* GetType() = 0;
    virtual void Destroy(int) = 0;
    unsigned unknown04;
    void* data;
};
struct AssetMap { unsigned storage[4]; };
struct HandlerBase : Unresolved<8, 0x18> {
    virtual unsigned char Accepts(Request*) = 0;
};
struct Handler : Unresolved<0x1C, 0x64, HandlerBase> {
    virtual void ReleaseFile(const char*) = 0;
    virtual void ReleaseBehaviorFile(const char*) = 0;
    unsigned unknown04;
    AssetMap map;
};
struct Entry { Name key; void* data; };
struct Iterator {
    void* map;
    void* bucket;
    Entry* entry;
    void* end;

    bool operator==(const Iterator& other) const {
        return map == other.map && bucket == other.bucket && entry == other.entry && end == other.end;
    }
};
struct LightFile {
    char unknown00[0x40];
    char stream[0xD24];
    const char* file;
    unsigned flags;
};

extern "C" {
extern Name behaviorData, behaviorDataError, behavior, behaviorError;
extern Name hkx, hkxError, lighting, whitelist, whitelistError;
extern void* lightManager;
extern const TypeInfo whitelistType;
void GetName(Name*, Request*);
void LoadLight(void*, const Name&, const void*, unsigned);
void FreeLight(void*, const Name&);
void InitStream(void*);
void ReadStream(void*, const void*, unsigned, unsigned*);
void FindWhitelist(Iterator*, AssetMap*, const Name&);
void EndWhitelist(Iterator*, AssetMap*);
void InsertWhitelist(Iterator*, AssetMap*, const Name&, void* const&);
void FindData(Iterator*, AssetMap*, const Name&);
void EndData(Iterator*, AssetMap*);
void InsertData(Iterator*, AssetMap*, const Name&, void* const&);
void ReleaseData(void**, int);
void AssignData(void**, void*);
void RemoveData(AssetMap*, const Iterator&);
void FindHKX(Iterator*, AssetMap*, const Name&);
void EndHKX(Iterator*, AssetMap*);
void** HKXSlot(AssetMap*, const Name&);

inline void SetName(const char* value, Name& slot) {
    const char* previous = slot.text;
    if (previous != value) {
        Name old = {previous};
        slot.text = Intern(value);
        ReleaseName(&old);
    }
}

#ifdef RANGE_BehaviorDataNames
void BehaviorDataNames() {
    SetName("HKX_behaviorData", behaviorData);
    const char* error = "HKX behavior data file load failed.";
    SetName(error, behaviorDataError);
}
#endif
#ifdef RANGE_BehaviorNames
void BehaviorNames() {
    SetName("HKX_behavior", behavior);
    const char* error = "HKX behavior file load failed.";
    SetName(error, behaviorError);
}
#endif
#ifdef RANGE_HKXNames
void HKXNames() {
    SetName("HKX", hkx);
    const char* error = "HKX file load failed.";
    SetName(error, hkxError);
}
#endif
#ifdef RANGE_LightingName
void LightingName() {
    SetName("LIT", lighting);
}
#endif
#ifdef RANGE_WhitelistNames
void WhitelistNames() {
    SetName("HKW", whitelist);
    const char* error = "error loading animation whitelist";
    SetName(error, whitelistError);
}
#endif

inline bool Matches(const TypeInfo* t, const TypeInfo* type) {
    for (; t; t = t->parent)
        if (t == type) return true;
    return false;
}

inline const char* FileName(Request* request) {
    Name key;
    GetName(&key, request);
    const char* text = key.text;
    ReleaseName(&key);
    return text;
}

#ifdef RANGE_AddData
bool AddData(Handler* self, Request* request) {
    Iterator found, end, inserted;
    Name storage;
    GetName(&storage, request);
    Name& key = storage;
    if (!self->Accepts(request)) {
        ReleaseName(&key);
        return false;
    }
    EndData(&end, &self->map);
    FindData(&found, &self->map, key);
    if (found == end) {
        void* empty = 0;
        InsertData(&inserted, &self->map, key, empty);
        ReleaseData(&empty, -1);
    }
    ReleaseName(&storage);
    return true;
}
#endif

#ifdef RANGE_HasData
bool HasData(Handler* self, Request* request) {
    Iterator found, end;
    Name storage;
    GetName(&storage, request);
    Name& key = storage;
    if (!self->Accepts(request)) {
        ReleaseName(&key);
        return false;
    }
    EndData(&end, &self->map);
    FindData(&found, &self->map, key);
    if (found == end) {
        ReleaseName(&storage);
        return false;
    }
    ReleaseName(&storage);
    return true;
}
#endif

#ifdef RANGE_EraseData
void EraseData(Handler* self, Request* request) {
    Iterator current, found, end;
    Name key;
    GetName(&key, request);
    self->Accepts(request);
    current.map = 0;
    current.bucket = 0;
    current.entry = 0;
    current.end = 0;
    EndData(&end, &self->map);
    FindData(&found, &self->map, key);
    current = found;
    AssignData(&current.entry->data, 0);
    RemoveData(&self->map, current);
    ReleaseName(&key);
}
#endif

#ifdef RANGE_GetHKX
bool GetHKX(Handler* self, Request* request, void** output) {
    if (!self->Accepts(request)) return false;
    Iterator found, end;
    Name path;
    GetName(&path, request);
    const char* file = path.text;
    ReleaseName(&path);
    Name key = {Intern(file)};
    FindHKX(&found, &self->map, key);
    ReleaseName(&key);
    EndHKX(&end, &self->map);
    if (found == end) return false;
    *output = found.entry->data;
    return *output != 0;
}
#endif

#ifdef RANGE_AddHKX
bool AddHKX(Handler* self, Request* request) {
    if (!self->Accepts(request)) return false;
    Iterator found, end;
    Name path;
    GetName(&path, request);
    const char* file = path.text;
    ReleaseName(&path);
    Name key = {Intern(file)};
    FindHKX(&found, &self->map, key);
    ReleaseName(&key);
    EndHKX(&end, &self->map);
    if (!(found == end)) return true;
    Name added = {Intern(file)};
    *HKXSlot(&self->map, added) = 0;
    ReleaseName(&added);
    return true;
}
#endif

#ifdef RANGE_ReleaseHKX
void ReleaseHKX(Handler* self, Request* request) {
    if (self->Accepts(request)) self->ReleaseFile(FileName(request));
}
#endif
#ifdef RANGE_ReleaseBehavior
void ReleaseBehavior(Handler* self, Request* request) {
    if (self->Accepts(request)) self->ReleaseBehaviorFile(FileName(request));
}
#endif

#ifdef RANGE_LoadLighting
bool LoadLighting(Handler*, Request* request, const void* data, unsigned size) {
    if (lightManager) {
        Name file;
        GetName(&file, request);
        LoadLight(lightManager, file, data, size);
        ReleaseName(&file);
    }
    return true;
}
#endif
#ifdef RANGE_FreeLighting
void FreeLighting(Handler*, Request* request) {
    if (lightManager) {
        Name file;
        GetName(&file, request);
        FreeLight(lightManager, file);
        ReleaseName(&file);
    }
}
#endif
#ifdef RANGE_ReadLighting
bool ReadLighting(LightFile* self, Request* request, const void* data, unsigned size) {
    Name file;
    GetName(&file, request);
    self->file = file.text;
    ReleaseName(&file);
    InitStream(self->stream);
    ReadStream(self->stream, data, size, &self->flags);
    return true;
}
#endif

inline void LookupWhitelist(Iterator* found, Handler* self, Request* request) {
    Name key;
    GetName(&key, request);
    FindWhitelist(found, &self->map, key);
    ReleaseName(&key);
}

#ifdef RANGE_HasWhitelist
bool HasWhitelist(Handler* self, Request* request) {
    Iterator found, end;
    LookupWhitelist(&found, self, request);
    bool loaded = false;
    EndWhitelist(&end, &self->map);
    if (!(found == end) && found.entry->data) loaded = true;
    return loaded;
}
#endif
#ifdef RANGE_AttachWhitelist
bool AttachWhitelist(Handler* self, Request* request) {
    Iterator found, end;
    LookupWhitelist(&found, self, request);
    Request* dest;
    if (!request) dest = 0;
    else dest = Matches(request->GetType(), &whitelistType) ? request : 0;
    EndWhitelist(&end, &self->map);
    if (found == end || !dest) return false;
    void* data = found.entry->data;
    if (!data) return false;
    dest->data = data;
    return true;
}
#endif
#ifdef RANGE_AddWhitelist
bool AddWhitelist(Handler* self, Request* request) {
    Iterator found, end, inserted;
    Name lookup;
    GetName(&lookup, request);
    FindWhitelist(&found, &self->map, lookup);
    ReleaseName(&lookup);
    EndWhitelist(&end, &self->map);
    if (!(found == end)) return false;
    Name key;
    GetName(&key, request);
    void* empty = 0;
    InsertWhitelist(&inserted, &self->map, key, empty);
    ReleaseName(&key);
    return true;
}
#endif
struct WhitelistFile {
    void** items;
    unsigned short count, capacity;
    Request* request;
};
struct WhitelistHandler : Handler {
    char unknown18[16];
    void* manager;
};
Request* CreateRequest(Request*);
void RemoveWhitelist(AssetMap*, Iterator*);
void Unlink(void*, Request*, WhitelistFile*);
void DestroyList(WhitelistFile*);
WhitelistFile* DestroyFile(WhitelistFile*, int);

#ifdef RANGE_CreateFile
WhitelistFile* CreateFile(WhitelistFile* self) {
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    unsigned tag = 0;
    Request* request = static_cast<Request*>(NiNewObject(0x30, &tag));
    if (request) request = CreateRequest(request);
    self->request = request;
    return self;
}
#endif

#ifdef RANGE_DestroyFile
WhitelistFile* DestroyFile(WhitelistFile* self, int release) {
    if (self) {
        if (self->request) self->request->Destroy(1);
        if (self) DestroyList(self);
        if (release > 0) NiDeleteObject(self, sizeof(WhitelistFile));
    }
    return self;
}
#endif

#ifdef RANGE_RemoveFile
void RemoveFile(WhitelistHandler* self, Request* request) {
    Iterator found, end;
    LookupWhitelist(&found, self, request);
    EndWhitelist(&end, &self->map);
    if (!(found == end)) {
        WhitelistFile* file = static_cast<WhitelistFile*>(found.entry->data);
        if (file && file->request) Unlink(self->manager, file->request, file);
        RemoveWhitelist(&self->map, &found);
        if (file) DestroyFile(file, 1);
    }
}
#endif
}
