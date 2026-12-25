// Register a type descriptor with three global pointers, constant 8, and zeroed trailing args.

extern "C" {
extern char Arg0[];
extern char Arg1[];
extern char Arg2[];

void Register(void* a, void* b, void* c, int kind,
              int d0, int d1, int d2, int d3,
              int s0, int s1, int s2, int s3, int s4, int s5);

void RegisterTypeWithZeroed8()
{
    Register(Arg0, Arg1, Arg2, 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}
