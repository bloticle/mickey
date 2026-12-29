#include "MenuMemory.h"

extern "C" {
extern const char memoryTable[];
void InitPath(PathString*, int);
void MakeString(PathString*, const char*);
void JoinPath(PathString*, const char*, PathString*);
void Append(PathString*, PathString*, const char*);
const char* CStr(PathString*);
void Assign(PathString*, const char*);
void DestroyString(PathString*, int);
void CreateFile(const char*, int, int);
void OpenFile(const char*, void*, int);
void Write(void*, void*, unsigned);
void Seek(void*, int, int);
void Read(void*, void*, unsigned);
void CloseFile(void*);
void ResetPath(PathString*);

#ifdef RANGE_SceneUIInitBlock
SavedMemory* InitBlock(SavedMemory* self) {
    self->dispatch = memoryTable;
    self->saved = false;
    InitPath(&self->path, 100);
    self->data = 0;
    self->size = 0;
    return self;
}
#endif

#ifdef RANGE_SceneUISaveBlock
void SaveBlock(SavedMemory* self, void* data, unsigned size, const char* name) {
    PathString base, path, file;
    MakeString(&base, name);
    self->data = data;
    self->size = size;
    JoinPath(&path, "/tmp/", &base);
    Append(&file, &path, ".tmp");
    Assign(&self->path, CStr(&file));
    DestroyString(&file, -1);
    DestroyString(&path, -1);
    CreateFile(CStr(&self->path), 0x30, 0);
    OpenFile(CStr(&self->path), self->file, 3);
    Write(self->file, self->data, self->size);
    self->saved = true;
    DestroyString(&base, -1);
}
#endif

#ifdef RANGE_SceneUIRestoreBlock
void RestoreBlock(SavedMemory* self) {
    Seek(self->file, 0, 0);
    Read(self->file, self->data, self->size);
    CloseFile(self->file);
    self->saved = false;
    ResetPath(&self->path);
}
#endif
}
