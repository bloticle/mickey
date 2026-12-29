#pragma once

struct Ammo;
struct EntityView;
struct Stimulus;
enum AmmoType { Paint, Thinner };

extern "C" {
Ammo* GetAmmo(EntityView*);
bool SpendAmmo(Ammo*, int type, float cost, bool checkOnly);
float ReadAmmo(Ammo*, int type);
float AddAmmo(Ammo*, int type, float amount);
void ApplyAmmoCosts(Ammo*, const Stimulus*);
}
