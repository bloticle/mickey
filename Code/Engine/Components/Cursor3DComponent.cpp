#include "Name.h"

struct DisplayMode {
    char unknown00[0x14];
    unsigned width, unknown18, height;
};
struct Screen {
    char unknown00[0x24];
    DisplayMode* mode;
};
struct Cursor3D {
    char unknown00[0x58];
    int x, y;
    char unknown60[0x20];
    bool active;
    char unknown81[0x47];
    Name position, enable;
};

extern "C" {
extern Screen* screen;
extern const float zero, one;

inline int Pixel(float position, float size) {
    int pixel = (int)(position * size);
    pixel = pixel > 0 ? pixel : 0;
    return pixel < (int)size ? pixel : (int)size;
}

bool CursorInput(Cursor3D* self, void*, const Name& event, float x, float y) {
    if (event.text == self->position.text && self->active) {
        float width = (float)screen->mode->width;
        float height = (float)screen->mode->height;
        if (zero != width) self->x = Pixel(x, width);
        if (zero != height) self->y = Pixel(y, height);
        return false;
    } else if (event.text == self->enable.text) {
        self->active = x >= one;
    }
    return false;
}
}
