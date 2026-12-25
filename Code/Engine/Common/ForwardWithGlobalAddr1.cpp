// Forward (a, &GlobalSym) to target.

extern "C" {
extern char GlobalSym;
void ForwardTarget(void* a, void* b);

void ForwardWithGlobalAddr1(void* a)
{
    ForwardTarget(a, &GlobalSym);
}
}
