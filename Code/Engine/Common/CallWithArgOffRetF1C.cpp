// Call Target(self, *(void**)(b + ARG_OFF)) and return self->f1C.

#ifndef ARG_OFF
#define ARG_OFF 0x0C
#endif

extern "C" {
struct ObjF1C {
    unsigned char pad00[0x1C];
    float f1C;
};

void ForwardTarget(ObjF1C* self, void* arg);

float CallWithArgOffRetF1C(ObjF1C* self, const char* b)
{
    ForwardTarget(self, *reinterpret_cast<void* const*>(b + ARG_OFF));
    return self->f1C;
}
}
