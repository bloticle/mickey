// Call CallBase(self, other) then CallSub(other + 4, self).

extern "C" {
void CallBase(void* self, void* other);
void CallSub(void* otherSub, void* self);

void CallBaseAndOtherSub(char* self, char* other)
{
    CallBase(self, other);
    CallSub(other + 4, self);
}
}
