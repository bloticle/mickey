#include "Components/Dispatch.h"
#include "Scripting/PlayerUpdate.h"

// The Wii movie object keeps its reference count before the dispatch pointer.
struct MovieReference { unsigned references; };
struct MovieVariables : Unresolved<8, 0x48, MovieReference> {
    virtual void SetVariable(const char*, MovieValue*, int) = 0;
    virtual bool GetVariable(MovieValue*, const char*) = 0;
    virtual void SetArray(int, const char*, unsigned, const void*, unsigned, int) = 0;
};
struct Movie : Unresolved<0x54, 0x64, MovieVariables> {
    virtual void Invoke(const char*, MovieValue*, const char*, ...) = 0;
};
struct MovieView {
    char unknown00[0x98];
    Movie* movie;
};
struct UI {
    char unknown00[0xC];
    MovieView* view;
};

extern "C" {
void InvokeMovie(Movie*, const char*, MovieValue*, int);

#ifdef RANGE_MovieVariableCalls
void SetMovieStringArray(UI* ui, const char* key, const void* data, unsigned count) {
    if (ui->view) ui->view->movie->SetArray(3, key, 0, data, count, 1);
}

void SetMovieArray3(UI* ui, const char* key, const void* data, unsigned count) {
    if (ui->view) ui->view->movie->SetArray(3, key, 0, data, count, 1);
}

void SetMovieArray0(UI* ui, const char* key, const void* data, unsigned count) {
    if (ui->view) ui->view->movie->SetArray(0, key, 0, data, count, 1);
}

void SetMovieArray2(UI* ui, const char* key, const void* data, unsigned count) {
    if (ui->view) ui->view->movie->SetArray(2, key, 0, data, count, 1);
}

void FreeMovieValue(MovieValue*);
MovieValue* ReleaseMovieValue(MovieValue* value, int mode) {
    if (value) {
        value->Clear();
        if (mode > 0) FreeMovieValue(value);
    }
    return value;
}

void SetMovieText(UI* ui, const char* key, const Name& value) {
    MovieValue arg;
    arg.Init();
    arg.Set(value.text);
    if (ui->view) {
        Movie* movie = ui->view->movie;
        movie->SetVariable(key, &arg, 1);
    }
    arg.Clear();
}

void SetMovieInteger(UI* ui, const char* key, int value) {
    MovieValue arg;
    arg.Init();
    arg.Set((double)value);
    if (ui->view) {
        Movie* movie = ui->view->movie;
        movie->SetVariable(key, &arg, 1);
    }
    arg.Clear();
}

void SetMovieNumber(UI* ui, const char* key, double value) {
    MovieValue arg;
    arg.Init();
    arg.Set(value);
    if (ui->view) {
        Movie* movie = ui->view->movie;
        movie->SetVariable(key, &arg, 1);
    }
    arg.Clear();
}

void SetMovieFlag(UI* ui, const char* key, bool value) {
    MovieValue arg;
    arg.Init();
    arg.Set(value);
    if (ui->view) {
        Movie* movie = ui->view->movie;
        movie->SetVariable(key, &arg, 1);
    }
    arg.Clear();
}

bool GetMovieInteger(UI* ui, const char* key, int& value) {
    bool found = false;
    MovieValue result;
    result.Init();
    if (ui->view)
        found = ui->view->movie->GetVariable(&result, key);
    if (found)
        value = (int)result.number;
    result.Clear();
    return found;
}

void CallNoArgs(UI* ui, const char* method) {
    MovieValue result;
    result.Init();
    if (ui->view) {
        Movie* movie = ui->view->movie;
        movie->Invoke(method, &result, 0);
    }
    result.Clear();
}

void CallMovieInteger(UI* ui, const char* method, const char* key, int value) {
    MovieValue args[2];
    args[0].Init();
    args[1].Init();
    args[0].Set(key);
    args[1].Set((double)value);
    if (ui->view) InvokeMovie(ui->view->movie, method, args, 2);
    args[1].Clear();
    args[0].Clear();
}

void CallMovieNumber(UI* ui, const char* method, const char* key, double value) {
    MovieValue args[2];
    args[0].Init();
    args[1].Init();
    args[0].Set(key);
    args[1].Set(value);
    if (ui->view) InvokeMovie(ui->view->movie, method, args, 2);
    args[1].Clear();
    args[0].Clear();
}

void CallMovieFlag(UI* ui, const char* method, const char* key, bool value) {
    MovieValue args[2];
    args[0].Init();
    args[1].Init();
    args[0].Set(key);
    args[1].Set(value);
    if (ui->view) InvokeMovie(ui->view->movie, method, args, 2);
    args[1].Clear();
    args[0].Clear();
}

void CallMovieText(UI* ui, const char* method, const char* key, const char* value) {
    MovieValue args[2];
    args[0].Init();
    args[1].Init();
    args[0].Set(key);
    args[1].Set(value);
    if (ui->view) InvokeMovie(ui->view->movie, method, args, 2);
    args[1].Clear();
    args[0].Clear();
}

void MovieUpdate(UI* ui, MovieValue* args, unsigned count) {
    if (ui->view) InvokeMovie(ui->view->movie, "Update", args, count);
}
#endif

#ifdef RANGE_PlayerUpdateInit
MovieValue* InitMovieValue(MovieValue*);
MovieValue* ReleaseMovieValue(MovieValue*, int);
void ConstructValues(MovieValue*, MovieValue* (*)(MovieValue*), MovieValue* (*)(MovieValue*, int), unsigned, unsigned);

PlayerUpdate* InitUpdate(PlayerUpdate* self) {
    ConstructValues(self->fields, InitMovieValue, ReleaseMovieValue, sizeof(MovieValue), 4);
    return self;
}
#endif

#ifdef RANGE_PlayerUpdateFields
void SetOperation(PlayerUpdate* self, const Name& name) { self->fields[0].Set(name.text); }
void SetPlayer(PlayerUpdate* self, const Name& name) { self->fields[1].Set(name.text); }
void SetAttribute(PlayerUpdate* self, const Name& name) { self->fields[2].Set(name.text); }
void SetTextValue(PlayerUpdate* self, const Name& name) { self->fields[3].Set(name.text); }
void SetValue(PlayerUpdate* self, float value) { self->fields[3].Set((double)value); }
#endif

#ifdef RANGE_PlayerUpdateSend
extern UI* ui;
void MovieUpdate(UI*, MovieValue*, unsigned);
void SendUpdate(PlayerUpdate* self) {
    MovieUpdate(ui, self->fields, 4);
}
#endif

#ifdef RANGE_AssignMovie
void RetainMovie(Movie*);
void ReleaseMovie(Movie*);

Movie** AssignMovie(Movie** slot, Movie* next) {
    if (next) RetainMovie(next);
    if (*slot) ReleaseMovie(*slot);
    *slot = next;
    return slot;
}
#endif
}
