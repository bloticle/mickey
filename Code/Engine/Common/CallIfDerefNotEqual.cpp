// If *holder != val, forward (*holder, val) to target.

extern "C" {
void ForwardTarget(void* cur, unsigned int val);

void CallIfDerefNotEqual(void* /*a*/, void* /*b*/, void** holder, unsigned int val)
{
    void* cur = *holder;
    if (val != reinterpret_cast<unsigned int>(cur)) {
        ForwardTarget(cur, val);
    }
}
}
