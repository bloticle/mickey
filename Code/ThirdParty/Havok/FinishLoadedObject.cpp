// Run a class's "finish loading" constructor on an object that is already in memory.
// The flag is passed by address, so each wrapper builds a local copy first.
struct FinishFlag {
    int finishing;
    FinishFlag(int value) : finishing(value) {}
    FinishFlag(const FinishFlag& other) : finishing(other.finishing) {}
};

extern "C" {
void* Construct(void* object, FinishFlag flag);

void FinishLoadedObject(void* object, int finishing)
{
    if (object)
        Construct(object, FinishFlag(finishing));
}
}
