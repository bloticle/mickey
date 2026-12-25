// If flag == 0, store float val at offset FIELD_OFF.

#ifndef FIELD_OFF
#define FIELD_OFF 0x38
#endif

extern "C" void SetFloatAtOffsetIfZero(char* self, int flag, float val)
{
    if (flag == 0) {
        *reinterpret_cast<float*>(self + FIELD_OFF) = val;
    }
}
