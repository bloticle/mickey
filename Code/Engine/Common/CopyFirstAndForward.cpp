// Copy *pair->ptr0 into *out and tail-call Target(out + 1, pair->val4).

extern "C" {
struct PairArg {
    unsigned int* ptr0;
    void* val4;
};

void Target(void* nextOut, void* val4);

void CopyFirstAndForward(unsigned int* out, const PairArg* pair)
{
    *out = *pair->ptr0;
    Target(out + 1, pair->val4);
}
}
