#pragma once
#include "Components/ComponentProperties.h"
#include "Entities/GeneralEntityView.h"

// The secondary interface begins after the primary dispatch pointer and reference count.
struct ActorComponent : Unresolved<0x100, 0x174, ComponentBase> {
    virtual bool CanDisable() = 0;
};
struct Actor : Unresolved<0x100, 0x198, ComponentBase> {
    virtual int ComponentCount() = 0;
    virtual ActorComponent* ComponentAt(int) = 0;
};
struct ComponentIdentity : NamedComponent {
    virtual ReturnedName GetComponentName() = 0;
};
struct ComponentState : Unresolved<0x1F4, 0x280, ComponentIdentity> {};
struct Disableable : Unresolved<0x280, 0x2F0, ComponentState> {
    virtual void SetDisabled(bool) = 0;
};
struct Pausable : Unresolved<0x2F4, 0x2F8, Disableable> {
    virtual void SetPaused(bool) = 0;
    virtual void Pause() = 0;
    virtual bool KeepPaused() = 0;
    unsigned references;
};

struct ActorComponentView : Pausable, ActorComponent {};

struct ChildList;
struct EntityData {
    char unknown00[0x18];
    unsigned short flags;
    char unknown1A[0xB6];
    unsigned char reserved : 4;
    unsigned char watch : 1;
};
