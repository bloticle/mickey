// Static setup of one class: cache its shared type record, then register the
// global object's destructor in the runtime's shutdown chain.
struct RegistrationNode;

extern "C" {
extern void* sharedType;
extern char globalObject[];
extern RegistrationNode registration;
void* GetSharedType();
void DestroyGlobal(void* object, int mode);
void RegisterDestructor(void* object, void (*destroy)(void*, int), RegistrationNode* node);

void SetupClass()
{
    sharedType = GetSharedType();
    RegisterDestructor(globalObject, DestroyGlobal, &registration);
}
}
