// Update an interpolator according to its mode byte and remember the time used.
// Mode 1 delegates to one source and any other nonzero mode blends all of them.
extern "C" {
struct BlendInterpolator {
    const void* methods;
    unsigned references;
    float lastTime;
    char unknown0C[2];
    unsigned char mode;
};

int UpdateSingle(BlendInterpolator* self, float time, void* target, void* value);
void ComputeWeights(BlendInterpolator* self);
int UpdateBlend(BlendInterpolator* self, float time, void* target, void* value);

int UpdateInterpolator(BlendInterpolator* self, float time, void* target, void* value)
{
    int result = 0;
    if (self->mode == 1) {
        result = UpdateSingle(self, time, target, value);
    } else if (self->mode) {
        ComputeWeights(self);
        result = UpdateBlend(self, time, target, value);
    }
    self->lastTime = time;
    return result;
}
}
