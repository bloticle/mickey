// Call TargetA(a, b, c) then TargetB(a, b, c, 1).

extern "C" {
void TargetA(void* a, void* b, void* c);
void TargetB(void* a, void* b, void* c, int flag);

void CallTwoWithOne(void* a, void* b, void* c)
{
    TargetA(a, b, c);
    TargetB(a, b, c, 1);
}
}
