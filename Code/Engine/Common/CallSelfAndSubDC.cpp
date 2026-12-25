// Call TargetA(self, arg) then TargetB(self + 0xDC, arg).

extern "C" {
void TargetA(void* self, void* arg);
void TargetB(void* subDC, void* arg);

void CallSelfAndSubDC(char* self, void* arg)
{
    TargetA(self, arg);
    TargetB(self + 0xDC, arg);
}
}
