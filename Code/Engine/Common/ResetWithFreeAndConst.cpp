// Invoke a cleanup helper on self and reset four words (0, 0, CONST_VAL, 0).

extern "C" {
void Cleanup(void* self);

struct State {
    unsigned int a;
    unsigned int b;
    unsigned int c;
    unsigned int d;
};

void ResetWithFreeAndConst(State* self)
{
    Cleanup(self);
    self->a = 0;
    self->b = 0;
    self->c = CONST_VAL;
    self->d = 0;
}
}
