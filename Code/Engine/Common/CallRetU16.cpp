// Call target and truncate result to unsigned short.

extern "C" {
unsigned int CallTarget();

unsigned short CallRetU16()
{
    return static_cast<unsigned short>(CallTarget());
}
}
