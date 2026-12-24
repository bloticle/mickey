// Start-up table entry for one recovered initializer. The build compiles this
// once per initializer, with both names bound to linker symbols.
extern "C" void StartupFunction();

extern "C" __declspec(section ".ctors") void (*const startupEntry)();
void (*const startupEntry)() = StartupFunction;
