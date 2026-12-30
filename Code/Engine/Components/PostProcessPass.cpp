#include "CachedObject.h"

struct BloomFields {
    CachedSetting threshold[3];
    CachedSetting offset;
    CachedSetting scale[3];
    CachedSetting weights[7];
    CachedSetting hardThreshold;
};
struct BloomCache {
    char unknown00[0xD3D8];
    BloomFields bloom;
};
struct PassArray {
    const void* dispatch;
    void* data;
    char unknown08[8];
};
struct PostProcessPass {
    const char* primary;
    char unknown04[8];
    void* first;
    void* second;
    char unknown14[0x38];
    Name name;
    const char* secondary;
    Name passName;
    char unknown58[0x20];
    PassArray passes;
    CachedObject* root;
    char unknown8C[0x4C];
    CachedObject* bloom;
    unsigned unknownDC;
    CachedObject* monochrome;
    CachedObject* effectE4;
    CachedObject* effectE8;
    CachedObject* effectEC;
    CachedObject* effectF0;
    char unknownF4[0x2C];
};
extern "C" {
extern BloomCache cache;
extern const char passTable[], arrayTable[];
void DestroyEntry(void*,int);
void NiDeleteArray(void*);
void NiDeleteObject(void*,unsigned);
void ReleaseEntries(void*,void(*)(void*,int),void(*)(void*),int);
void DestroyName(Name*,int);
void DestroyFirst(void*,int);
void DestroySecond(void*,int);
void DestroyBase(void*,int);

inline void ReleaseArray(PassArray* array) {
    if (array) {
        array->dispatch = arrayTable;
        ReleaseEntries(array->data,DestroyEntry,NiDeleteArray,1);
    }
}

#ifdef RANGE_DestroyPostProcessPass
PostProcessPass* DestroyPostProcessPass(PostProcessPass* self,int deleting) {
    BloomFields& c = cache.bloom;
    if (self) {
        self->secondary = passTable;
        self->primary = passTable + 8;
        ClearCached(self->root);
        ClearCached(self->bloom);
        ClearCached(self->monochrome);
        ClearCached(self->effectEC);
        ClearCached(self->effectF0);
        ClearCached(self->effectE8);
        ClearCached(c.threshold[0].object);
        ClearCached(c.threshold[1].object);
        ClearCached(c.threshold[2].object);
        ClearCached(c.offset.object);
        ClearCached(c.scale[0].object);
        ClearCached(c.scale[1].object);
        ClearCached(c.scale[2].object);
        ClearCached(c.weights[0].object);
        ClearCached(c.weights[1].object);
        ClearCached(c.weights[2].object);
        ClearCached(c.weights[3].object);
        ClearCached(c.weights[4].object);
        ClearCached(c.weights[5].object);
        ClearCached(c.weights[6].object);
        ClearCached(c.hardThreshold.object);
        ReleaseSlot(&self->effectF0);
        ReleaseSlot(&self->effectEC);
        ReleaseSlot(&self->effectE8);
        ReleaseSlot(&self->effectE4);
        ReleaseSlot(&self->monochrome);
        ReleaseSlot(&self->bloom);
        ReleaseSlot(&self->root);
        PassArray* array = &self->passes;
        if (array) ReleaseArray(array);
        if (&self->passName)
            ReleaseName(&self->passName);
        if (self) {
            DestroyName(&self->name,-1);
            DestroySecond(&self->second,-1);
            DestroyFirst(&self->first,-1);
            DestroyBase(self,0);
        }
        if (deleting > 0)
            NiDeleteObject(self,sizeof(PostProcessPass));
    }
    return self;
}
#endif
}
