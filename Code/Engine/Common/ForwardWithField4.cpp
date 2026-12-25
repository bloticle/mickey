// Tail-call Target(self, 0, self->field4, a, b).

extern "C" {
struct Holder {
    unsigned int pad00;
    void* field4;
};

void Target(void* self, int zero, void* field4, void* a, void* b);

void ForwardWithField4(Holder* self, void* a, void* b)
{
    Target(self, 0, self->field4, a, b);
}
}
