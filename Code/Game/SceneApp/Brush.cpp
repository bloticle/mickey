// SEME4Q REL .text 0xA94F8..0xA9704. Partial layouts only.
struct BrushInputName { const char* interned; };
struct BrushEvent { unsigned short id; };
struct BrushSetting {
    unsigned char unknown[0x1C];
    float value;
};
struct MotionContext {
    unsigned char unknown[0x210];
    bool flag210;
    unsigned char unknown211[0x3A4 - 0x211];
    unsigned int state3A4;
    unsigned char unknown3A8[4];
    bool flag3AC;
};
struct Brush {
    unsigned char unknown00[0x14];
    unsigned int streamSelector;
    unsigned char unknown18[0x5C - 0x18];
    unsigned int flags;
    unsigned char unknown60[0x88 - 0x60];
    MotionContext* motion;
    unsigned char unknown8C[8];
    BrushSetting* setting94;
    unsigned char unknown98[0xBC - 0x98];
    BrushInputName startPaint, startPaintInstant, endPaint, startThinner, endThinner;
    unsigned char unknownD0[0x148 - 0xD0];
    BrushSetting* setting148;
};

#if !defined(BRUSH_STREAM)
enum BrushFlags { PaintHeld = 4, ThinnerHeld = 8 };

extern "C" {
unsigned int Brush_GetField14(const Brush* brush) {
    return brush->streamSelector;
}

bool Brush_ProcessInput(Brush* brush, const BrushInputName& input, float, float) {
    if (input.interned == brush->startPaint.interned) {
        brush->flags |= PaintHeld;
        return true;
    }
    if (input.interned == brush->startThinner.interned) {
        brush->flags |= ThinnerHeld;
        return true;
    }
    if (input.interned == brush->endPaint.interned) {
        brush->flags &= ~PaintHeld;
        return true;
    }
    if (input.interned == brush->endThinner.interned) {
        brush->flags &= ~ThinnerHeld;
        return true;
    }
    return false;
}

bool Brush_ShouldBeBrushingInMotionState(const Brush* brush, int state) {
    switch (state) {
    case 0: return brush->motion->state3A4 == 0;
    case 1: case 2: return true;
    case 3: case 5: case 6: case 7: case 8:
    case 9: case 10: case 11: case 12: return false;
    default: return false;
    }
}

bool Brush_ProcessEvent(Brush* brush, const BrushEvent& event) {
    switch (event.id) {
    case 0x8024:
        brush->flags |= 1;
        return true;
    case 0x8025:
        brush->flags &= ~1u;
        return true;
    case 0x29:
        brush->flags |= 0x10;
        return true;
    default: return false;
    }
}
}

extern "C" {
void SetMotionFlag(MotionContext*, bool);
void SetMotionParameter(MotionContext*, unsigned, float);
void SetMotionValue350(MotionContext*, float);
void Brush_ChangeContext(Brush*, bool);
void Brush_SetupMotionStateVariables(Brush* brush) {
    if (brush->motion) {
        SetMotionFlag(brush->motion, true);
        SetMotionParameter(brush->motion, 1, brush->setting94->value);
        brush->motion->flag210 = true;
        brush->motion->flag3AC = false;
        SetMotionValue350(brush->motion, brush->setting148->value);
    }
}
void Brush_Reset(Brush* brush) {
    Brush_ChangeContext(brush, 0);
    brush->flags &= ~(PaintHeld | ThinnerHeld);
}
}

#else
struct StreamHandle { unsigned int id; };
struct HandleManager;
struct StreamInterface;
struct ProjectileStream;

extern "C" {
extern HandleManager *streamHandleManager;
StreamInterface *ResolveStreamHandle(HandleManager *, const StreamHandle *);
ProjectileStream *CastToProjectileStream(StreamInterface *);

#ifdef STREAM_INDEX
unsigned int Brush_GetBrushStreamIndex(const Brush *brush) {
    return brush->streamSelector != 0;
}
#else
ProjectileStream *Brush_ResolveStream(const StreamHandle *handle) {
    HandleManager *manager = streamHandleManager;
    return CastToProjectileStream(!handle->id ? 0 : ResolveStreamHandle(manager, handle));
}

// Adjacent helper. The receiver's class has not been established.
struct StreamParticipant { unsigned char prefix[0xD1]; unsigned char flags; };
void Brush_SetFlagD1_20(StreamParticipant* participant) {
    participant->flags |= 0x20;
}
#endif
}


#endif
