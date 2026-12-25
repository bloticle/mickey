// Branch on arg2 != 0 to forward to TargetTrue or TargetFalse.

extern "C" {
void TargetTrue(void* a, void* b);
void TargetFalse(void* a, void* b);

void BranchCall2(void* a, void* b, int cond)
{
    if (cond != 0) {
        TargetTrue(a, b);
    } else {
        TargetFalse(a, b);
    }
}
}
