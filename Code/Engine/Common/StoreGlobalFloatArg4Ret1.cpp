// Store GlobalFloat into *out (arg4) and return 1.

extern "C" {
extern const float GlobalFloat;

int StoreGlobalFloatArg4Ret1(void* /*a*/, void* /*b*/, void* /*c*/, void* /*d*/, float* out)
{
    *out = GlobalFloat;
    return 1;
}
}
