// Store four 32-bit words into out[0..3].

extern "C" void Store4Words(unsigned int* out, unsigned int a, unsigned int b, unsigned int c, unsigned int d)
{
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}
