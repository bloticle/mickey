// Reverse-order array element destructor loop (DOL, 88 B).
#ifndef ELEM_SIZE
#define ELEM_SIZE 4
#endif

struct Elem {
    char data[ELEM_SIZE];
};

extern "C" {
void ElemDtor(Elem* elem, int mode);

void Entry(Elem* base, unsigned int count) {
    base += count - 1;
    for (unsigned int i = 0; i < count; i++, base--) {
        ElemDtor(base, -1);
    }
}
}
