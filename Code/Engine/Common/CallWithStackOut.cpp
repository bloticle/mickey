// Call Target(a, b, &out) with a local 4-byte stack variable.

extern "C" {
void Target(void* a, void* b, int* out);

void CallWithStackOut(void* a, void* b)
{
    int out;
    Target(a, b, &out);
}
}
