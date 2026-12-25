// Round up 2*n to a power of two >= 8, then shift left by SHIFT_AMT.

#ifndef SHIFT_AMT
#define SHIFT_AMT 4
#endif

extern "C" int ReservePow2Min8Shift(int n)
{
    int target = n * 2;
    int cap = 8;
    while (cap < target) {
        cap *= 2;
    }
    return cap << SHIFT_AMT;
}
