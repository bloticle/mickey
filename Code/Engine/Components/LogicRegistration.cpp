#include "SinglePropertyRegistration.h"

extern "C" {

#ifdef RANGE_RegisterLogicBranchComponent
struct LogicBranchComponentRegistration {
    char unknown00[0x844];
    Descriptor* first;
    ComponentId id;
    char unknown84C[0xC];
    Name component;
    char unknown85C[0xC];
    Name display;
    char unknown86C[0x4];
    char token[8];
    bool active;
    char unknown879[0x3];
    Descriptor* descriptor;
};
extern LogicBranchComponentRegistration registry;

void RegisterLogicBranchComponent() {
    REGISTER_SINGLE_PROPERTY(LogicBranchComponentRegistration, registry,
                             "LogicBranch", "LogicBranchComponent",
                           0xAA, 0xC5, 0x91, 0xA5, 0x20, "BranchValue");
}
#endif

#ifdef RANGE_RegisterLogicBranchListenerComponent
struct LogicBranchListenerComponentRegistration {
    char unknown00[0x880];
    Descriptor* first;
    ComponentId id;
    char unknown888[0xC];
    Name component;
    char unknown898[0xC];
    Name display;
    char token[8];
    bool active;
    char unknown8B1[0x3];
    Descriptor* descriptor;
};
extern LogicBranchListenerComponentRegistration registry;

void RegisterLogicBranchListenerComponent() {
    REGISTER_SINGLE_PROPERTY(LogicBranchListenerComponentRegistration, registry,
                             "LogicBranchListener", "LogicBranchListenerComponent",
                           0xEC, 0x60, 0x52, 0x9E, 0x24, "BranchListenerArray");
}
#endif

#ifdef RANGE_RegisterLogicCaseComponent
struct LogicCaseComponentRegistration {
    char unknown00[0x8B8];
    Descriptor* first;
    ComponentId id;
    char unknown8C0[0xC];
    Name component;
    char unknown8D0[0xC];
    Name display;
    char token[8];
    bool active;
    char unknown8E9[0x3];
    Descriptor* descriptor;
};
extern LogicCaseComponentRegistration registry;

void RegisterLogicCaseComponent() {
    REGISTER_SINGLE_PROPERTY(LogicCaseComponentRegistration, registry,
                             "LogicCase", "LogicCaseComponent",
                           0xFE, 0x5F, 0x77, 0x8C, 0x24, "CaseArray");
}
#endif

#ifdef RANGE_RegisterLogicRelayComponent
struct LogicRelayComponentRegistration {
    char unknown00[0x980];
    Descriptor* first;
    ComponentId id;
    char unknown988[0xC];
    Name component;
    char unknown998[0xC];
    Name display;
    char token[8];
    bool active;
    char unknown9B1[0x3];
    Descriptor* descriptor;
};
extern LogicRelayComponentRegistration registry;

void RegisterLogicRelayComponent() {
    REGISTER_SINGLE_PROPERTY(LogicRelayComponentRegistration, registry,
                             "LogicRelay", "LogicRelayComponent",
                           0x86, 0x0E, 0xDC, 0x42, 0x20, "RelayDisabled");
}
#endif

#ifdef RANGE_RegisterPhysicsConstraintBallAndSocketComponent
struct PhysicsConstraintBallAndSocketComponentRegistration {
    char unknown00[0xDA0];
    Name component;
    char unknownDA4[0xC];
    Name display;
    ComponentId id;
    char token[8];
    bool active;
};
extern PhysicsConstraintBallAndSocketComponentRegistration registry;
extern void* taskManager;
void Task();
void AddTask(void*,void(*)(),int,const Name*);

void RegisterPhysicsConstraintBallAndSocketComponent() {
    PhysicsConstraintBallAndSocketComponentRegistration& r = registry;
    r.active = Register(r.token);
    SetName(r.display,"Physics Constraint Ball And Socket");
    SetName(r.component,"PhysicsConstraintBallAndSocketComponent");
    ComponentId id;
    id.a = 0xE3;
    id.b = 0x09;
    id.c = 0x30;
    id.d = 0xE6;
    r.id.value = id.value;
    const char* taskName = "PhysicsConstraintBallAndSocketComponent::TaskManager_UpdateCallback";
    for (int i = 0; i <= 5; ++i) {
        Name task = {Intern(taskName)};
        AddTask(taskManager,Task,i,&task);
        ReleaseName(&task);
    }
}
#endif
}
