// Reverse-destroy `count` 0x28-byte elements calling ElemDtor(elem, -1).

extern "C" {
void ElemDtor(void* elem, int flags);

void ReverseDestroyArray28(char* base, unsigned int count)
{
    char* cur = base + (count - 1) * 0x28;
    for (unsigned int i = 0; i < count; ++i) {
        ElemDtor(cur, -1);
        cur -= 0x28;
    }
}
}
