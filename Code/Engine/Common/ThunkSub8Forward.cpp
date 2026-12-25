// Multiple-inheritance thunk adjusting `this` by -8 and forwarding.

extern "C" {
void ThunkTarget(void* self);

void ThunkSub8Forward(char* self)
{
    ThunkTarget(self - 8);
}
}
