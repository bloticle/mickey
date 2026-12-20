#include "../../Engine/Scripting/ScriptArgs.h"

struct Hud;
struct Screen {
    char unknown[0xBD];
    bool reticleOnly;
};

extern "C" {
extern Hud* hud;
extern Screen* screen;
extern const float defaultDuration; // -1.0f
void SetHudFlag(Hud*, bool);
void SetVisibility(Hud*, bool, bool);
bool IsVisible(Hud*);
void SetReticleFlag(Hud*, bool);
void SetReticleVisible(Hud*, bool);
void FadeIn(Screen*, float, bool);
void FadeOut(Screen*, float, bool);
void ToggleDebug(Screen*);
void SetReticleOnly(Screen*, bool);

#pragma dont_inline on
void ToggleDebug(Screen*) {}

void SetReticleOnly(Screen* self, bool active) {
    self->reticleOnly = active;
}
#pragma dont_inline off

extern int HideHudArgs;
int HideHud(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x550, HideHudArgs);
    SetHudFlag(hud, false);
    SetVisibility(hud, false, true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ShowHudArgs;
int ShowHud(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x558, ShowHudArgs);
    SetHudFlag(hud, true);
    SetVisibility(hud, true, true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int StartFadeOutArgs;
int StartFadeOut(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 1, scriptNames + 0x560, StartFadeOutArgs);
    float duration;
    PopFloat(&args, duration);
    FadeOut(screen, duration, false);
    ReleaseArgs(&args, -1);
    return 0;
}

int StartFadeIn(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    float duration = defaultDuration;
    if (Count(&args) > 0) {
        duration = defaultDuration;
        PopFloat(&args, duration);
    }
    FadeIn(screen, duration, false);
    ReleaseArgs(&args, -1);
    return 0;
}

int StartFadeInNoHUD(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    float duration = defaultDuration;
    if (Count(&args) > 0) {
        duration = defaultDuration;
        PopFloat(&args, duration);
    }
    FadeIn(screen, duration, true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ShowReticleOnlyArgs;
int ShowReticleOnly(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x56D, ShowReticleOnlyArgs);
    SetReticleFlag(hud, true);
    SetReticleVisible(hud, true);
    SetReticleOnly(screen, true);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int HideReticleOnlyArgs;
int HideReticleOnly(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x57D, HideReticleOnlyArgs);
    SetReticleFlag(hud, false);
    SetReticleVisible(hud, false);
    SetReticleOnly(screen, false);
    ReleaseArgs(&args, -1);
    return 0;
}
struct UI;
struct Name { const char* text; };
struct CursorData { int type, x, y; };
extern UI* ui;
extern const char* emptyName;
void PopInt(ScriptArgs*, int&);
void PopName(ScriptArgs*, Name&);
void ReleaseName(Name*);
int Compare(const char*, const char*);
void SetVariable(UI*, const char*, const CursorData&, int);
void CallMovie(UI*, const char*, const char*, const char*);
void CallBool(UI*, const char*, const char*, bool);
void CallInt(UI*, const char*, const char*, int);

int MoveScriptedReticleLocation(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    int x = 0, y = 0;
    int count = Count(&args);
    if (count > 1) {
        y = 0;
        PopInt(&args, y);
    }
    if (count > 0) {
        x = 0;
        PopInt(&args, x);
    }
    // _global.P1_CURSOR_DATA holds a type followed by the two coordinates.
    CursorData data;
    data.type = 7;
    data.x = x;
    data.y = y;
    SetVariable(ui, scriptNames + 0x58D, data, 3);
    // Cursor.UpdateScriptedReticleDestination
    CallMovie(ui, scriptNames + 0x5A4, scriptNames + 0x5AB, scriptNames + 0x52A);
    ReleaseArgs(&args, -1);
    return 0;
}

int SetScriptedReticleLocation(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    int x = 0, y = 0;
    int count = Count(&args);
    if (count > 1) {
        y = 0;
        PopInt(&args, y);
    }
    if (count > 0) {
        x = 0;
        PopInt(&args, x);
    }
    // _global.P1_CURSOR_DATA holds a type followed by the two coordinates.
    CursorData data;
    data.type = 7;
    data.x = x;
    data.y = y;
    SetVariable(ui, scriptNames + 0x58D, data, 3);
    // Cursor.UpdateScriptedReticleLocation
    CallMovie(ui, scriptNames + 0x5A4, scriptNames + 0x5CC, scriptNames + 0x52A);
    ReleaseArgs(&args, -1);
    return 0;
}

int SetReticleScriptDriven(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    bool driven = false;
    if (Count(&args) > 0) {
        driven = false;
        PopBool(&args, driven);
    }
    CallBool(ui, scriptNames + 0x5EA, scriptNames + 0x52A, driven);
    ReleaseArgs(&args, -1);
    return 0;
}

inline bool Matches(const char* text, const char* value) {
    if (text == value)
        return true;
    if (!value || !text)
        return false;
    return Compare(text, value) == 0;
}

int SetScriptedReticleType(ScriptState* state) {
    ScriptArgs args = {state};
    Count(&args);
    Name mode = {emptyName}, target = {emptyName};
    int count = Count(&args);
    if (count > 1)
        PopName(&args, target);
    if (count > 0)
        PopName(&args, mode);

    const char* label = mode.text;
    // The two mode strings are Hose and Shotgun.
    int style = 0;
    if (Matches(label, scriptNames + 0x601))
        style = 3;
    else if (Matches(label, scriptNames + 0x606))
        style = 2;

    // Each group has neutral, Hostile and Friendly cursor IDs.
    int cursor;
    if (style == 3) {
        label = target.text;
        if (Matches(label, scriptNames + 0x60E))
            cursor = 5;
        else if (Matches(label, scriptNames + 0x616))
            cursor = 6;
        else
            cursor = 4;
    } else {
        label = target.text;
        if (Matches(label, scriptNames + 0x60E))
            cursor = 2;
        else if (Matches(label, scriptNames + 0x616))
            cursor = 3;
        else
            cursor = 1;
    }
    CallInt(ui, scriptNames + 0x61F, scriptNames + 0x52A, cursor);
    ReleaseName(&target);
    ReleaseName(&mode);
    ReleaseArgs(&args, -1);
    return 0;
}



extern int ToggleDebugTextArgs;
int ToggleDebugText(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x636, ToggleDebugTextArgs);
    ToggleDebug(screen);
    ReleaseArgs(&args, -1);
    return 0;
}

extern int ToggleHudVisibilityArgs;
int ToggleHudVisibility(ScriptState* state) {
    ScriptArgs args = {state};
    CheckCount(args, 0, scriptNames + 0x646, ToggleHudVisibilityArgs);
    bool visible = IsVisible(hud);
    SetVisibility(hud, !visible, true);
    ReleaseArgs(&args, -1);
    return 0;
}
}
