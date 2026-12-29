#include "GameSetting.h"

struct RenderSettings {
    int fifoSize;
    float lodBias;
    bool clamp;
    int anisotropy;
    bool profiling;
    bool recoverGpu;
    float retraceLimit;
    bool filter;
    bool useWeights;
    int top, middle, bottom;
};
struct RenderDefaults {
    char unknown[0x4C];
    float low, high;
    char unknown54[0x2C];
    float clear;
};
struct Renderer : Unresolved<0x08,0x5C> {
    virtual void SetColor(const PropertyTriple&) = 0;
};
extern "C" {
extern const RenderDefaults defaults;
extern bool ready;
Renderer* CreateRenderer(const RenderSettings&);
int ComponentCable();
void SetGamma(Renderer*,int);
#ifdef RANGE_LoadRenderer
Renderer* LoadRenderer() {
    const RenderDefaults& c = defaults;
    RenderSettings r;
    r.fifoSize = FindSetting(settings,"RenderFifoSize","256",c.low,c.high)->integer;
    r.lodBias = FindSetting(settings,"RenderLodBias","0.0",c.low,c.high)->value;
    r.clamp = FindSetting(settings,"RenderLodBiasClamp","false",c.low,c.high)->integer != 0;
    r.anisotropy = FindSetting(settings,"RenderAnsioFilering","0",c.low,c.high)->integer;
    r.profiling = FindSetting(settings,"EnableRenderProfiling","false",c.low,c.high)->integer != 0;
    r.recoverGpu = FindSetting(settings,"EnableGPUHangRecovery","false",c.low,c.high)->integer != 0;
    r.retraceLimit = FindSetting(settings,"GPUHangMissedRetraceLimit","300",c.low,c.high)->value;
    r.filter = FindSetting(settings,"RenderEnableVFilter","true",c.low,c.high)->integer != 0;
    r.useWeights = FindSetting(settings,"RenderVFilterWeightEnable","false",c.low,c.high)->integer != 0;
    r.top = FindSetting(settings,"RenderVFilterWeightTop","0",c.low,c.high)->integer;
    r.middle = FindSetting(settings,"RenderVFilterWeightMiddle","0",c.low,c.high)->integer;
    r.bottom = FindSetting(settings,"RenderVFilterWeightBottom","0",c.low,c.high)->integer;
    Renderer* renderer = CreateRenderer(r);
    int gamma;
    bool component = ComponentCable() != 0;
    if (component)
        gamma = FindSetting(settings,"GammaSettingComponent","0",c.low,c.high)->integer;
    else
        gamma = FindSetting(settings,"GammaSettingComposite","0",c.low,c.high)->integer;
    SetGamma(renderer,gamma);
    ready = true;
    if (!renderer)
        return 0;
    PropertyTriple color = {c.clear,c.clear,c.clear};
    renderer->SetColor(color);
    return renderer;
}
#endif

}
