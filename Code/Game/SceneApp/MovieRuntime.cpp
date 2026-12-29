#include "Components/Dispatch.h"

struct MovieObject {
    unsigned references;
    const void* dispatch;
    int type;
    bool flag;
    void* payload;
};
struct PathSink : Unresolved<8, 0x14> {
    virtual void SetPath(const char*, int) = 0;
};
struct FileEntry { unsigned unknown, stored, size; };
struct FileWorld { char unknown00[0x90]; void* files; };
struct Library : Unresolved<8, 0x10> {
    virtual void Set(int, void*) = 0;
    unsigned references;
};
struct Loader { char unknown00[0x418]; Library* states; };
struct MovieView;
struct Ref { void* object; };
struct RenderTarget {
    char unknown00[0x2C];
    Ref renderer;
};
struct Renderer {
    const void* dispatch;
    char unknown04[0x4C];
    Ref target;
    char unknown54[0x38];
};
struct Movies {
    const void* dispatch;
    const void* base;
    Loader* loader;
    MovieView* view;
    float scale;
    void* unknown14;
    bool initialized;
    RenderTarget* primary;
    RenderTarget* target;
    bool widescreen, clear;
};
extern "C" {
extern const char typeTable[], objectTable[], valueTable[], numericTable[], rendererTable[];
extern const float lower, upper;
extern FileWorld* world;
void InitObject(MovieObject*);
MovieObject* InitMovieValue(MovieObject*, bool);
void GetFilePath(void*, char*, unsigned);
bool FindFile(void*, const char*, void**, FileEntry**);
void LookupFile(const char*, void**, unsigned*, bool*);
void Release(void*);
void SetFontLibrary(Loader*, const char*);
void SetFontMap(Loader*, const char*);
void GetRenderState(void**, Library*);
void ClearState(void*);
void SetMode(Loader*, int);
void ResetMode(Loader*);
void RefreshView(MovieView*);
Renderer* GetRenderer(Movies*);
Renderer* QueryRenderer(Loader*);
void* NiNewObject(unsigned, unsigned*);
void InitRenderer(Renderer*, Loader*);
void InstallRenderer(Loader*, Renderer*);
void InitRendererRef(Ref*, Renderer*);
void AssignRenderer(Ref*, Ref*);
void ReleaseRendererRef(Ref*, int);
void InitTargetRef(Ref*, RenderTarget*);
void AssignTarget(Ref*, Ref*);
void ReleaseTargetRef(Ref*, int);
void DetachTarget(Ref*, Ref*, Ref*);
void RemoveTarget(Movies*, RenderTarget*);

#ifdef RANGE_SceneUIInitMovieType
MovieObject* InitMovieType(MovieObject* self, void* payload, bool flag) {
    InitMovieValue(self, flag);
    self->payload = payload;
    self->dispatch = typeTable;
    return self;
}
#endif

#ifdef RANGE_SceneUIInitMovieValue
MovieObject* InitMovieValue(MovieObject* self, bool flag) {
    InitObject(self);
    self->type = 12;
    self->dispatch = valueTable;
    self->flag = flag;
    return self;
}
#endif

#ifdef RANGE_SceneUIInitObject
void InitObject(MovieObject* self) {
    self->references = 1;
    self->dispatch = objectTable;
}
#endif

#ifdef RANGE_SceneUISetPath
void SetPath(void*, void* file, PathSink* sink) {
    char path[256];
    GetFilePath(file, path, sizeof(path));
    sink->SetPath(path, 0);
}
#endif

#ifdef RANGE_SceneUILookupFile
void LookupFile(const char* path, void** data, unsigned* size, bool* compressed) {
    FileEntry* entry;
    if (FindFile(world->files, path, data, &entry)) {
        if (entry->stored != entry->size) *compressed = true;
        *size = entry->size;
    }
}
#endif

#ifdef RANGE_SceneUIInitNumeric
MovieObject* InitNumeric(MovieObject* self) {
    InitObject(self);
    self->type = 8;
    self->dispatch = numericTable;
    return self;
}
#endif

#ifdef RANGE_SceneUISetLibrary
void SetLibrary(Library* self, void* library) {
    self->Set(1, library);
}
#endif

#ifdef RANGE_SceneUISetScale
void SetScale(Movies* self, float value) {
    float capped = value < upper ? value : upper;
    self->scale = capped < lower ? lower : capped;
}
#endif

#ifdef RANGE_SceneUISetTranslator
void SetTranslator(Movies* self, void* translator) {
    self->loader->states->Set(3, translator);
}
#endif

#ifdef RANGE_SceneUILoadFontLibrary
void LoadFontLibrary(Movies* self, const char* path) {
    SetFontLibrary(self->loader, path);
}
#endif
#ifdef RANGE_SceneUILoadFontMap
void LoadFontMap(Movies* self, const char* path) {
    SetFontMap(self->loader, path);
}
#endif

#ifdef RANGE_SceneUIUpdateMode
void UpdateMode(Movies* self, bool enabled) {
    if (self->clear) {
        void* state;
        GetRenderState(&state, self->loader->states);
        ClearState(state);
        if (state) Release(state);
    }
    if (self->loader) {
        if (enabled) SetMode(self->loader, 0);
        else {
            ResetMode(self->loader);
            SetMode(self->loader, -1);
        }
    }
}
#endif

#ifdef RANGE_SceneUIRefreshMovie
void RefreshMovie(Movies* self) { RefreshView(self->view); }
#endif

#ifdef RANGE_SceneUIGetRenderer
Renderer* GetRenderer(Movies* self) {
    Renderer* renderer = QueryRenderer(self->loader);
    if (!renderer) {
        unsigned tag = 0;
        renderer = static_cast<Renderer*>(NiNewObject(sizeof(Renderer), &tag));
        if (renderer) {
            InitRenderer(renderer, self->loader);
            renderer->dispatch = rendererTable;
        }
        InstallRenderer(self->loader, renderer);
    }
    return renderer;
}
#endif

#ifdef RANGE_SceneUISetRenderer
void SetRenderer(Movies* self, RenderTarget* target) {
    self->primary = target;
    Ref renderer;
    InitRendererRef(&renderer, GetRenderer(self));
    AssignRenderer(&target->renderer, &renderer);
    ReleaseRendererRef(&renderer, -1);
}
#endif

#ifdef RANGE_SceneUISetTarget
void SetTarget(Movies* self, RenderTarget* target) {
    if (self->target) RemoveTarget(self, self->target);
    self->target = target;
    Renderer* renderer = GetRenderer(self);
    Ref copy;
    InitTargetRef(&copy, target);
    AssignTarget(&renderer->target, &copy);
    ReleaseTargetRef(&copy, -1);
}
#endif

#ifdef RANGE_SceneUIRemoveTarget
void RemoveTarget(Movies* self, RenderTarget*) {
    RenderTarget* target = self->target;
    Renderer* renderer = GetRenderer(self);
    Ref result, copy;
    InitTargetRef(&copy, target);
    DetachTarget(&result, &renderer->target, &copy);
    ReleaseTargetRef(&result, -1);
    ReleaseTargetRef(&copy, -1);
    self->target = 0;
}
#endif
}
