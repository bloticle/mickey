#define RANGE_Brush
#include <cassert>
#include "../Code/Game/SceneApp/Brush.cpp"

extern "C" {
void SetMotionFlag(MotionContext*, bool) {}
void SetMotionParameter(MotionContext*, unsigned, float) {}
void SetMotionValue350(MotionContext*, float) {}
void Brush_ChangeContext(Brush*, bool context) { assert(context == 0); }
}
int main() {
    Brush brush = {};
    MotionContext motion = {};
    brush.motion = &motion;
    brush.startPaint = {"paint on"};
    brush.startThinner = {"thinner on"};
    brush.endPaint = {"paint off"};
    brush.endThinner = {"thinner off"};
    brush.startPaintInstant = {"instant"};
    assert(Brush_ProcessInput(&brush, brush.startPaint, 0, 0));
    assert(brush.flags == PaintHeld);
    assert(Brush_ProcessInput(&brush, brush.startThinner, 0, 0));
    assert(brush.flags == (PaintHeld | ThinnerHeld));
    Brush_ProcessInput(&brush, brush.endPaint, 0, 0);
    assert(brush.flags == ThinnerHeld);
    Brush_ProcessInput(&brush, brush.endThinner, 0, 0);
    assert(brush.flags == 0);
    assert(!Brush_ProcessInput(&brush, brush.startPaintInstant, 0, 0));
    assert(Brush_ShouldBeBrushingInMotionState(&brush, 0));
    motion.state3A4 = 1;
    assert(!Brush_ShouldBeBrushingInMotionState(&brush, 0));
    for (int state = 1; state < 14; ++state)
        assert(Brush_ShouldBeBrushingInMotionState(&brush, state) == (state <= 2));
    assert(Brush_ProcessEvent(&brush, {0x8024}) && brush.flags == 1);
    assert(Brush_ProcessEvent(&brush, {0x29}) && brush.flags == 0x11);
    assert(Brush_ProcessEvent(&brush, {0x8025}) && brush.flags == 0x10);
    brush.flags |= PaintHeld | ThinnerHeld;
    Brush_Reset(&brush);
    assert(brush.flags == 0x10);
}
