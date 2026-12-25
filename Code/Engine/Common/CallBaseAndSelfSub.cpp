// Call CallBase(self, other) then CallSub(self + 4, other).

extern "C" {
void CallBase(void* self, void* other);
void CallSub(void* selfSub, void* other);

void CallBaseAndSelfSub(char* self, char* other)
{
    CallBase(self, other);
    CallSub(self + 4, other);
}
}
