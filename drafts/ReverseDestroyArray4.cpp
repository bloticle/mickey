// Reverse-destroy an array of 4-byte elements using a destructor helper.

struct Elem4 {
    unsigned int val;
};

extern "C" {
void ElemDtor(Elem4* elem, int mode);

void ReverseDestroyArray4(Elem4* base, unsigned int count)
{
    Elem4* cur = base + (count - 1);
    unsigned int i = 0;
    while (i < count) {
        ElemDtor(cur, -1);
        i++;
        cur--;
    }
}
}
