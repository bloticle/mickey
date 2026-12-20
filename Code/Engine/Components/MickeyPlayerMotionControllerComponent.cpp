struct Prefix { char unknown[8]; };
struct NiEntityInterface { char unknown; };
struct MotionOwner : Prefix, NiEntityInterface {};
struct Health;

extern "C" Health* FindHealth(NiEntityInterface*);
extern "C" void LoseHealth(Health*, int, bool);
struct BasicMotionControllerComponent {
    char unknown00[0x1C];
    MotionOwner* owner;
    void SendFallStim(float amount);
};

struct MickeyPlayerMotionControllerComponent : BasicMotionControllerComponent {
    char unknown20[0x45C-0x20];
    bool wasSliding;
    bool WasSliding() const;
    void SendFallStim(float amount);
};

bool MickeyPlayerMotionControllerComponent::WasSliding() const {
    return wasSliding;
}

void MickeyPlayerMotionControllerComponent::SendFallStim(float amount) {
    Health* health = FindHealth(owner);
    if (health)
        LoseHealth(health, static_cast<int>(amount), false);
    else
        BasicMotionControllerComponent::SendFallStim(amount);
}
