// EM1 REL 0x3885A8. Property identities inferred from registration strings,
// matching byte/float access patterns and the EM2 Wii U getter/setter names.
template<class T> struct PickupProperty {
    unsigned unknown;
    T value;
};

extern "C" {
void WriteFloatProperty(PickupProperty<float>*, const float&);
const float& ReadFloatProperty(const PickupProperty<float>*);
void WriteBoolProperty(PickupProperty<bool>*, const bool&);
const bool& ReadBoolProperty(const PickupProperty<bool>*);
}

class PlayerPickupComponent {
public:
    void SetAutoAttracts(const bool& value);
    const bool& GetAutoAttracts() const;
    void SetAutoAttractRadius(const float& value);
    const float& GetAutoAttractRadius() const;
    void SetAutoAttractSpeed(const float& value);
    const float& GetAutoAttractSpeed() const;
    void SetShouldBob(const bool& value);
    const bool& GetShouldBob() const;

private:
    unsigned char unknownBase[0x2C];
    PickupProperty<bool> autoAttracts;
    PickupProperty<float> autoAttractRadius;
    PickupProperty<float> autoAttractSpeed;
    PickupProperty<bool> shouldBob;
};

void PlayerPickupComponent::SetAutoAttracts(const bool& value) {
    WriteBoolProperty(&autoAttracts, value);
}

const bool& PlayerPickupComponent::GetAutoAttracts() const {
    return ReadBoolProperty(&autoAttracts);
}

void PlayerPickupComponent::SetAutoAttractRadius(const float& value) {
    WriteFloatProperty(&autoAttractRadius, value);
}

const float& PlayerPickupComponent::GetAutoAttractRadius() const {
    return ReadFloatProperty(&autoAttractRadius);
}

void PlayerPickupComponent::SetAutoAttractSpeed(const float& value) {
    WriteFloatProperty(&autoAttractSpeed, value);
}

const float& PlayerPickupComponent::GetAutoAttractSpeed() const {
    return ReadFloatProperty(&autoAttractSpeed);
}

void PlayerPickupComponent::SetShouldBob(const bool& value) {
    WriteBoolProperty(&shouldBob, value);
}

const bool& PlayerPickupComponent::GetShouldBob() const {
    return ReadBoolProperty(&shouldBob);
}
