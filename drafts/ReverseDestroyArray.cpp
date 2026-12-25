// Reverse-order array destructor helper calling ElementDestroy(elem, -1).
// Matches retail 88-byte __destroy_arr-style helpers.

extern "C" {
void DestroyElem(void* element, int flags);

void DestroyArray(void* base, unsigned int count)
{
    unsigned int* elem = reinterpret_cast<unsigned int*>(base) + (count - 1);
    for (unsigned int i = 0; i < count; ++i) {
        DestroyElem(elem--, -1);
    }
}
}
