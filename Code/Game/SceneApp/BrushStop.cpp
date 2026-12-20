struct Setting { unsigned char prefix[0x18]; int value; };
struct Animation;
struct Motion {
    char prefix[0x178];
    Animation* animation;
    char unknown17C[0x210-0x17C];
    bool flag210, flag211;
    char unknown212[0x3AC-0x212];
    bool flag3AC;
};
struct BrushStopView {
    char prefix[0x58];
    Setting* setting;
    char unknown5C[0x88-0x5C];
    Motion* motion;
    void* field8C;
    char unknown90[0x120-0x90];
    float field120;
    unsigned effectHandles[2];
    char unknown12C[0x168-0x12C];
    bool flag168;
};
struct Manager { char prefix[0x7C]; void* controller; };
struct Constants { float one, tolerance, zero, epsilon, minimum, maximum; };
extern "C" {
extern const Constants constants;
extern Manager* manager;
extern void* settings;
extern const char strings[];
void ClearControl(void*, unsigned);
void* GetEffect(unsigned*);
void StopEffect(void*,int,int);
void Trigger(Animation*, int);
void SetAnimationFlag(Animation*, int, bool);
Setting* GetSetting(void*,const char*,const char*,float,float);
void SetMotionFlag(Motion*, bool);
void ClearMotionParameter(Motion*,int);
void FinishMotion(Motion*);

void Brush_Stop(BrushStopView* brush) {
    const Constants& values = constants;
    register Animation* anim;
    if (brush->field8C) {
        if (!brush->setting->value)
            ClearControl(manager->controller,8);
        unsigned* effectHandle=brush->effectHandles;
        for (int i=0; i<2; ++i, ++effectHandle) {
            void* effect = GetEffect(effectHandle);
            if (effect) StopEffect(effect,0,0);
        }
    }
    brush->field120 = values.zero;
    if (brush->motion) {
        anim = brush->motion->animation;
        if (anim) {
            Trigger(anim,0x33);
            SetAnimationFlag(anim,0x3A,false);
        }
        // The retail pool stores "CharacterMaintainVelocity" and "false".
        Setting* maintain = GetSetting(settings, strings + 0x8521, strings + 0x53, values.minimum, values.maximum);
        SetMotionFlag(brush->motion, maintain->value != 0);
        brush->motion->flag211 = true;
        ClearMotionParameter(brush->motion,1);
        brush->motion->flag210 = false;
        brush->motion->flag3AC = true;
        FinishMotion(brush->motion);
    }
    brush->flag168 = false;
}
}
