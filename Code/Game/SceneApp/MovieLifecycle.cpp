#include "ReferenceCount.h"

struct FlashObject;
struct FlashImages {
    FlashObject** data;
    unsigned size, capacity;
};
struct FileLoader;
struct MovieObject {
    virtual ~MovieObject();
    virtual void DeleteThis();
};
struct ManagedObject : MovieObject {
    unsigned refs;
    void Retain() {
        bool enabled = OSDisableInterrupts() != 0;
        ++refs;
        OSRestoreInterrupts(enabled);
    }
};
struct FlashPlayer;
struct MovieInstance;
struct MovieLayer;
struct MovieManager {
    char unknown00[8];
    FlashPlayer* player;
    MovieInstance* movie;
    ManagedObject* screen;
    FileLoader* loader;
    int unknown18;
    MovieLayer* layer;
    ManagedObject* pass;
};
extern "C" {
void BindLayer(MovieManager*, MovieLayer*);
void BindPass(MovieManager*, ManagedObject*);
void ResizeImages(FlashImages*, void*, unsigned);
void ShutdownMovie(MovieManager*);
void InitMovie(MovieManager*, unsigned, unsigned, unsigned, bool, const char*);

#ifdef RANGE_ScreenClearImages
void ClearImages(FlashImages* images) {
    ResizeImages(images, images, 0);
}
#endif

#ifdef RANGE_ScreenResetMovie
void ResetMovie(MovieManager* self, unsigned width, unsigned height, unsigned flags) {
    ManagedObject* pass = self->pass;
    if (pass) IncrementReference(pass->refs);
    ShutdownMovie(self);
    InitMovie(self, width, height, flags, true, "HUDElements/Flash/Cooked/MickeyContainer.gfx");
    if (self->layer) BindLayer(self, self->layer);
    if (pass) BindPass(self, pass);
    if (pass && !DecrementReference(pass->refs)) pass->DeleteThis();
}
#endif

struct MovieArray {
    const void* dispatch;
    MovieInstance** data;
    unsigned short count, capacity;
};
struct ArrayAllocator { char flags; };
extern const char arrayTable[], movieArrayTable[];
void InitArray(void*);
MovieInstance** GrowMovies(ArrayAllocator*, MovieInstance**, unsigned short, unsigned short, void**);
MovieInstance** CreateMovies(ArrayAllocator*, unsigned, void**);

#ifdef RANGE_ScreenInitMovieArray
MovieArray* InitMovieArray(MovieArray* self) {
    self->dispatch = arrayTable;
    InitArray(&self->data);
    self->data = 0;
    self->dispatch = movieArrayTable;
    self->count = 0;
    self->capacity = 0;
    // Initial reserve uses the same growth policy as subsequent requests.
    if (8 > int(self->capacity)) {
        int increase;
        if (self->capacity > 0x7FFF) increase = 0xFFFF - self->capacity;
        else {
            increase = 8u > (unsigned short)(self->capacity * 2) ? 8 - self->capacity : self->capacity;
        }
        if (increase > 0) {
            unsigned short capacity = self->capacity + (unsigned short)increase;
            void* hint;
            ArrayAllocator allocator;
            void* resizeHint;
            ArrayAllocator resizer;
            if (self->data) {
                resizeHint = 0;
                self->data = GrowMovies(&resizer, self->data, self->count, capacity, &resizeHint);
            } else {
                hint = 0;
                self->data = CreateMovies(&allocator, capacity * sizeof(MovieInstance*), &hint);
            }
            self->capacity = capacity;
        }
    }
    return self;
}
#endif

struct LayerNode {
    LayerNode* next;
    LayerNode* previous;
    ManagedObject* object;
};
struct LayerList {
    void* dispatch;
    LayerNode* first;
};

inline LayerNode* FindLayer(LayerList* list, ManagedObject** value) {
    LayerNode* current;
    LayerNode* node = list->first;
    while (node) {
        current = node;
        node = node->next;
        if (*value == current->object) return current;
    }
    return 0;
}
void RemoveNode(ManagedObject**, LayerList*, LayerNode**);
#ifdef RANGE_ScreenRemoveLayer
void RemoveLayer(ManagedObject** out, LayerList* list, ManagedObject** value) {
    ManagedObject* result;
    LayerNode* node = FindLayer(list, value);
    ManagedObject* removed;
    bool release = false;
    if (node) {
        RemoveNode(&removed, list, &node);
        value = &removed;
        release = true;
    }
    result = *value;
    *out = result;
    if (result) result->Retain();
    if (release && removed) {
        bool enabled = OSDisableInterrupts() != 0;
        unsigned refs = --removed->refs;
        OSRestoreInterrupts(enabled);
        if (!refs) removed->DeleteThis();
    }
}
#endif
}
