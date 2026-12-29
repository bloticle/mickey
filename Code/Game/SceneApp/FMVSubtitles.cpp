#include "Name.h"

struct Subtitles {
    int x, y;
    unsigned color;
    Name text;
};

extern "C" {
extern void* menuManager;
void InitBase(Subtitles*);
void SendCommand(void*, const char*, const char*, const char*);
void SetGlobal(void*, const char*, Subtitles*, int);
void ResetSubtitles(Subtitles*);
void UpdateSubtitles(Subtitles*);

#ifdef RANGE_WiiInitSubtitles
Subtitles* InitSubtitles(Subtitles* self) {
    InitBase(self);
    self->text.text = emptyName;
    ResetSubtitles(self);
    return self;
}
#endif

#ifdef RANGE_WiiOpenSubtitles
void OpenSubtitles(Subtitles* self) {
    SendCommand(menuManager, "Open", "Menu", "FMVSubs");
    ResetSubtitles(self);
    UpdateSubtitles(self);
}
#endif

#ifdef RANGE_WiiCloseSubtitles
void CloseSubtitles(Subtitles*) {
    SendCommand(menuManager, "Close", "Menu", "FMVSubs");
}
#endif

#ifdef RANGE_WiiShowSubtitles
void ShowSubtitles(Subtitles*) {
    SendCommand(menuManager, "FMVSubCommand", "Show", "");
}
#endif

#ifdef RANGE_WiiHideSubtitles
void HideSubtitles(Subtitles*) {
    SendCommand(menuManager, "FMVSubCommand", "Hide", "");
}
#endif

#ifdef RANGE_WiiUpdateSubtitles
void UpdateSubtitles(Subtitles* self) {
    SetGlobal(menuManager, "_global.FMVSUB_INFO", self, 3);
    SendCommand(menuManager, "FMVSubCommand", "Update", self->text.text);
}
#endif
}
