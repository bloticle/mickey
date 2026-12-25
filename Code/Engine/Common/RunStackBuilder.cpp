// Construct a 0x30C-byte stack builder, configure three fields, finish, read result at +0x0C, destroy.

extern "C" {
void InitBuilder(void* buf, void* a);
void Set1(void* buf, void* b);
void Set2(void* buf, void* c);
void Set3(void* buf, void* d);
void Finish(void* buf);
void Destroy(void* buf, int flags);

struct StackBuilder {
    unsigned int pad00[3];
    unsigned int result;
    unsigned char rest[0x308 - 0x10];
};

unsigned int RunStackBuilder(void* a, void* b, void* c, void* d)
{
    StackBuilder builder;
    InitBuilder(&builder, a);
    Set1(&builder, b);
    Set2(&builder, c);
    Set3(&builder, d);
    Finish(&builder);
    unsigned int result = builder.result;
    Destroy(&builder, -1);
    return result;
}
}
