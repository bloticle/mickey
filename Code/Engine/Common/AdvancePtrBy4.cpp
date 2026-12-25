// Advance pointer at *pp by 4 bytes.

extern "C" void AdvancePtrBy4(int** pp)
{
    *pp = *pp + 1;
}
