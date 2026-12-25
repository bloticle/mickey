// Five-way mode dispatcher forwarding to one of five functions.

extern "C" {
void DispatchTarget0(void* a);
void DispatchTarget1(void* a);
void DispatchTarget2(void* a);
void DispatchTarget3(void* a);
void DispatchTarget4(void* a);

void Dispatch5Way(void* a, int mode)
{
    switch (mode) {
    case 0:
        DispatchTarget0(a);
        break;
    case 1:
        DispatchTarget1(a);
        break;
    case 2:
        DispatchTarget2(a);
        break;
    case 3:
        DispatchTarget3(a);
        break;
    case 4:
        DispatchTarget4(a);
        break;
    }
}
}
