// Store (p + 4) into *out.

extern "C" void StorePtrPlus4(char** out, char* p)
{
    *out = p + 4;
}
