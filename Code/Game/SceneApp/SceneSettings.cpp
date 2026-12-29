#include "GameSetting.h"

struct BloomSettings {
    SettingSlot threshold[3];
    SettingSlot offset;
    SettingSlot scale[3];
    SettingSlot weights[7];
    SettingSlot hardThreshold;
};
struct EntityDimensions {
    SettingSlot shortHeight;
    SettingSlot mediumHeight;
    SettingSlot tallHeight;
    SettingSlot playerHeight;
    SettingSlot thinRadius;
    SettingSlot mediumRadius;
    SettingSlot wideRadius;
    SettingSlot playerRadius;
};
struct SceneSettings {
    char unknown00[0xD3D8];
    BloomSettings bloom;
    char unknownD4C8[0x491C];
    EntityDimensions entity;
};
struct BloomParameters {
    unsigned char threshold[3];
    float offsetScale;
    unsigned char scale[3];
    unsigned char weights[7];
    bool hardThreshold;
};

extern "C" {
extern SceneSettings scene;

#ifdef RANGE_LoadBloom
void LoadBloom(void*, BloomParameters* out) {
    BloomSettings& b = scene.bloom;
    if (!b.threshold[0].setting) {
        AssignSetting(b.threshold[0].setting, "RenderBloomThresholdR","200");
        AssignSetting(b.threshold[1].setting, "RenderBloomThresholdG","200");
        AssignSetting(b.threshold[2].setting, "RenderBloomThresholdB","200");
        AssignSetting(b.offset.setting, "RenderBloomOffsetScale","2.5f");
        AssignSetting(b.scale[0].setting, "RenderBloomScaleR","60");
        AssignSetting(b.scale[1].setting, "RenderBloomScaleG","60");
        AssignSetting(b.scale[2].setting, "RenderBloomScaleB","60");
        AssignSetting(b.weights[0].setting, "RenderBloomWeight0","4");
        AssignSetting(b.weights[1].setting, "RenderBloomWeight1","24");
        AssignSetting(b.weights[2].setting, "RenderBloomWeight2","60");
        AssignSetting(b.weights[3].setting, "RenderBloomWeight3","80");
        AssignSetting(b.weights[4].setting, "RenderBloomWeight4","60");
        AssignSetting(b.weights[5].setting, "RenderBloomWeight5","24");
        AssignSetting(b.weights[6].setting, "RenderBloomWeight6","4");
        AssignSetting(b.hardThreshold.setting, "RenderBloomHardThreshold","0");
    }
    out->threshold[0] = b.threshold[0].setting->integer;
    out->threshold[1] = b.threshold[1].setting->integer;
    out->threshold[2] = b.threshold[2].setting->integer;
    out->offsetScale = b.offset.setting->value;
    out->scale[0] = b.scale[0].setting->integer;
    out->scale[1] = b.scale[1].setting->integer;
    out->scale[2] = b.scale[2].setting->integer;
    out->weights[0] = b.weights[0].setting->integer;
    out->weights[1] = b.weights[1].setting->integer;
    out->weights[2] = b.weights[2].setting->integer;
    out->weights[3] = b.weights[3].setting->integer;
    out->weights[4] = b.weights[4].setting->integer;
    out->weights[5] = b.weights[5].setting->integer;
    out->weights[6] = b.weights[6].setting->integer;
    out->hardThreshold = b.hardThreshold.setting->integer != 0;
}
#endif

#ifdef RANGE_LoadEntityDimensions
void LoadEntityDimensions() {
    EntityDimensions& e = scene.entity;
    AssignSetting(e.shortHeight.setting, "ShortEntityHeight","1.5");
    AssignSetting(e.mediumHeight.setting, "MediumEntityHeight","2.5");
    AssignSetting(e.tallHeight.setting, "TallEntityHeight","3.5");
    AssignSetting(e.playerHeight.setting, "PlayerEntityHeight","1.2");
    AssignSetting(e.thinRadius.setting, "ThinEntityRadius","0.5");
    AssignSetting(e.mediumRadius.setting, "MediumEntityRadius","1.0");
    AssignSetting(e.wideRadius.setting, "WideEntityRadius","1.5");
    AssignSetting(e.playerRadius.setting, "PlayerEntityRadius","0.4375");
}
#endif
}
