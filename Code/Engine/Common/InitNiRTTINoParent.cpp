// Initialize a global Gamebryo NiRTTI descriptor with no parent class.

extern "C" {
void InitRTTI(void* dst, const char* name, const void* parent);
extern char Out[];
extern const char Name[];

void InitNiRTTINoParent()
{
    InitRTTI(Out, Name, 0);
}
}
