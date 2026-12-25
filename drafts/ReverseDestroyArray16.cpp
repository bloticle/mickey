// Destroy `count` 16-byte elements in reverse order calling DestroyElem(elem, -1).

extern "C" {
void DestroyElem(void* elem, int flags);

void ReverseDestroyArray16(char* base, unsigned int count)
{
    unsigned int i;
    char* cur = base + (count - 1) * 0x10;
    for (i = 0; i < count; ++i) {
        DestroyElem(cur, -1);
        cur -= 0x10;
    }
}
}
