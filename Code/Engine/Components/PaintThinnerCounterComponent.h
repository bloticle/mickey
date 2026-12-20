// Partial EM1 Wii layout. Source names are inferred. See docs/PaintThinnerCounterComponent.md.
#pragma once

template<class T>
struct CounterProperty {
    unsigned unknownHeader;
    T value;
};

class NiEntityPropertyInterface;
class NiEntityErrorInterface;
class NiExternalAssetManager;
struct CounterOwner;

struct EntityHandle;
class PaintThinnerCounterComponent {
public:
    void ResetStatus();
    void ForceStatusChange(int status, const EntityHandle& source);
    int ComputeStatus(float value, float thinner, float paint, bool preserve, float start, int previous) const;
    void SetOneShot(bool on);
    bool IsOneShot();
    void SetPlayResistEffect(bool on);
    void SetCounter(const float& value);
    void ResetCounter();
    const float& GetCounter() const;
    void SetPaintThreshold(const float& threshold);
    const float& GetPaintThreshold() const;
    void SetThinnerThreshold(const float& threshold);
    const float& GetThinnerThreshold() const;
    void SetPreserveStatus(const bool& preserve);
    const bool& GetPreserveStatus() const;
    void SetPaintThinnerEffect(const int& effect);
    const int& GetPaintThinnerEffect() const;

    void Update(NiEntityPropertyInterface*, float, NiEntityErrorInterface*, NiExternalAssetManager*);
    float GetNormalizedCounterValue();
    void UpdateStatusEffect(float value, bool force);
    bool UsesRegisterEffect();
    int GetSelfStatus() const;
    bool IsAlive() const;
    bool WasAliveLastUpdate() const;
    float GetPaintedPercentage() const;
    float GetThinnedPercentage() const;
    float GetInvulnerableTimeLeft();

private:
    unsigned char unknownBase[0x1C];
    CounterOwner* owner;
    unsigned char unknown20[0x14];
    CounterProperty<float> counter;
    CounterProperty<float> paintThreshold;
    CounterProperty<float> thinnerThreshold;
    CounterProperty<bool> preserveStatus;
    CounterProperty<int> paintThinnerEffect;
    float startingCounter;
    float invulnerableTimeLeft;
    unsigned char effectState[0x3C];
    bool oneShot, playResistEffect;
    bool wasAliveLastUpdate;
    int previousStatus;
};
