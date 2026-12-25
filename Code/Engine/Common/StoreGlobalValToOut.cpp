// Load GlobalVal (HA/L) and store into *out.

extern "C" {
extern unsigned int GlobalVal;

void StoreGlobalValToOut(unsigned int* out)
{
    *out = GlobalVal;
}
}
