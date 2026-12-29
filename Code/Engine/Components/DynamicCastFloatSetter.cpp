// MouseTrap property setter with NiDynamicCast + float field + revision increment (REL, 192 B).
struct NiRTTI {
    const char* name;
    const NiRTTI* base;
};

struct NiObject {
    virtual void Pad00() = 0; // +0x08
    virtual void Pad04() = 0; // +0x0C
    virtual const NiRTTI* GetRTTI() const = 0; // +0x10
};

struct TargetObj {
    char pad0[REV_OFF];
    unsigned int revision;
#if FIELD_OFF > REV_OFF + 4
    char pad1[FIELD_OFF - REV_OFF - 4];
#endif
    float field;
};

struct PropHost {
    char pad[NODE_OFF];
    NiObject* node;
};

extern "C" {
extern const NiRTTI gTargetRTTI;
void SetProperty(void* prop, const float* val);

static inline bool IsKindOf(const NiRTTI* target, const NiObject* obj) {
    for (const NiRTTI* r = obj->GetRTTI(); r; r = r->base) {
        if (r == target) {
            return true;
        }
    }
    return false;
}

static inline TargetObj* DynamicCast(NiObject* obj) {
    if (!obj) {
        return 0;
    }
    return IsKindOf(&gTargetRTTI, obj) ? reinterpret_cast<TargetObj*>(obj) : 0;
}

void Entry(PropHost* self, void* prop, const float* val) {
    SetProperty(prop, val);
    TargetObj* target = DynamicCast(self->node);
    if (target) {
        target->field = *val;
        target->revision++;
    }
}
}
