// Call CallA(self) then CallB(self) and return b - a.

extern "C" {
int CallA(void* self);
int CallB(void* self);

int DiffTwoCalls(void* self)
{
    int a = CallA(self);
    int b = CallB(self);
    return b - a;
}
}
