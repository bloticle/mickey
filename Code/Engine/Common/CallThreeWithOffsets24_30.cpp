// Call CallA(a, b), CallB(a + 0x24, b), and CallC(b, a + 0x30).

extern "C" {
void CallA(void* a, void* b);
void CallB(void* sub24, void* b);
void CallC(void* b, void* sub30);

void CallThreeWithOffsets24_30(char* a, void* b)
{
    CallA(a, b);
    CallB(a + 0x24, b);
    CallC(b, a + 0x30);
}
}
