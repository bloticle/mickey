// Forward (a, b, c, GlobalTable + idx * 0x100) to Target.

extern "C" {
extern char GlobalTable[];
void ForwardTarget(void* a, void* b, void* c, void* entry);

void ForwardWithTable256(void* a, void* b, void* c, unsigned int idx)
{
    ForwardTarget(a, b, c, GlobalTable + idx * 0x100);
}
}
